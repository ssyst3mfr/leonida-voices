# Images of the GitHub page (docs/images). Pure drawing, no game asset: sunset, palms, waveform, the F3 menu as
# drawn by src/voices.cpp drawMenu(), how it works, example conversations.
# Usage: py tools/make_readme_images.py   (Windows fonts Bahnschrift + Segoe UI, Pillow, NumPy)
import math, os, random
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageChops

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'docs', 'images')
os.makedirs(OUT, exist_ok=True)
FONTS = 'C:/Windows/Fonts/'
SS = 2  # supersampling

TEAL = (46, 196, 182)
PINK = (255, 61, 127)
ORANGE = (255, 158, 61)
NAVY = (11, 15, 20)
WHITE = (255, 255, 255)


def font(kind, size):
    if kind == 'segoe':
        return ImageFont.truetype(FONTS + 'segoeui.ttf', int(size))
    if kind == 'segoeb':
        return ImageFont.truetype(FONTS + 'segoeuib.ttf', int(size))
    if kind == 'symbol':
        return ImageFont.truetype(FONTS + 'seguisym.ttf', int(size))
    f = ImageFont.truetype(FONTS + 'bahnschrift.ttf', int(size))
    f.set_variation_by_name(kind)  # 'Light', 'SemiLight', 'Regular', 'SemiBold', 'Bold', '... SemiCondensed', '... Condensed'
    return f


def lerp(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(len(a)))


def vgrad(w, h, stops):
    """Vertical gradient; stops = [(t, rgb), ...]."""
    ys = np.linspace(0, 1, h)
    out = np.zeros((h, w, 3), np.float32)
    for c in range(3):
        out[..., c] = np.interp(ys, [s[0] for s in stops], [s[1][c] for s in stops])[:, None]
    return out


def to_img(a):
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), 'RGB')


def add_glow(base, layer, radius, strength=1.0):
    g = layer.filter(ImageFilter.GaussianBlur(radius))
    a = np.asarray(base, np.float32) + np.asarray(g.convert('RGB'), np.float32) * strength
    return to_img(a)


def grain(im, amount=6, seed=1):
    rng = np.random.default_rng(seed)
    a = np.asarray(im, np.float32)
    a += rng.normal(0, amount, a.shape[:2])[..., None]
    return to_img(a)


def tracked(d, xy, text, f, fill, track=0.1, anchor='la'):
    size = f.size
    w = sum(d.textlength(c, font=f) for c in text) + track * size * (len(text) - 1)
    x, y = xy
    if anchor[0] == 'm':
        x -= w / 2
    elif anchor[0] == 'r':
        x -= w
    for c in text:
        d.text((x, y), c, font=f, fill=fill, anchor='l' + anchor[1])
        x += d.textlength(c, font=f) + track * size
    return w


# ---------------------------------------------------------------- scenery
def palm(d, x, y, h, lean, s, color, seed):
    """Palm silhouette: curved trunk from (x, y) up h px, fronds at the top."""
    rnd = random.Random(seed)
    pts = []
    for i in range(41):
        t = i / 40
        pts.append((x + lean * h * (t ** 1.8), y - h * t))
    for i in range(40):
        (x0, y0), (x1, y1) = pts[i], pts[i + 1]
        w = (16 - 9 * i / 40) * s
        d.line([(x0, y0), (x1, y1)], fill=color, width=max(1, int(w)))
        if i % 3 == 0:  # trunk rings
            d.line([(x0 - w * 0.6, y0), (x0 + w * 0.6, y0 - 2 * s)], fill=color, width=int(2 * s))
    tx, ty = pts[-1]
    for k in range(9):
        ang = -math.pi / 2 + (k - 4) * 0.42 + rnd.uniform(-0.12, 0.12)
        L = h * rnd.uniform(0.34, 0.5)
        droop = rnd.uniform(0.35, 0.65)
        spine = []
        for i in range(25):
            t = i / 24
            a = ang + (math.copysign(1, math.cos(ang)) if abs(math.cos(ang)) > 0.05 else 0) * droop * t * t * 1.6
            spine.append((tx + math.cos(ang) * L * t, ty + math.sin(ang) * L * t + droop * L * t * t * 0.9))
        left, right = [], []
        for i in range(1, 25):
            (ax, ay), (bx, by) = spine[i - 1], spine[i]
            nx, ny = -(by - ay), bx - ax
            n = math.hypot(nx, ny) or 1
            t = i / 24
            w = math.sin(t * math.pi) ** 0.7 * 30 * s * (1 - 0.45 * t)
            jag = 1.0 if i % 2 else 0.45  # serrated edge, leaflets pointing to the tip
            fx, fy = (bx - ax) * 1.4, (by - ay) * 1.4 + 3 * s
            left.append((bx + nx / n * w * jag + fx * jag, by + ny / n * w * jag + fy * jag))
            right.append((bx - nx / n * w * jag + fx * jag, by - ny / n * w * jag + fy * jag))
        d.polygon([spine[0]] + left + [spine[-1]] + right[::-1], fill=color)
        d.line(spine, fill=color, width=int(3 * s))


