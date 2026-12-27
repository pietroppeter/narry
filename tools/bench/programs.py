"""The programs of programs.nim in Python, on the same numbers.

    python programs.py NAME [float32] [numpy|narry|gpu]

`numpy`: NumPy, and scikit-learn for the two models. `narry`: narry's Python package on the processor, `gpu` on the GPU, with scikit-learn's
own code running on its arrays. It prints programs.nim's line: name | best ms | middle ms | runs | answer."""
import os
import statistics
import sys
import time
import warnings

os.environ["SCIPY_ARRAY_API"] = "1"
import numpy as np

name = sys.argv[1]
dtype = "float32" if "float32" in sys.argv[2:] else "float64"
library = next((a for a in sys.argv[2:] if a in ("narry", "gpu")), "numpy")
if library == "numpy":
    xp, place = np, np.asarray
else:
    import narry as xp
    place = xp.asarray if library == "narry" else lambda a: xp.asarray(a, device="gpu")
warnings.simplefilter("ignore")


def there(a): return place(np.asarray(a).astype(dtype))
def table(rows, columns, seed): return there(np.random.RandomState(seed).uniform(-1, 1, (rows, columns)))


def planets(x, v):
    for _ in range(200):
        far = xp.sum(x * x, axis=1, keepdims=True)
        v = v - 0.001 * x / (far * xp.sqrt(far))
        x = x + 0.001 * v
    return xp.sum(x * x)


def bell(x): return xp.mean(xp.exp(-0.5 * xp.square((x - 0.1) / 0.7)) / 1.7546)


def standardise(t): return xp.sum(xp.abs((t - xp.mean(t, axis=0)) / xp.std(t, axis=0)))


def clusters(points, centres):
    far = xp.sum(points * points, axis=1, keepdims=True) - 2.0 * (points @ centres.T) + xp.sum(centres * centres, axis=1)
    return xp.sum(xp.argmin(far, axis=1))


def life(a):
    for _ in range(10):
        near = xp.roll(a, 1, axis=0) + xp.roll(a, -1, axis=0)
        n = near + xp.roll(near + a, 1, axis=1) + xp.roll(near + a, -1, axis=1)
        a = xp.astype((n == 3) | ((n == 2) & (a == 1)), xp.int32)
    return xp.sum(a)


def learn(X, y):
    w = there(np.zeros(20))
    for _ in range(10):
        chance = 1.0 / (1.0 + xp.exp(-(X @ w)))
        w = w - 0.5 * (X.T @ (chance - y)) / 100_000.0
    return xp.sum(xp.abs(w))


def chances(scores):
    e = xp.exp(scores - xp.max(scores, axis=1, keepdims=True))
    return xp.sum(xp.square(e / xp.sum(e, axis=1, keepdims=True)))


def orders(x):
    ordered = xp.sort(x)
    return float(ordered[500_000]) + float(xp.max(xp.unique_counts(ordered).counts))


def over(x, limit): return xp.mean(x[x > limit])
def spectrogram(sound, window): return xp.sum(xp.square(xp.abs(xp.fft.rfft(sound * window))))


def job():
    """What is timed, ready to run."""
    if name == "planets":
        x, v = table(5, 2, 1) + 2.0, table(5, 2, 2) * 0.1
        return lambda: planets(x, v)
    if name in ("bell", "over"):
        x = table(1_000_000, 1, 3 if name == "bell" else 10)[:, 0]
        return (lambda: bell(x)) if name == "bell" else (lambda: over(x, 0.2))
    if name == "standardise":
        t = table(100_000, 20, 4)
        return lambda: standardise(t)
    if name == "clusters":
        points, centres = table(100_000, 10, 5), table(16, 10, 6)
        return lambda: clusters(points, centres)
    if name == "life":
        board = place(np.random.RandomState(7).randint(0, 2, 512 * 512).astype("int32").reshape(512, 512))
        return lambda: life(board)
    if name == "learn":
        X = np.random.RandomState(8).uniform(-1, 1, (100_000, 20))
        rows, y = there(X), there(X[:, 0] + X[:, 1] > 0)
        return lambda: learn(rows, y)
    if name == "chances":
        scores = table(100_000, 10, 16) * 3.0
        return lambda: chances(scores)
    if name == "orders":
        x = there(np.random.RandomState(9).randint(0, 1000, 1_000_000))
        return lambda: orders(x)
    if name == "product":
        a, b = table(500, 500, 11), table(500, 500, 12)
        return lambda: xp.sum(xp.abs(a @ b))
    if name == "solve":
        a = table(500, 500, 13)
        b = a[:, 0] * 2.0
        return lambda: xp.sum(xp.linalg.solve(a, b))
    if name == "spectrogram":
        sound = there(np.random.RandomState(14).uniform(-1, 1, (1024, 1024)))
        window = there(0.5 - 0.5 * np.cos(np.arange(1024.0) * 6.283185307179586 / 1024.0))
        return lambda: spectrogram(sound, window)
    import sklearn
    sklearn.set_config(array_api_dispatch=library != "numpy")
    if name == "fit":
        from sklearn.linear_model import LogisticRegression
        rng = np.random.RandomState(42)
        truth, rows = rng.uniform(-1, 1, (64, 10)), rng.uniform(-1, 1, (10_000, 64))
        y = place(np.argmax(rows @ truth + rng.uniform(-2, 2, (10_000, 10)), axis=1).astype("int32"))
        X = there(rows)
        return lambda: xp.sum(xp.abs(LogisticRegression().fit(X, y).coef_))
    if name == "pca":
        from sklearn.decomposition import PCA
        X = table(100_000, 50, 15)
        return lambda: xp.sum(PCA(5, svd_solver="covariance_eigh").fit(X).explained_variance_)
    sys.exit(f"no program {name}")


run = job()
answer = float(run())
times, whole = [], time.perf_counter()
while len(times) < 400 and (len(times) < 5 or time.perf_counter() - whole < 0.5):
    start = time.perf_counter()
    answer = float(run())
    times.append(1000 * (time.perf_counter() - start))
print(name, min(times), statistics.median(times), len(times), answer, sep=" | ")
