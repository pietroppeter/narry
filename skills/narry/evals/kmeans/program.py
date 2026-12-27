import numpy as np

def kmeans(X, k, seed, steps=50):
    rng = np.random.RandomState(seed)
    centres = X[rng.permutation(len(X))[:k]]
    for step in range(steps):
        d = ((X[:, None, :] - centres[None, :, :]) ** 2).sum(axis=2)
        labels = d.argmin(axis=1)
        new = np.array([X[labels == j].mean(axis=0) if (labels == j).any() else centres[j] for j in range(k)])
        moved = np.abs(new - centres).max()
        centres = new
        if moved < 1e-9:
            break
    return centres, labels, d[np.arange(len(X)), labels].sum(), step + 1

rng = np.random.RandomState(0)
X = np.concatenate([rng.randn(40, 2) + c for c in ([0, 0], [6, 1], [-4, 5])])
centres, labels, inertia, steps = kmeans(X, 3, seed=1)
order = np.argsort(centres[:, 0])
print(np.round(centres[order], 4).tolist())
print(np.bincount(labels)[order].tolist(), round(float(inertia), 6), steps)