def sunset(w, h, horizon, sun_x, sun_r, seed=3, palms=True, waves=True):
    s = w / 1600
    sky = vgrad(w, horizon, [(0, (14, 8, 32)), (0.45, (52, 18, 78)), (0.78, (178, 44, 102)), (1, (255, 128, 92))])
    sea = vgrad(w, h - horizon, [(0, (70, 22, 70)), (0.25, (30, 12, 44)), (1, (8, 8, 18))])
    im = to_img(np.concatenate([sky, sea], 0))
    # stars
    d = ImageDraw.Draw(im)
    rnd = random.Random(seed)
    for _ in range(int(160 * s * s)):
        sx, sy = rnd.uniform(0, w), rnd.uniform(0, horizon * 0.55) ** 1.0
        b = rnd.randint(90, 200)
        r = rnd.choice([1, 1, 1, 2]) * s
        d.ellipse([sx - r, sy - r, sx + r, sy + r], fill=(b, b, min(255, b + 30)))
    # sun: gradient disc, striped bottom
    sun = Image.new('L', (w, h), 0)
    sd = ImageDraw.Draw(sun)
    sd.ellipse([sun_x - sun_r, horizon - sun_r * 1.25, sun_x + sun_r, horizon + sun_r * 0.75], fill=255)
    top = horizon - sun_r * 1.25
    for i in range(7):
        yy = horizon - sun_r * 0.55 + i * i * sun_r * 0.028 + i * sun_r * 0.06
        sd.rectangle([0, yy, w, yy + (2 + i * 1.6) * s * 1.6], fill=0)
    sd.rectangle([0, horizon, w, h], fill=0)
    col = to_img(vgrad(w, h, [(0, (255, 236, 140)), (max(0.01, (top + sun_r) / h), (255, 160, 80)),
                              (horizon / h, (255, 60, 120)), (1, (255, 60, 120))]))
    glow_l = Image.new('RGB', (w, h))
    glow_l.paste(col, (0, 0), sun)
    im = add_glow(im, glow_l, 60 * s, 0.9)
    im.paste(col, (0, 0), sun)
    # reflection of the sun on the sea
    d = ImageDraw.Draw(im)
    for i in range(26):
        yy = horizon + 4 * s + i * i * 0.9 * s + i * 5 * s
        if yy > h:
            break
        half = sun_r * (0.95 - i * 0.03) * rnd.uniform(0.6, 1.0)
        a = max(0.0, 1 - i / 26)
        c = lerp((40, 14, 50), (255, 120, 110), a * 0.9)
        d.rectangle([sun_x - half, yy, sun_x + half, yy + (2 + i * 0.25) * s], fill=c)
    d.line([(0, horizon), (w, horizon)], fill=(255, 150, 120), width=max(1, int(1.5 * s)))
    if palms:
        sil = (10, 6, 18)
        palm(d, w * 0.86, h + 10 * s, h * 0.88, -0.22, s * 1.15, sil, 7)
        palm(d, w * 0.95, h + 10 * s, h * 0.70, -0.32, s, sil, 11)
        palm(d, w * 0.74, h + 10 * s, h * 0.55, 0.16, s * 0.85, sil, 5)
    return im


