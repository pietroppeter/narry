"""How long draws and drawings take from Python: PYTHONPATH=<the package> python draws.py > draws.json"""
import json
import timeit

import narry as xp
import numpy as np


def best(f): return min(timeit.repeat(f, number=1, repeat=15)) * 1000


n, ours, theirs = 1_000_000, xp.random.RandomState(1), np.random.RandomState(1)
draws = [{"draw": name, "narry": round(best(lambda: f(ours)), 2), "numpy": round(best(lambda: f(theirs)), 2)} for name, f in [
    ("random_sample", lambda r: r.random_sample(n)), ("normal", lambda r: r.normal(size=n)), ("randint", lambda r: r.randint(0, 100, n)),
    ("permutation", lambda r: r.permutation(n))]]
x = xp.reshape(xp.arange(float(n)), (1000, 1000))
print(json.dumps({"about": "Milliseconds for a million numbers from Python, and for the picture of an array of a million numbers: draws.py, the best of 15.",
                  "draws": draws, "one": {"narry": round(best(lambda: ours.random()) * 1000, 1), "numpy": round(best(lambda: theirs.random_sample()) * 1000, 2)}, "drawing": round(best(lambda: xp.draw(x)), 1)}, indent=1))
