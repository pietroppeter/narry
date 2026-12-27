# Writes colours.nim: how an eye sees each colour of the rainbow, as red, green and blue of a screen, and the index of water that the
# tests compare with. The numbers of the eye are the CIE's of 1931 and the light is daylight (D65), both as the package colour-science
# has them; the index is the formula of the IAPWS, as the package iapws has it.
#   uv run docs/devlog/data/a_rainbow_from_one_drop/colours.py > docs/devlog/data/a_rainbow_from_one_drop/colours.nim
#
# /// script
# requires-python = ">=3.11"
# dependencies = ["colour-science==0.4.6", "iapws==1.5.4", "numpy"]
# ///
import colour
import numpy as np
from iapws._iapws import _Refractive

waves = np.arange(380, 731, 10)
eye = colour.MSDS_CMFS["CIE 1931 2 Degree Standard Observer"]
day = colour.SDS_ILLUMINANTS["D65"]
xyz = np.array([eye[w] * day[w] for w in waves])
rgb = xyz @ colour.RGB_COLOURSPACES["sRGB"].matrix_XYZ_to_RGB.T
rgb = rgb / rgb.sum(axis=0)  # all the colours together are white
print("## Written by colours.py: 36 colours of light, by their wavelength in nanometres, and what each adds to the red, the green and the blue")
print("## of a screen. Together they are white. Some numbers are negative: a screen cannot show a pure colour of the rainbow.")
print("const waves* = [" + ", ".join(f"{w}.0" for w in waves) + "]")
for k, name in enumerate(["red", "green", "blue"]):
    print(f"const {name}s* = [" + ", ".join(f"{x:.6f}" for x in rgb[:, k]) + "]")
print("const waterIndex20* = [" + ", ".join(f"{_Refractive(998.2071, 293.15, w / 1000):.9f}" for w in waves) + "]")
print("  ## The refractive index of water at 20 degrees for each of them, as the package iapws computes it.")