def waveform(d, x0, x1, yc, amp, color, width, seed=2, bars=False, s=1):
    rnd = random.Random(seed)
    n = int((x1 - x0) / (9 * s)) if bars else 300
    env = [0.0] * n
    # words: bursts of energy
    pos = 0
    while pos < n:
        ln = rnd.randint(int(n * 0.05), int(n * 0.14))
        hgt = rnd.uniform(0.45, 1.0)
        for i in range(pos, min(n, pos + ln)):
            t = (i - pos) / ln
            env[i] = max(env[i], hgt * math.sin(math.pi * t) ** 0.6)
        pos += ln + rnd.randint(int(n * 0.01), int(n * 0.05))
    if bars:
        for i in range(n):
            x = x0 + (x1 - x0) * i / (n - 1)
            a = amp * (0.06 + env[i] * rnd.uniform(0.5, 1.0))
            d.rounded_rectangle([x - width / 2, yc - a, x + width / 2, yc + a], radius=width / 2, fill=color)
        return
    pts = []
    for i in range(n):
        x = x0 + (x1 - x0) * i / (n - 1)
        pts.append((x, yc + math.sin(i * 1.3) * amp * env[i] * rnd.uniform(0.3, 1.0)))
    d.line(pts, fill=color, width=width, joint='curve')


def rrect(d, box, r, fill=None, outline=None, width=1):
    d.rounded_rectangle(box, radius=r, fill=fill, outline=outline, width=width)


def finish(im, name, size):
    im = im.resize(size, Image.LANCZOS)
    im = grain(im, 3.5)
    im.save(os.path.join(OUT, name), optimize=True)
    print(name, size)


# ---------------------------------------------------------------- banner / cover
def title_block(im, x, y, s, scale=1.0, center=False, tagline=True):
    d = ImageDraw.Draw(im)
    k = s * scale
    fl = font('Light', 64 * k)
    fv = font('Bold Condensed', 210 * k)
    anchor = 'ms' if center else 'ls'
    tracked(d, (x, y + 0 * k), 'L E O N I D A', fl, (235, 225, 240), 0.32, 'm' + 's' if center else 'ls')
    # VOICES with a glow
    glow = Image.new('RGB', im.size)
    gd = ImageDraw.Draw(glow)
    gd.text((x, y + 196 * k), 'VOICES', font=fv, fill=PINK, anchor=anchor)
    im2 = add_glow(im, glow, 26 * k, 0.75)
    im.paste(im2)
    d = ImageDraw.Draw(im)
    d.text((x, y + 196 * k), 'VOICES', font=fv, fill=WHITE, anchor=anchor)
    if tagline:
        ft = font('SemiLight', 35 * k)
        d.text((x, y + 262 * k), 'Talk to any NPC with your voice. They answer — and they act.', font=ft,
               fill=(238, 228, 236), anchor=anchor)
    return d


def chips(d, x, y, items, s, center=False):
    f = font('SemiBold SemiCondensed', 25 * s)
    widths = [d.textlength(t, font=f) + 34 * s for t in items]
    total = sum(widths) + 12 * s * (len(items) - 1)
    cx = x - total / 2 if center else x
    for t, wdt in zip(items, widths):
        rrect(d, [cx, y, cx + wdt, y + 46 * s], 23 * s, fill=(12, 14, 22), outline=(255, 255, 255, 40), width=int(2 * s))
        d.text((cx + wdt / 2, y + 23 * s), t, font=f, fill=(225, 232, 238), anchor='mm')
        cx += wdt + 12 * s


def banner():
    W, H = 1600 * SS, 560 * SS
    s = SS
    im = sunset(W, H, int(H * 0.70), int(W * 0.70), int(H * 0.30))
    # dark veil on the left for the title
    veil = np.zeros((H, W), np.float32)
    xs = np.linspace(0, 1, W)
    veil[:] = np.clip(1.15 - xs * 1.6, 0, 0.82)[None, :]
    a = np.asarray(im, np.float32) * (1 - veil[..., None]) + np.array(NAVY, np.float32) * veil[..., None]
    im = to_img(a)
    # waveform glowing on the horizon
    layer = Image.new('RGB', (W, H))
    waveform(ImageDraw.Draw(layer), W * 0.665, W * 0.995, H * 0.70, H * 0.11, TEAL, int(5 * s), seed=4, bars=True, s=s * 1.4)
    im = add_glow(im, layer, 14 * s, 1.0)
    im = ImageChops.lighter(im, layer)
    d = title_block(im, 84 * s, 172 * s, s, 0.92)
    chips(d, 84 * s, 462 * s, ['Push-to-talk', 'AI NPCs', 'Voices on your PC', '100+ actions', 'Gemini · Groq'], s)
    f = font('SemiBold SemiCondensed', 24 * s)
    tracked(d, (86 * s, 74 * s), 'GTA VI  ·  AI NPC VOICE CHAT MOD  ·  BY SYST3M', f, (46, 196, 182), 0.16)
    finish(im, 'banner.png', (1600, 560))


