import numpy as np

def kmeans(X, k, seed, steps=50):
    rng = np.random.RandomState(seed)
    centers = X[rng.permutation(len(X))[:k]]
    for step in range(steps):
        d = ((X[:, None, :] - centers[None, :, :]) ** 2).sum(axis=2)
        labels = d.argmin(axis=1)
        new = np.array([X[labels == j].mean(axis=0) if (labels == j).any() else centers[j] for j in range(k)])
        moved = np.abs(new - centers).max()
        centers = new
        if moved < 1e-9:
            break
    return centers, labels, d[np.arange(len(X)), labels].sum(), step + 1

rng = np.random.RandomState(0)
X = np.concatenate([rng.randn(40, 2) + c for c in ([0, 0], [6, 1], [-4, 5])])
centers, labels, inertia, steps = kmeans(X, 3, seed=1)
order = np.argsort(centers[:, 0])
print(np.round(centers[order], 4).tolist())
print(np.bincount(labels)[order].tolist(), round(float(inertia), 6), steps)
