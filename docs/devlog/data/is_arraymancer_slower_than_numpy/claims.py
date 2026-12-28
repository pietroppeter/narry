"""The operations of claims.nim in NumPy, on the same numbers: python claims.py NAME."""
import statistics
import sys
import time
import numpy as np

name = sys.argv[1]
if name == "integers":
    a, b = (np.random.RandomState(s).randint(0, 100, 1500 * 1500).reshape(1500, 1500) for s in (1, 2))
    run = lambda: (a @ b)[7, 7]
else:
    t, u = (np.random.RandomState(s).uniform(-1, 1, 1_000_000) for s in (3, 4))
    run = {"sigmoid": lambda: (1 / (1 + np.exp(-t)))[7], "a + b": lambda: (t + u)[7], "exp(a)": lambda: np.exp(t)[7],
           "tanh(a)": lambda: np.tanh(t)[7], "sin(a)": lambda: np.sin(t)[7], "sum(a)": lambda: t.sum(), "max(a)": lambda: t.max(),
           "a < b": lambda: (t < u)[7], "sort(a)": lambda: np.sort(t)[7]}[name]
answer = float(run())
times, whole = [], time.perf_counter()
while len(times) < 400 and (len(times) < 3 or time.perf_counter() - whole < 0.5):
    start = time.perf_counter()
    answer = float(run())
    times.append(1000 * (time.perf_counter() - start))
print(name, min(times), statistics.median(times), len(times), answer, sep=" | ")
