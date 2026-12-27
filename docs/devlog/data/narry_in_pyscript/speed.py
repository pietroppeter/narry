"""narry beside NumPy on the same numbers, in whichever Python runs it: an ordinary one, or Pyodide's in WebAssembly (run.mjs). Microseconds for a call, the best of five."""
import json
import sys
import time

import numpy as np

import narry as xp


def best(f):
    f()
    n, took = 1, 0
    while took < 0.02:
        n *= 4
        start = time.perf_counter()
        for _ in range(n): f()
        took = time.perf_counter() - start
    each = [took / n]
    for _ in range(4):
        start = time.perf_counter()
        for _ in range(n): f()
        each.append((time.perf_counter() - start) / n)
    return min(each) * 1e6


rng, rows = np.random.RandomState(0), []


def beside(name, ours, theirs): rows.append({"what": name, "narry": round(best(ours), 2), "numpy": round(best(theirs), 2)})


for n in (10, 100_000):
    a, b = rng.uniform(0.1, 1, n), rng.uniform(0.1, 1, n)
    x, y = xp.asarray(a), xp.asarray(b)
    size = f"{n:,} numbers"
    beside(f"a + b, {size}", lambda: x + y, lambda: a + b)
    beside(f"sum, {size}", lambda: xp.sum(x), lambda: np.sum(a))
    beside(f"exp, {size}", lambda: xp.exp(x), lambda: np.exp(a))
    beside(f"sort, {size}", lambda: xp.sort(x), lambda: np.sort(a))
m = rng.uniform(size=(300, 300))
t = m + 9 * np.eye(300)
p, q = xp.asarray(m), xp.asarray(t)
beside("matrix product, 300 by 300", lambda: p @ p, lambda: m @ m)
beside("solve, 300 unknowns", lambda: xp.linalg.solve(q, p[:, 0]), lambda: np.linalg.solve(t, m[:, 0]))
print(json.dumps({"where": sys.platform, "python": sys.version.split()[0], "numpy": np.__version__, "narry": xp.__version__, "rows": rows}))