def cover():
    W, H = 1280 * SS, 640 * SS
    s = SS * 0.8
    im = sunset(W, H, int(H * 0.72), int(W * 0.5), int(H * 0.27), seed=9)
    veil = np.full((H, W), 0.0, np.float32)
    ys = np.linspace(0, 1, H)
    veil[:] = (0.62 * np.clip(1 - np.abs(ys - 0.42) * 1.6, 0, 1))[:, None]
    im = to_img(np.asarray(im, np.float32) * (1 - veil[..., None]) + np.array(NAVY, np.float32) * veil[..., None])
    layer = Image.new('RGB', (W, H))
    waveform(ImageDraw.Draw(layer), W * 0.06, W * 0.94, H * 0.72, H * 0.07, TEAL, int(5 * SS), seed=8, bars=True, s=SS * 1.3)
    im = add_glow(im, layer, 12 * SS, 1.0)
    im = ImageChops.lighter(im, layer)
    d = title_block(im, W / 2, 150 * SS, s * 1.25, 1.0, center=True)
    f = font('SemiBold SemiCondensed', 22 * SS)
    tracked(d, (W / 2, 82 * SS), 'GTA VI MOD  ·  BY SYST3M', f, TEAL, 0.2, 'ms')
    chips(d, W / 2, 545 * SS, ['Talk with your mic', 'NPCs that act', 'Local voices', 'Free API keys'], SS * 0.9, center=True)
    finish(im, 'cover.png', (1280, 640))


