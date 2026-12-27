# How long one call from Python takes, and a fit of scikit-learn, with narry and with NumPy on one thread: the shortest of several rounds.
# In a Python with narry, NumPy and scikit-learn: OMP_NUM_THREADS=1 SCIPY_ARRAY_API=1 python speed.py > speed.json
import json
import time

import narry as xp
import numpy as np
import sklearn
from sklearn.datasets import make_classification
from sklearn.linear_model import LogisticRegression


def shortest(f, calls=1, rounds=7):
    times = []
    for _ in range(rounds):
        start = time.perf_counter()
        for _ in range(calls):
            f()
        times.append((time.perf_counter() - start) / calls * 1e6)
    return min(times)


out = {"about": "Written by speed.py: microseconds, the shortest of 7 rounds.", "calls": [], "fits": []}
sklearn.set_config(array_api_dispatch=True)
for n, calls in ((10, 3000), (1_000_000, 10)):
    A = np.ones(n)
    a = xp.asarray(A)
    for name, ours, numpys in (
            ("x + x", lambda: a + a, lambda: A + A), ("x + 1", lambda: a + 1, lambda: A + 1), ("exp(x)", lambda: xp.exp(a), lambda: np.exp(A)),
            ("sum(x)", lambda: xp.sum(a), lambda: np.sum(A)), ("x[1:5]", lambda: a[1:5], lambda: A[1:5]), ("float(x[3])", lambda: float(a[3]), lambda: float(A[3])),
            ("asarray(x)", lambda: xp.asarray(A), lambda: A.copy()), ("asarray(x, copy=False)", lambda: xp.asarray(A, copy=False), lambda: np.asarray(A))):
        out["calls"].append({"items": n, "call": name, "narry": shortest(ours, calls), "numpy": shortest(numpys, calls)})
for n in (100, 10_000, 100_000):
    X, y = make_classification(n, 20, random_state=0)
    a, b = xp.asarray(X), xp.asarray(y)
    out["fits"].append({"rows": n, "narry": shortest(lambda: LogisticRegression().fit(a, b), 1, 5), "numpy": shortest(lambda: LogisticRegression().fit(X, y), 1, 5)})
print(json.dumps(out, indent=1))
