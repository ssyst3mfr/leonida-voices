# Boucle de generation de Qwen3-TTS pour un GPU partage avec un jeu.
#
# faster-qwen3-tts rejoue des graphes CUDA a chaque pas (12 pas par seconde de voix), mais attend la carte 2 a 3 fois
# par pas : token.item() (fin de phrase ?), unique() (penalite de repetition) et un masque booleen (indexation avec
# nonzero). Seul, ca ne se voit pas ; en jeu, chaque attente laisse passer une image de GTA avant le pas suivant et
# une phrase de 3 s prenait 6 a 10 s.
#
# Ici : meme modele, meme echantillonnage (temperature, top-k, penalite de repetition), mais tout reste sur la carte
# (masques precalcules, tirage de Gumbel, memoire des tokens deja vus en tableau booleen), les 15 petites tables du
# predicteur sont lues en une fois, et la fin de phrase n'est verifiee que tous les CHECK pas (au plus CHECK-1 pas
# calcules pour rien). La boucle d'origine reste utilisee pour top_p < 1 et le mode parity.
import threading
import time

import torch

from faster_qwen3_tts import generate as _gen

_orig_fast_generate = _gen.fast_generate
CHECK = 8
ABORT = threading.Event()  # mis par le serveur quand la phrase n'est plus voulue (joueur qui reparle, chronometre)
STATS = {"steps": 0, "ms_per_step": 0.0}
LIMIT = [0]  # pas maximum pour la phrase en cours (0 = sans limite) : Qwen oublie parfois de s'arreter


def _stacked_embeddings(predictor):
    w = getattr(predictor, "_lv_stacked", None)
    if w is None:
        w = torch.stack([e.weight for e in predictor.get_input_embeddings()])  # [groupes-1, vocab, H]
        predictor._lv_stacked = w
        predictor._lv_rows = torch.arange(w.shape[0], device=w.device)
    return w, predictor._lv_rows


@torch.inference_mode()
def fast_generate(talker, talker_input_embeds, attention_mask, trailing_text_hiddens, tts_pad_embed, config,
                  predictor_graph, talker_graph, max_new_tokens=2048, min_new_tokens=2, temperature=0.9, top_k=50,
                  top_p=1.0, do_sample=True, repetition_penalty=1.05, parity_mode=False, **kw):
    if parity_mode or top_p < 1.0:
        return _orig_fast_generate(talker, talker_input_embeds, attention_mask, trailing_text_hiddens, tts_pad_embed, config,
                                   predictor_graph, talker_graph, max_new_tokens=max_new_tokens, min_new_tokens=min_new_tokens,
                                   temperature=temperature, top_k=top_k, top_p=top_p, do_sample=do_sample,
                                   repetition_penalty=repetition_penalty, parity_mode=parity_mode, **kw)
    if LIMIT[0]:
        max_new_tokens = min(max_new_tokens, LIMIT[0])
    eos_id, vocab = config.codec_eos_token_id, config.vocab_size
    dev = talker_input_embeds.device
    ids = torch.arange(vocab, device=dev)
    suppress = (ids >= max(0, vocab - 1024)) & (ids != eos_id)
    eos_only = ids == eos_id
    seen = torch.zeros(vocab, dtype=torch.bool, device=dev)
    ninf = float("-inf")

    def sample(logits, block_eos, use_seen):
        lg = logits.reshape(-1).float()
        if use_seen and repetition_penalty != 1.0:
            lg = torch.where(seen, torch.where(lg > 0, lg / repetition_penalty, lg * repetition_penalty), lg)
        lg = lg.masked_fill(suppress, ninf)
        if block_eos:
            lg = lg.masked_fill(eos_only, ninf)
        if not do_sample:
            return lg.argmax().view(1)
        lg = lg / temperature
        if top_k > 0:
            kth = torch.topk(lg, min(top_k, vocab)).values[-1]
            lg = lg.masked_fill(lg < kth, ninf)
        u = torch.rand_like(lg).clamp_(1e-10, 1.0 - 1e-7)
        return (lg - torch.log(-torch.log(u))).argmax().view(1)  # tirage de Gumbel = multinomial sans attente

    t0 = time.time()
    out = talker.forward(inputs_embeds=talker_input_embeds, attention_mask=attention_mask, use_cache=True,
                         output_hidden_states=True, return_dict=True, trailing_text_hidden=trailing_text_hiddens,
                         tts_pad_embed=tts_pad_embed, generation_step=None, past_hidden=None, past_key_values=None)
    past_hidden, gen_step = out.past_hidden, out.generation_step
    token = sample(out.logits[:, -1, :], min_new_tokens > 0, False)
    prefill_len = talker_graph.prefill_kv(out.past_key_values)
    talker_graph.set_generation_state(attention_mask, getattr(talker, "rope_deltas", None))

    codec_embed, head = talker.get_input_embeddings(), talker.codec_head
    w, rows = _stacked_embeddings(talker.code_predictor)
    n_text = trailing_text_hiddens.shape[1]
    codes, firsts, checked = [], [], 0
    t1 = time.time()

    def eos_cut():
        """Premier EOS parmi les pas pas encore verifies (une seule attente pour CHECK pas)."""
        nonlocal checked
        if checked >= len(firsts):
            return None
        recent = torch.cat(firsts[checked:]).tolist()
        base = checked
        checked = len(firsts)
        return base + recent.index(eos_id) if eos_id in recent else None

    cut = None
    for step in range(max_new_tokens):
        if step and step % CHECK == 0:
            cut = eos_cut()
            if cut is not None or ABORT.is_set():
                break
        pos = prefill_len + step
        if pos >= talker_graph.max_seq_len - 1:
            break
        last_hidden = codec_embed(token.unsqueeze(1))  # [1, 1, H]
        cb = predictor_graph.run(torch.cat((past_hidden, last_hidden), dim=1))  # [groupes-1]
        codes.append(torch.cat([token, cb]))
        firsts.append(token)
        seen.index_fill_(0, token, True)
        emb = last_hidden + w[rows, cb].sum(0).view(1, 1, -1)
        emb = emb + (trailing_text_hiddens[:, gen_step].unsqueeze(1) if gen_step < n_text else tts_pad_embed)
        hidden = talker_graph.run(emb, position=pos)
        token = sample(head(hidden[:, -1, :]), step + 1 < min_new_tokens, True)
        past_hidden = hidden[:, -1:, :].clone()
        gen_step += 1
    if cut is None and not ABORT.is_set():
        cut = eos_cut()
    if ABORT.is_set():
        codes = []
    elif cut is not None:
        codes = codes[:cut]
    torch.cuda.synchronize()
    dt = time.time() - t1
    n = len(codes)
    STATS.update(steps=n, ms_per_step=dt / max(1, len(firsts)) * 1000)
    timing = {"prefill_ms": (t1 - t0) * 1000, "decode_s": dt, "steps": n, "ms_per_step": STATS["ms_per_step"],
              "steps_per_s": n / dt if dt > 0 else 0.0}
    return (torch.stack(codes) if codes else None), timing


def install():
    _gen.fast_generate = fast_generate