# ---------------------------------------------------------------- the F3 menu (port of drawMenu)
def menu_shot():
    SW, SH = 1920 * SS, 1080 * SS
    asp = SW / SH
    bg = sunset(SW, SH, int(SH * 0.66), int(SW * 0.62), int(SH * 0.26), seed=5)
    bg = bg.filter(ImageFilter.GaussianBlur(6 * SS))
    bg = to_img(np.asarray(bg, np.float32) * 0.62)
    im = bg.convert('RGBA')
    ov = Image.new('RGBA', (SW, SH))
    d = ImageDraw.Draw(ov)
    X = lambda v: v * SW
    Y = lambda v: v * SH

    def rr(x, y, w, h, r, c):
        r = min(r, h * 0.5, w * asp * 0.5)
        d.rounded_rectangle([X(x), Y(y), X(x + w), Y(y + h)], radius=Y(r), fill=c)

    def txt(t, x, y, size, c, align=0, kind='SemiLight SemiCondensed'):
        f = font('segoe', Y(size)) if kind == 'segoe' or '→' in t else font(kind, Y(size))
        anc = ['la', 'ma', 'ra'][align]
        d.text((X(x), Y(y)), t, font=f, fill=c, anchor=anc)
        return d.textlength(t, font=f) / SW

    def hexc(v, a=None):
        return ((v >> 24) & 255, (v >> 16) & 255, (v >> 8) & 255, (v & 255) if a is None else a)

    kAccent, kSub, kSec, kLine = hexc(0x2EC4B6FF), hexc(0x8A919BFF), hexc(0x5C6470FF), hexc(0xFFFFFF14)
    rows = [('Mod enabled', 'Yes', 0), ('ARTIFICIAL INTELLIGENCE', None, 1), ('AI priority', 'Gemini → Groq', 0),
            ('Model', 'Gemini 3.5 Flash-Lite', 0), ('Gemini key', '••••x9Qk', 0), ('Groq key', '••••7fTa', 0),
            ('AUDIO', None, 1), ('Microphone', 'Headset Microphone', 0), ('Voice output', 'Speakers', 0),
            ('Test the mic (3 s then playback)', '', 0), ('NPC VOICES', None, 1), ('Voice engine', 'Local (PC)', 0),
            ('   Local service', 'ready, 30 voices', 0), ('NPCS & CONTROLS', None, 1), ('Push-to-talk key (hold)', 'B', 0),
            ('NPC language', 'English', 0), ('NPC compliance', 'Easy', 0)]
    sel = 11
    W_, x, y0, padX = 0.245, 0.026, 0.105, 0.0105
    rowH, secH, headH = 0.0262, 0.0255, 0.066
    listH = sum(secH if r[2] else rowH for r in rows)
    hint = ['Local (PC): Whisper + Qwen on your GPU, needed for', 'Groq']
    hintH = 0.008 + 0.0185 * len(hint)
    footH = 0.034
    H_ = headH + 0.008 + listH + 0.006 + hintH + footH
    for i in (3, 2, 1):
        rr(x - 0.002 * i / asp, y0 - 0.002 * i + 0.004, W_ + 0.004 * i / asp, H_ + 0.004 * i, 0.016, (0, 0, 0, 38))
    rr(x, y0, W_, H_, 0.012, hexc(0x0B0F14F0))
    rr(x, y0, W_, headH, 0.012, hexc(0x111720F4))
    d.rectangle([X(x), Y(y0 + headH - 0.012), X(x + W_), Y(y0 + headH)], fill=hexc(0x111720F4))
    txt('L E O N I D A', x + padX, y0 + 0.0085, 0.0135, kAccent, 0, 'SemiLight SemiCondensed')
    vw = txt('VOICES', x + padX, y0 + 0.0245, 0.034, WHITE + (255,), 0, 'Bold Condensed')
    txt('dev by syst3m', x + padX + vw + 0.006, y0 + 0.0405, 0.0118, kSec, 0, 'Light')
    xr = x + W_ - padX
    rr(xr - 0.0085 / asp, y0 + 0.0175, 0.0085 / asp, 0.0085, 0.0043, hexc(0x3DDC84FF))
    txt('LOCAL READY', xr - 0.014 / asp, y0 + 0.0135, 0.0145, hexc(0xD8DCE2FF), 2)
    txt('GEMINI  »  GROQ', xr, y0 + 0.036, 0.0128, kSub, 2)
    for i in range(24):
        c = kAccent[:3] + (int(255 * (1 - i / 24)),)
        d.rectangle([X(x + W_ * i / 24), Y(y0 + headH - 0.0022), X(x + W_ * (i + 1) / 24 + 0.0005), Y(y0 + headH)], fill=c)
    y = y0 + headH + 0.008
    top = []
    for r in rows:
        top.append(y)
        y += secH if r[2] else rowH
    rr(x + 0.005, top[sel] + 0.0012, W_ - 0.010, rowH - 0.0024, 0.006, kAccent[:3] + (0x24,))
    rr(x + 0.005, top[sel] + 0.005, 0.0032 / asp * 1.6, rowH - 0.010, 0.0016, kAccent)
    for i, (label, val, head) in enumerate(rows):
        ty = top[i]
        if head:
            lw = txt(label, x + padX, ty + 0.0085, 0.0128, kSec, 0, 'SemiBold SemiCondensed')
            d.rectangle([X(x + padX + lw + 0.006), Y(ty + 0.0155), X(x + W_ - padX), Y(ty + 0.0155 + 0.0011)], fill=kLine)
            continue
        s_ = i == sel
        lx = x + padX + 0.006
        if label.startswith('   '):
            label = label[3:]
            txt('›', lx, ty + 0.0045, 0.0175, kSec)
            lx += 0.009
        txt(label, lx, ty + 0.0045, 0.0178, WHITE + (255,) if s_ else hexc(0xD9DCE1FF))
        xr2 = x + W_ - padX - 0.004
        if val in ('Yes', 'No'):
            th, tw = 0.0135, 0.026 / asp
            on = val == 'Yes'
            rr(xr2 - tw, ty + (rowH - th) / 2, tw, th, th / 2, kAccent if on else hexc(0x353B45FF))
            k = th - 0.0036
            kx = xr2 - k / asp - 0.0018 / asp if on else xr2 - tw + 0.0018 / asp
            rr(kx, ty + (rowH - k) / 2, k / asp, k, k / 2, WHITE + (255,))
            continue
        if val:
            vx = xr2 - 0.010 if s_ else xr2
            w2 = txt(val, vx, ty + 0.0055, 0.0162, kAccent if s_ else kSub, 2)
            if s_:
                txt('›', xr2, ty + 0.0045, 0.0175, kAccent, 2)
                txt('‹', vx - w2 - 0.008, ty + 0.0045, 0.0175, kAccent, 2)
    # scroll bar
    sy, sh = y0 + headH + 0.008, listH
    rr(x + W_ - 0.0042 / asp * 1.3, sy, 0.0026 / asp * 1.3, sh, 0.0013, (255, 255, 255, 16))
    rr(x + W_ - 0.0042 / asp * 1.3, sy, 0.0026 / asp * 1.3, sh * 0.72, 0.0013, (255, 255, 255, 85))
    y = y0 + headH + 0.008 + listH + 0.006
    for i, h in enumerate(hint):
        txt(h, x + padX, y + 0.004 + 0.0185 * i, 0.0138, kSub)
    y += hintH
    d.rectangle([X(x + padX), Y(y), X(x + W_ - padX), Y(y + 0.0011)], fill=kLine)
    kx = x + padX
    for cap, word in (('↑↓', 'move'), ('←→', 'change'), ('↵', 'select'), ('F3', 'close')):
        f = font('symbol', Y(0.0125)) if not cap.isascii() else font('SemiLight SemiCondensed', Y(0.0125))
        cw = max(0.018 / asp * 1.2, d.textlength(cap, font=f) / SW + 0.009 / asp * 1.2)
        rr(kx, y + 0.0095, cw, 0.0165, 0.004, hexc(0x232A33FF))
        d.text((X(kx + cw / 2), Y(y + 0.0115)), cap, font=f, fill=hexc(0xE6E9EEFF), anchor='ma')
        ww = txt(word, kx + cw + 0.004, y + 0.0115, 0.0128, kSub)
        kx += cw + 0.004 + ww + 0.010
    im = Image.alpha_composite(im, ov).convert('RGB')
    # crop around the menu, larger than in game so it reads on the page
    box = (0, int(Y(0.06)), int(X(0.56)), int(Y(y0 + H_ + 0.045)))
    im = im.crop(box)
    d = ImageDraw.Draw(im)
    f = font('SemiLight', 27 * SS)
    cx = X(0.305)
    d.text((cx, Y(0.16)), 'Everything in one menu', font=font('Bold Condensed', 56 * SS), fill=WHITE)
    lines = ['F3 opens it in game.', 'AI keys, priority, voices,', 'microphone, push-to-talk key,',
             'NPC language and compliance,', 'subtitles, 3D voices, volume.']
    for i, t in enumerate(lines):
        d.text((cx, Y(0.16) + (92 + i * 44) * SS), t, font=f, fill=(222, 214, 226))
    finish(im, 'menu.png', (im.width // SS, im.height // SS))


# ---------------------------------------------------------------- how it works
def pipeline():
    W, H = 1600 * SS, 600 * SS
    s = SS
    im = to_img(vgrad(W, H, [(0, (16, 12, 30)), (1, (8, 9, 16))]))
    d = ImageDraw.Draw(im)
    d.text((W / 2, 70 * s), 'How a line works', font=font('Bold Condensed', 64 * s), fill=WHITE, anchor='ma')
    d.text((W / 2, 150 * s), 'About 1 to 2 seconds from releasing the key to the first word.', font=font('SemiLight', 28 * s),
           fill=(190, 182, 200), anchor='ma')
    steps = [('YOU', 'Hold B and talk', 'to the NPC in front', PINK),
             ('WHISPER', 'Speech to text', 'on your graphics card', ORANGE),
             ('GEMINI / GROQ', 'The NPC decides', 'what to say and do', (178, 120, 255)),
             ('QWEN3-TTS', 'Voice with an accent', 'on your graphics card', TEAL),
             ('IN GAME', 'The NPC talks in 3D', 'and really does it', (255, 214, 102))]
    n = len(steps)
    cw, ch, gap = 292 * s, 250 * s, 25 * s
    x0 = (W - (n * cw + (n - 1) * gap)) / 2
    y0 = 250 * s
    glow = Image.new('RGB', (W, H))
    gd = ImageDraw.Draw(glow)
    for i, (tag, t1, t2, col) in enumerate(steps):
        x = x0 + i * (cw + gap)
        gd.rounded_rectangle([x, y0, x + cw, y0 + ch], radius=22 * s, outline=col, width=int(3 * s))
    im = add_glow(im, glow, 16 * s, 0.5)
    d = ImageDraw.Draw(im)
    for i, (tag, t1, t2, col) in enumerate(steps):
        x = x0 + i * (cw + gap)
        rrect(d, [x, y0, x + cw, y0 + ch], 22 * s, fill=(18, 20, 30), outline=col, width=int(2 * s))
        d.ellipse([x + 26 * s, y0 + 28 * s, x + 74 * s, y0 + 76 * s], fill=col)
        d.text((x + 50 * s, y0 + 52 * s), str(i + 1), font=font('Bold', 28 * s), fill=(14, 14, 20), anchor='mm')
        tracked(d, (x + 26 * s, y0 + 112 * s), tag, font('SemiBold SemiCondensed', 22 * s), col, 0.14)
        d.text((x + 26 * s, y0 + 148 * s), t1, font=font('SemiBold', 26 * s), fill=WHITE)
        d.text((x + 26 * s, y0 + 190 * s), t2, font=font('SemiLight', 20 * s), fill=(186, 180, 196))
        if i < n - 1:
            ax = x + cw + 6 * s
            ay = y0 + ch / 2
            ax = x + cw + gap / 2
            d.polygon([(ax + 7 * s, ay), (ax - 5 * s, ay - 10 * s), (ax - 5 * s, ay + 10 * s)], fill=(160, 160, 180))
    d.text((W / 2, 545 * s), 'Only text leaves your PC with the local voices.  No local voices?  Gemini hears and speaks for you.',
           font=font('SemiLight', 24 * s), fill=(150, 146, 164), anchor='mm')
    finish(im, 'how-it-works.png', (1600, 600))


# ---------------------------------------------------------------- example conversations
def conversations():
    W, H = 1600 * SS, 900 * SS
    s = SS
    im = sunset(W, H, int(H * 0.80), int(W * 0.80), int(H * 0.22), seed=12, palms=False)
    im = to_img(np.asarray(im, np.float32) * 0.42 + np.array(NAVY, np.float32) * 0.35)
    d = ImageDraw.Draw(im)
    d.text((80 * s, 60 * s), 'Ask anything. They do it.', font=font('Bold Condensed', 66 * s), fill=WHITE)
    d.text((80 * s, 140 * s), 'Every answer comes with real actions in the game — up to 3 at once.',
           font=font('SemiLight', 28 * s), fill=(214, 206, 220))
    ex = [('Follow me and shoot everyone.', 'Stay close, I got your back!', ['follow', 'fight_all']),
          ('I give you $50 to dance for me.', 'Fifty bucks? Watch this.', ['take_money(50)', 'dance']),
          ('Steal that car and drive me to my waypoint.', 'Get in. I know a shortcut.', ['steal_car', 'chauffeur(waypoint)']),
          ('Hands up! Give me your wallet.', "Okay, okay! Don't shoot!", ['hands_up', 'give_money(120)'])]
    fy = font('SemiLight', 29 * s)
    fn = font('SemiBold', 29 * s)
    fc = font('SemiBold SemiCondensed', 22 * s)
    fl = font('SemiBold SemiCondensed', 19 * s)
    y = 230 * s
    for you, npc, acts in ex:
        # player bubble (left)
        w1 = d.textlength(you, font=fy) + 56 * s
        rrect(d, [80 * s, y, 80 * s + w1, y + 64 * s], 30 * s, fill=(48, 20, 52), outline=PINK, width=int(2 * s))
        tracked(d, (104 * s, y - 24 * s), 'YOU', fl, PINK, 0.2)
        d.text((108 * s, y + 32 * s), you, font=fy, fill=WHITE, anchor='lm')
        # npc bubble (right)
        w2 = d.textlength(npc, font=fn) + 56 * s
        xr = W - 80 * s
        rrect(d, [xr - w2, y + 34 * s, xr, y + 98 * s], 30 * s, fill=(16, 52, 52), outline=TEAL, width=int(2 * s))
        tracked(d, (xr - 24 * s, y + 10 * s), 'NPC', fl, TEAL, 0.2, 'rs')
        d.text((xr - w2 + 28 * s, y + 66 * s), npc, font=fn, fill=WHITE, anchor='lm')
        # action chips
        cx = xr - w2 - 20 * s
        for a in reversed(acts):
            cw = d.textlength(a, font=fc) + 30 * s
            rrect(d, [cx - cw, y + 46 * s, cx, y + 86 * s], 20 * s, fill=(10, 12, 18), outline=(255, 214, 102), width=int(1.5 * s))
            d.text((cx - cw / 2, y + 66 * s), a, font=fc, fill=(255, 214, 102), anchor='mm')
            cx -= cw + 10 * s
        y += 160 * s
    finish(im, 'conversations.png', (1600, 900))


# ---------------------------------------------------------------- mod sites: 16:9 banner, square icon, 16:9 gallery
def banner169():
    W, H = 1280 * SS, 720 * SS
    s = SS * 0.8
    im = sunset(W, H, int(H * 0.70), int(W * 0.5), int(H * 0.24), seed=21)
    veil = np.full((H, W), 0.0, np.float32)
    ys = np.linspace(0, 1, H)
    veil[:] = (0.6 * np.clip(1 - np.abs(ys - 0.45) * 1.7, 0, 1))[:, None]
    im = to_img(np.asarray(im, np.float32) * (1 - veil[..., None]) + np.array(NAVY, np.float32) * veil[..., None])
    layer = Image.new('RGB', (W, H))
    waveform(ImageDraw.Draw(layer), W * 0.06, W * 0.94, H * 0.70, H * 0.06, TEAL, int(5 * SS), seed=8, bars=True, s=SS * 1.3)
    im = add_glow(im, layer, 12 * SS, 1.0)
    im = ImageChops.lighter(im, layer)
    d = title_block(im, W / 2, 205 * SS, s * 1.25, 1.0, center=True)
    tracked(d, (W / 2, 140 * SS), 'GTA VI MOD  ·  BY SYST3M', font('SemiBold SemiCondensed', 22 * SS), TEAL, 0.2, 'ms')
    chips(d, W / 2, 590 * SS, ['Talk with your mic', 'NPCs that act', 'Local voices', 'Free API keys'], SS * 0.9, center=True)
    finish(im, 'banner-16x9.png', (1280, 720))


def icon():
    W = 256 * SS * 2
    im = sunset(W, W, int(W * 0.68), int(W * 0.5), int(W * 0.25), seed=31, palms=False)
    im = to_img(np.asarray(im, np.float32) * 0.55 + np.array(NAVY, np.float32) * 0.3)
    layer = Image.new('RGB', (W, W))
    waveform(ImageDraw.Draw(layer), W * 0.14, W * 0.86, W * 0.70, W * 0.13, TEAL, int(9 * SS), seed=6, bars=True, s=SS * 2.2)
    im = add_glow(im, layer, 10 * SS, 1.2)
    im = ImageChops.lighter(im, layer)
    d = ImageDraw.Draw(im)
    glow = Image.new('RGB', im.size)
    ImageDraw.Draw(glow).text((W / 2, W * 0.47), 'LV', font=font('Bold Condensed', W * 0.5), fill=PINK, anchor='ms')
    im = add_glow(im, glow, 18 * SS, 0.8)
    d = ImageDraw.Draw(im)
    d.text((W / 2, W * 0.47), 'LV', font=font('Bold Condensed', W * 0.5), fill=WHITE, anchor='ms')
    tracked(d, (W / 2, W * 0.88), 'VOICES', font('SemiBold SemiCondensed', W * 0.075), (235, 225, 240), 0.3, 'ms')
    finish(im, 'icon.png', (256, 256))


def fit169(name, out):
    """Puts an image on a 1280x720 dark sunset background, whole and centred."""
    src = Image.open(os.path.join(OUT, name)).convert('RGB')
    W, H = 1280, 720
    bg = sunset(W * SS, H * SS, int(H * SS * 0.72), int(W * SS * 0.7), int(H * SS * 0.22), seed=41, palms=False)
    bg = to_img(np.asarray(bg.filter(ImageFilter.GaussianBlur(8 * SS)), np.float32) * 0.45).resize((W, H), Image.LANCZOS)
    k = min(W * 0.94 / src.width, H * 0.94 / src.height)
    src = src.resize((int(src.width * k), int(src.height * k)), Image.LANCZOS)
    m = Image.new('L', src.size, 0)  # soft edges: no visible box
    f = int(min(src.size) * 0.06)
    ImageDraw.Draw(m).rectangle([f, f, src.width - f, src.height - f], fill=255)
    bg.paste(src, ((W - src.width) // 2, (H - src.height) // 2), m.filter(ImageFilter.GaussianBlur(f / 2)))
    bg.save(os.path.join(OUT, out), optimize=True)
    print(out, bg.size)


def gallery():
    fit169('menu.png', 'gallery-menu.png')
    fit169('how-it-works.png', 'gallery-how-it-works.png')
    Image.open(os.path.join(OUT, 'conversations.png')).convert('RGB').resize((1280, 720), Image.LANCZOS).save(
        os.path.join(OUT, 'gallery-conversations.png'), optimize=True)
    print('gallery-conversations.png (1280, 720)')


if __name__ == '__main__':
    banner()
    cover()
    menu_shot()
    pipeline()
    conversations()
    banner169()
    icon()
    gallery()
