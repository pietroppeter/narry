# What NumPy says on this system, and what narry says, for corners of complex functions where NumPy's answer moves from system to system.
#   PYTHONPATH=OUT/pkg python corners.py
import platform

import numpy as np
import narry as xp

inf = float("inf")
np.seterr(all="ignore")
print(platform.system(), platform.machine())
for name, numbers in {"expm1": [(0.0, 0.0), (-0.0, 0.0), (-0.0, -0.0)], "tanh": [(inf, 1.0), (inf, 2.0), (inf, -2.0), (-inf, 2.0), (0.0, inf)],
                      "acosh": [(0.0, float("nan"))]}.items():
    for re, im in numbers:
        for dt in ("complex64", "complex128"):
            z = np.asarray([complex(re, im)], dtype=dt)
            theirs, ours = getattr(np, name if name != "acosh" else "arccosh")(z)[0], complex(np.asarray(getattr(xp, name)(xp.asarray(z)))[0])
            print(f"{name}({re} {im:+}j) {dt:10}  NumPy {theirs.real} {theirs.imag:+}j   narry {ours.real} {ours.imag:+}j")
