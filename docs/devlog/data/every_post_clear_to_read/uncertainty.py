# The factor of a new text beside an old one in the readers' lists, with its uncertainty: python3 uncertainty.py (needs NumPy).
# The page computes the factor with narry's pinv; this adds the standard error. Python because NumPy checks narry here.
import json, math, os
import numpy as np

rows = json.load(open(os.path.join(os.path.dirname(__file__), "results.json")))["readings"]
posts = sorted({r["post"] for r in rows})
A, y = np.zeros((len(rows), len(posts) + 8)), np.zeros(len(rows))
for i, r in enumerate(rows):
    A[i, posts.index(r["post"])] = 1
    if r["reader"]: A[i, len(posts) + r["reader"] - 1] = 1
    A[i, -1] = r["text"] == "new"
    y[i] = math.log(1000 * r["sentences"] / r["words"])
b, rest, _, _ = np.linalg.lstsq(A, y, rcond=None)
error = math.sqrt(rest[0] / (len(rows) - A.shape[1]) * np.linalg.inv(A.T @ A)[-1, -1])
print("factor %.2f, from %.2f to %.2f (two standard errors)" % tuple(math.exp(b[-1] + k * error) for k in (0, -2, 2)))
