# Images of the GitHub page (docs/images), black and white only. Drawn in HTML/CSS (tools/readme-images/index.html)
# and captured with headless Chrome (or Edge) at 2x, then scaled down to the final size. No game asset.
# Usage: py tools/make_readme_images.py [view ...]     (Windows fonts Bahnschrift, Segoe UI Variable, Consolas; Pillow)
import os, subprocess, sys, tempfile
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HTML = os.path.join(ROOT, 'tools', 'readme-images', 'index.html')
OUT = os.path.join(ROOT, 'docs', 'images')
os.makedirs(OUT, exist_ok=True)
BROWSERS = [r'C:\Program Files\Google\Chrome\Application\chrome.exe', r'C:\Program Files (x86)\Google\Chrome\Application\chrome.exe',
            r'C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe', r'C:\Program Files\Microsoft\Edge\Application\msedge.exe']
SCALE = 2

# view, file, width, height (final pixels), crop to content
JOBS = [
    ('banner', 'banner.png', 1600, 560, False),
    ('conversations', 'conversations.png', 1600, 900, False),
    ('features', 'features.png', 1600, 900, False),
    ('how', 'how-it-works.png', 1600, 560, False),
    ('menu', 'menu.png', 760, 1500, True),
    ('cover', 'cover.png', 1280, 640, False),
    ('banner169', 'banner-16x9.png', 1280, 720, False),
    ('galleryConversations', 'gallery-conversations.png', 1280, 720, False),
    ('galleryFeatures', 'gallery-features.png', 1280, 720, False),
    ('galleryHow', 'gallery-how-it-works.png', 1280, 720, False),
    ('galleryMenu', 'gallery-menu.png', 1280, 720, False),
    ('icon', 'icon.png', 256, 256, False),
]


def browser():
    for b in BROWSERS:
        if os.path.exists(b):
            return b
    sys.exit('Chrome or Edge not found')


def crop_to_content(im, bg=(6, 6, 6), pad=28):
    px = im.convert('RGB').load()
    w, h = im.size
    bottom = 0
    for y in range(h - 1, -1, -1):
        if any(max(abs(px[x, y][i] - bg[i]) for i in range(3)) > 6 for x in range(0, w, 3)):
            bottom = y
            break
    return im.crop((0, 0, w, min(h, bottom + pad)))


def main():
    only = set(sys.argv[1:])
    exe = browser()
    url = 'file:///' + HTML.replace('\\', '/')
    with tempfile.TemporaryDirectory() as prof:
        for view, name, w, h, crop in JOBS:
            if only and view not in only:
                continue
            shot = os.path.join(prof, name)
            subprocess.run([exe, '--headless=new', '--disable-gpu', '--hide-scrollbars', '--no-first-run', '--no-default-browser-check',
                            f'--user-data-dir={os.path.join(prof, "p")}', f'--force-device-scale-factor={SCALE}',
                            f'--window-size={w},{h}', '--virtual-time-budget=3000', f'--screenshot={shot}',
                            f'{url}?view={view}&w={w}&h={h}'], check=True, capture_output=True, timeout=120)
            im = Image.open(shot).convert('RGB')
            if crop:
                im = crop_to_content(im, pad=24 * SCALE)
            im = im.resize((im.width // SCALE, im.height // SCALE), Image.LANCZOS)
            im = im.convert('L').convert('RGB')  # noir et blanc uniquement
            im.save(os.path.join(OUT, name), optimize=True)
            print(f'{name:28} {im.width}x{im.height}  {os.path.getsize(os.path.join(OUT, name)) // 1024} KB')


if __name__ == '__main__':
    main()
