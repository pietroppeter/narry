# Cuts the squares of the home page and of the page Side quests out of the pictures tiles.js took, and writes them as WebP: python3 crop.py RAW OUT [NAME ...]
# x, y, size are in the pixels of the picture; none is enlarged by more than half.
import os, sys
from PIL import Image
raw, out = sys.argv[1:3]
CUTS = {"ball": (157, 0, 640), "crystal": (120, 120, 600), "deep": (0, 0, 900), "digit": (130, 60, 420), "drop": (190, 10, 310),
        "floor": (40, 66, 600), "formula": (0, 0, 640), "globe": (60, 55, 540), "heal": (126, 0, 384),
        "julia": (0, 0, 585), "land": (107, 0, 740), "life": (84, 10, 380), "mandelbrot": (45, 0, 385), "membrane": (50, 10, 760),
        "modes": (0, 14, 440), "packard": (70, 70, 490), "rainbow": (195, 60, 510), "rings": (0, 0, 560), "roots": (105, 20, 350),
        "stars": (165, 80, 235), "sound": (62, 20, 290), "town": (107, 0, 740), "twins": (0, 0, 310), "valley": (560, 332, 304),
        # the drawings, taken at twice the size
        "cache": (0, 30, 1020), "crank": (136, 0, 1635), "few": (476, 0, 1431), "first": (0, 0, 1608), "flakes": (120, 45, 690),
        "guns": (330, 190, 540), "iverson": (296, 56, 424), "ladybird": (100, 0, 800), "line": (0, 0, 1020), "magnets": (0, 0, 1020),
        "missing": (0, 0, 912), "nan": (0, 390, 972), "numpy": (330, 0, 590), "oneloop": (190, 0, 741), "pictures": (0, 400, 400),
        "planet": (40, 0, 1359), "playground": (0, 0, 1908), "proofs": (30, 0, 980), "pyscript": (30, 160, 840), "shader": (318, 0, 1272),
        "small": (0, 0, 891), "strides": (0, 0, 414), "temporary": (0, 0, 687), "walk": (90, 30, 560), "webassembly": (244, 0, 1419),
        "why": (150, 58, 258)}
only = sys.argv[3:]
os.makedirs(out, exist_ok=True)
total = 0
for name, (x, y, n) in CUTS.items():
    if only and name not in only: continue
    im = Image.open(f"{raw}/{name}.png").convert("RGB")
    assert x + n <= im.width + 2 and y + n <= im.height + 2, (name, im.size)
    im.crop((x, y, x + n, y + n)).resize((360, 360), Image.LANCZOS).save(f"{out}/{name}.webp", quality=74, method=6)
    total += os.path.getsize(f"{out}/{name}.webp")
print(len(only or CUTS), "pictures,", total // 1000, "kB")
