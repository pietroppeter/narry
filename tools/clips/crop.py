# Cuts the squares of the wall out of the pictures tiles.js took, and writes them as WebP: python3 crop.py RAW OUT
# x, y, size are in the pixels of the picture; none is enlarged by more than half.
import os, sys
from PIL import Image
raw, out = sys.argv[1:3]
CUTS = {"ball": (157, 0, 640), "crystal": (120, 120, 600), "deep": (0, 0, 900), "digit": (130, 60, 420), "drop": (190, 10, 310),
        "floor": (40, 66, 600), "formula": (0, 0, 640), "globe": (60, 55, 540), "heal": (126, 0, 384),
        "julia": (0, 0, 585), "land": (107, 0, 740), "life": (84, 10, 380), "mandelbrot": (45, 0, 385), "membrane": (50, 10, 760),
        "modes": (0, 14, 440), "packard": (70, 70, 490), "rainbow": (195, 60, 510), "rings": (0, 0, 560), "roots": (105, 20, 350),
        "stars": (165, 80, 235), "sound": (62, 20, 290), "town": (107, 0, 740), "twins": (0, 0, 310), "valley": (560, 332, 304)}
os.makedirs(out, exist_ok=True)
total = 0
for name, (x, y, n) in CUTS.items():
    im = Image.open(f"{raw}/{name}.png").convert("RGB")
    assert x + n <= im.width + 2 and y + n <= im.height + 2, (name, im.size)
    im.crop((x, y, x + n, y + n)).resize((360, 360), Image.LANCZOS).save(f"{out}/{name}.webp", quality=74, method=6)
    total += os.path.getsize(f"{out}/{name}.webp")
print(len(CUTS), "pictures,", total // 1000, "kB")
# the mark: the crystal's ice alone, in blue, on nothing
im = Image.open(f"{raw}/crystal.png").convert("L").resize((720, 720), Image.LANCZOS)
mark = Image.new("RGBA", im.size)
lo, hi = (24, 96, 150), (150, 204, 232)
px, to = im.load(), mark.load()
for j in range(im.height):
    for i in range(im.width):
        v = px[i, j]
        inside = (i - 360) ** 2 + (j - 360) ** 2 < 345 ** 2
        a = min(1, max(0, (v - 112) / 24)) if inside else 0
        t = min(1, max(0, (v - 130) / 125))
        to[i, j] = tuple(round(p + (q - p) * t) for p, q in zip(lo, hi)) + (round(255 * a),)
mark.save(f"{out}/mark.webp", quality=80, method=6)
print("mark", os.path.getsize(f"{out}/mark.webp") // 1000, "kB")
