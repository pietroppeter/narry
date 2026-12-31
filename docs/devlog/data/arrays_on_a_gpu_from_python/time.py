"""How long a few calls and a fit take from Python: NumPy, narry on the processor, narry on the GPU. Prints JSON, milliseconds, the
middle of five runs (of fifty for the ten numbers, of three for the two models). A run on the GPU ends when one number of the answer has come back.
    python time.py        (needs narry[gpu], NumPy and scikit-learn)"""
import json
import os
import platform
import statistics
import time

os.environ["SCIPY_ARRAY_API"] = "1"
import numpy as np
import sklearn
from sklearn.decomposition import PCA
from sklearn.linear_model import LogisticRegression, Ridge

import narry as xp


def middle(f, runs=5):
    f()                                  # the first one also makes the kernels
    times = []
    for _ in range(runs):
        start = time.perf_counter()
        f()
        times.append(1000 * (time.perf_counter() - start))
    return round(statistics.median(times), 3)


rng = np.random.RandomState(0)
million, side = rng.random_sample(4_000_000).astype("float32"), rng.random_sample((1500, 1500)).astype("float32")
X = rng.normal(size=(100_000, 100)).astype("float32")
y = (X @ rng.normal(size=100).astype("float32") + rng.normal(size=100_000) > 0).astype("float32")
places = {"numpy": (np, np.asarray), "cpu": (xp, xp.asarray), "gpu": (xp, lambda a: xp.asarray(a, device="gpu"))}
answers = {}
for place, (m, there) in places.items():
    a, s, Xs, ys = there(million), there(side), there(X), there(y)
    row = answers[place] = {
        "small": middle(lambda t=there(million[:10]): float(m.sum(t + 1)), 50),
        "formula": middle(lambda: float(m.mean(m.exp(-a) * (a - 0.5) ** 2))),
        "product": middle(lambda: float((s @ s)[0, 0])),
        "columns": middle(lambda: float(m.sum(Xs * Xs, axis=0)[0]))}
    with sklearn.config_context(array_api_dispatch=True):
        for name, model in [("logistic", LogisticRegression(solver="lbfgs")), ("ridge", Ridge(solver="svd")),
                            ("pca", PCA(n_components=5, svd_solver="covariance_eigh"))]:
            row[name] = middle(lambda: model.fit(Xs, ys), 3)
            if name == "logistic":
                row["score"], row["steps"] = round(float(model.score(Xs, ys)), 5), int(model.n_iter_[0])
print(json.dumps({"system": platform.platform(), "processor": platform.processor(), "cores": os.cpu_count(), "ms": answers}))
