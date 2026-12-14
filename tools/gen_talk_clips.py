# Genere src/talkclips.inc : gestes de conversation du jeu, depuis la liste des clips de anim.rpf faite avec SixNG
# (github.com/holdmysocks/SixNG, GPL-3.0, outil externe, pas inclus) : sixng clips <dictionnaire> -> clips_social.tsv
# (dictionnaire, clip, hash, duree). Seuls les hash et noms sont repris, aucune donnee du jeu.
import re
def joaat(s):
    h=0
    for c in s.lower().encode():
        h=(h+c)&0xFFFFFFFF; h=(h+(h<<10))&0xFFFFFFFF; h^=h>>6
    h=(h+(h<<3))&0xFFFFFFFF; h^=h>>11; h=(h+(h<<15))&0xFFFFFFFF
    return h
D={'m':['gameplay@gestures@amb@male@common@standing','gameplay@gestures@amb@male@neutral@standing'],
   'f':['gameplay@gestures@amb@female@common@standing','gameplay@gestures@amb@female@neutral@standing']}
# humeurs : 1 calme, 2 joyeux, 4 en colere, 8 mefiant, 16 peur, 32 triste
CODE={'neutr':1,'neu':1,'con':1,'rel':1|32,'pos':1|2,'hap':2,'ang':4,'agg':4,'frustr':4|8,'frust':4|8,'firm':4|8,'callout':4,
      'conf':8,'neg':8|32,'scar':16,'sca':16,'def':16,'defuse':16,'nerv':16,'desp':32,'surp':2|16}
BAN=re.compile(r'phone|coke|cheer|greet|wave|mock|midfinger|insult|stormoff|kissbird|jerk|neckstretch|fist|lookaround|puncthead|pointself|_stop_|openarms')
rows=[l.rstrip('\n').split('\t') for l in open('clips_social.tsv',encoding='utf-8')]
out=[];seen=set()
for sex,dl in D.items():
    for d,c,h,dur in rows:
        if d not in dl: continue
        dur=float(dur); name=c
        if not (1.8<=dur<=6.0) or BAN.search(name): continue
        parts=re.sub(r'^(f|m|fnu|mnu|neut)_','',name).split('_')
        code=parts[0]
        if code=='neut' and len(parts)>1: code=parts[1]
        m=CODE.get(code)
        if not m: continue
        if 'laugh' in name: m=2
        if 'point' in name and not (m&4): continue
        key=(sex,h)
        if key in seen: continue
        seen.add(key)
        out.append((joaat(d),int(h,16),int(dur*1000),sex,m,d.split('@')[-2]+'/'+name))
with open(__import__('os').path.join(__import__('os').path.dirname(__import__('os').path.dirname(__import__('os').path.abspath(__file__))),'src','talkclips.inc'),'w',encoding='utf-8',newline='\n') as f:
    f.write('// Gestes de conversation du jeu (gameplay@gestures@amb@<sexe>@{common,neutral}@standing), listes avec SixNG.\n')
    f.write('// Genere par tools/gen_talk_clips.py. Humeur : 1 calme, 2 joyeux, 4 en colere, 8 mefiant, 16 peur, 32 triste.\n')
    f.write('struct TalkClip { uint32_t dict, clip; uint16_t ms; char sex; uint8_t mood; };\nconst TalkClip kTalkClips[] = {\n')
    for d,h,ms,sex,m,lab in out: f.write(f"    {{0x{d:08x}u, 0x{h:08x}u, {ms}, '{sex}', {m}}},  // {lab}\n")
    f.write('};\n')
import collections
print(len(out), collections.Counter((o[3],o[4]) for o in out).most_common())
