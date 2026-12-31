"""Writes ridges.nim: the outlines of four real mountains as the film draws them (Copernicus DEM, 30 m).

DEM=<folder of the tiles N44E007, N45E007, N45E008, N45E009, N46E011> python ridges.py ridges.nim (needs numpy and rasterio)."""
import sys
import numpy as np
from horizon import horizon
N = 160
# where one stands, the top, how many degrees fit in the picture, where the top goes (0 to 1), how far to look, the foothills end at
views = {
 "Monviso": dict(eye=(44.80, 7.60), peak=(44.66722, 7.08889), wide=17, at=0.27, far=70000, hills=24000),
 "MonteRosa": dict(eye=(45.45, 8.61), peak=(45.93194, 7.87), wide=13.5, at=0.30, far=95000, hills=52000),
 "Resegone": dict(eye=(45.80, 9.30), peak=(45.8575, 9.47194), wide=27, at=0.27, far=22000, hills=9000),
 "Sassolungo": dict(eye=(46.545, 11.62), peak=(46.52472, 11.73472), wide=38, at=0.20, far=20000, hills=4500),
}
out = ["## Written by ridges.py: the outlines of real mountains, 160 columns each, from 0 to 1 of the height of the top.", "const ridges* = {"]
for k, v in views.items():
    w = v["wide"]; full = 2 * w * max(v["at"], 1 - v["at"])          # centred on the top, then cut
    n = int(round(N * full / w)); i0 = int(n / 2 - v["at"] * N)
    rows = []
    for far in (v["far"], v["hills"]):
        a, d, b, z = horizon(v["eye"], v["peak"], full, far, up=60, n=n)
        a = a[i0:i0 + N]
        if far == v["far"]: top = a.max(); low = np.percentile(a, 3) * .6; print(k, "bearing", round(b), "eye", round(z), "top deg", round(top, 2), "at column", a.argmax(), "stretch at 280px", round(280/(top-low)/(960/w), 2))
        rows.append(np.clip((a - low) / (top - low), 0, 1))
    out.append(f'  "{k}": (far: [' + ", ".join(f"{x:.2f}" for x in rows[0]) + "],\n    near: [" + ", ".join(f"{x:.2f}" for x in rows[1]) + "]),")
out.append("}")
open(sys.argv[1], "w").write("\n".join(out) + "\n")
