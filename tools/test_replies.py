"""Exercise the actual streaming loop without a network connection, GPU or model."""
import ast
import base64
import json
import logging
from pathlib import Path
import re
import threading
import time
import urllib.error

class app:
    post = staticmethod(lambda path: lambda f: f)


source = Path(__file__).resolve().parents[1] / "service" / "server.py"
tree = ast.parse(source.read_text(encoding="utf-8"))
names = {"SayExtractor", "first_pieces", "strip_tags", "close_bio", "validated_reply", "run_turn", "text_only"}
tree.body = [node for node in tree.body if getattr(node, "name", "") in names]
exec(compile(tree, str(source), "exec"))
TURN, LAST_USE, LIMITED, MOOD_TONE = {"id": 1}, [0], {}, {}
LOG = logging.getLogger("test")


calls = []
wake_voice = lambda: None  # memoire de la carte graphique : pas ici


def speak(*args, **kwargs):
    return [], 24000, "mock", 1


def wav_bytes(*args):
    return b""


def check(first, second=None, groq=False):
    def stream(key, model, body, stop):
        calls.append(model)
        text = first if model == "a" else second
        assert text is not None
        for i in range(0, len(text), 3):
            yield "text", text[i:i + 3]

    global groq_call, gemini_stream
    groq_call = gemini_stream = stream
    calls.clear()
    providers = ["groq", "gemini"] if groq else ["gemini", "groq"]
    models = [{"id": name, "provider": provider} for name, provider in zip("ab", providers)]
    req = dict(key="test", groq_key="test", body="{}", text="test", models=models)
    events = [json.loads(e) for e in run_turn(req, 1, threading.Event())]
    assert not any(e["t"] == "error" for e in events), events
    finals = [json.loads(e["text"]) for e in events if e["t"] == "final"]
    assert len(finals) == 1
    assert [e["text"] for e in events if e["t"] == "sentence"] == ["Ça va ?"], events
    assert calls == (["a"] if second is None else ["a", "b"])
    return finals[0]["act"]


valid = json.dumps({"say": "Ça va ?", "act": "follow"})
# "bio" trop longue, coupee par la limite de tokens : les actions d'avant sont completes
for cut in ('"bio": "Marco, 21 ans, dans', '"bio": "Marco \\u00', '"bio":'):
    assert check('{"say": "Ça va ?", "act": "follow", ' + cut) == "follow", cut
for provider in (True, False):
    assert check(valid, groq=provider) == "follow"
    assert check('{"say":"Ça va ?","act":"follow",', groq=provider) == "none"
    assert check('{"say":"Ça va ?","act":"follow",}', groq=provider) == "none"
    assert check('{"say":"incomplet', valid, provider) == "follow"
    assert check("", valid, provider) == "follow"
print("10 streaming tests OK")


# SMS du telephone : une reponse coupee ou une limite atteinte fait passer au modele suivant ; tout rate : une erreur, pas d'exception
def sms(answers):
    def stream(key, model, body, stop):
        a = answers[model]
        if isinstance(a, int):
            raise urllib.error.HTTPError("", a, "", {}, None)
        yield "text", a[:5]
        yield "text", a[5:]
        yield "usage", {"promptTokenCount": 7, "candidatesTokenCount": 2}

    global groq_call
    groq_call = stream
    LIMITED.clear()
    return text_only({"groq_key": "k", "models": list(answers), "body": "{}"})


assert sms({"a": '{"say": "ok"}'}) == {"text": '{"say": "ok"}', "model": "a", "inTokens": 7, "outTokens": 2}
assert sms({"a": '{"say": "o', "b": '{"say": "b"}'})["model"] == "b"
assert sms({"a": 429, "b": '{"say": "b"}'})["model"] == "b" and LIMITED["groq a"] > time.time()
assert sms({"a": 500})["error"] == "HTTP 500"
print("sms : bon")
