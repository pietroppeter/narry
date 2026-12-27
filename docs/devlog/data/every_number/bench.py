# The Python lines of the post: NumPy's vectorize, narry's, and SciPy's own function in C. measure.sh runs it.
import math, time
import numpy as np
import scipy.special
import narry as xp

def bump(t): return 0.0 if abs(t) >= 1 else math.exp(1 - 1 / (1 - t * t))

def best(name, n, f):
    least, spent = 1e9, 0.0
    while spent < 0.4:
        t = time.perf_counter(); f(); t = time.perf_counter() - t
        least, spent = min(least, t), spent + t
    print(f"{name} | {n} | {least / n * 1e9:.3f}")

for n in (100, 100_000):
    x, a = np.linspace(0.01, 45.0, n), np.full(n, 4.0)
    best("gammainc, SciPy", n, lambda: scipy.special.gammainc(a, x))
    t = np.linspace(-1.5, 1.5, n)
    ours, f, g = xp.asarray(t), np.vectorize(bump), xp.vectorize(bump)
    best("bump, np.vectorize", n, lambda: f(t))
    best("bump, xp.vectorize", n, lambda: g(ours))
