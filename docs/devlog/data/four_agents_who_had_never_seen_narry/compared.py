# The pictures of compared.nim beside Pillow's and matplotlib's: uv run --with matplotlib --with pillow compared.py FOLDER
# It prints how much larger narry's files are than Pillow's of the same pixels, and the largest difference from matplotlib's viridis.
import os, sys
import numpy as np
from PIL import Image
import matplotlib.pyplot as plt
folder = sys.argv[1] + "/"
for name in ("table", "red_green_blue"):
    Image.open(folder + name + ".png").save(folder + "pillow.png")
    ours, theirs = (os.path.getsize(folder + n + ".png") for n in (name, "pillow"))
    print(name, ours, "bytes, Pillow", theirs, f"({100 * ours / theirs - 100:.0f}% larger)")
x, y = np.meshgrid(np.linspace(-3, 3, 256), np.linspace(-3, 3, 256))
plt.imsave(folder + "theirs.png", np.sin(x**2 + y**2))
a, b = (np.array(Image.open(folder + n).convert("RGB")).astype(int) for n in ("table.png", "theirs.png"))
print("furthest from matplotlib's viridis:", abs(a - b).max(), "of 255")
