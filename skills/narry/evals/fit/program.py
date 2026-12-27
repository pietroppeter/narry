import math
import numpy as np

def huber(r, d):                                          # one number
    return 0.5 * r * r if abs(r) <= d else d * (abs(r) - 0.5 * d)

def zeta(s):                                              # one number: a sum that stops when its terms are small
    total, n = 0.0, 1
    while True:
        term = (-1) ** (n - 1) / n ** s * math.exp(-0.05 * n)
        total += term
        if abs(term) < 1e-12: return total
        n += 1

x = np.linspace(0, 4, 9)
y = np.array([1.1, 1.9, 3.2, 3.9, 30.0, 6.1, 6.8, 8.2, 8.9])
A = np.vander(x, 2)
w = np.ones(9)
for _ in range(30):                                       # a line that one far point cannot pull
    AtA = (A * w[:, None]).T @ A
    try:
        beta = np.linalg.solve(AtA, (A * w[:, None]).T @ y)
    except np.linalg.LinAlgError:
        beta = np.zeros(2)
    r = y - A @ beta
    w = np.where(np.abs(r) <= 1, 1, 1 / np.maximum(np.abs(r), 1e-12))
print(np.round(beta, 5).tolist())
print(np.round(np.vectorize(huber)(r, 1.0), 4).tolist())
print(np.round(np.vectorize(zeta)(np.array([[1.0, 2.0], [0.5, 3.0]])), 8).tolist())
bad = r > 5
y[bad] = (A @ beta)[bad]
print(int(bad.sum()), np.round(y, 3).tolist())
