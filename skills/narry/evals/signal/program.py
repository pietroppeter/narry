import numpy as np

t = np.arange(512) / 128.0
rng = np.random.RandomState(3)
y = 0.4 * t + 1.5 * np.sin(2 * np.pi * 7 * t) + 0.8 * np.cos(2 * np.pi * 19.5 * t) + 0.2 * rng.randn(512)
A = np.stack([t, np.ones_like(t)], axis=1)
slope, start = np.linalg.solve(A.T @ A, A.T @ y)          # the straight line under it
flat = y - A @ np.array([slope, start])
power = np.abs(np.fft.rfft(flat * np.hanning(512))) ** 2
freqs = np.fft.rfftfreq(512, d=1 / 128)
p, top = power.copy(), []
for _ in range(2):                                        # the two strongest, two places apart at least
    i = int(p.argmax())
    top.append(float(freqs[i]))
    p[max(0, i - 2):i + 3] = 0
total = np.concatenate([[0.0], np.cumsum(flat)])
smooth = (total[9:] - total[:-9]) / 9                     # a moving average
print(round(float(slope), 4), round(float(start), 4), top)
print(smooth.shape, np.round(smooth[:4], 4).tolist(), round(float(smooth.std()), 5))
print(np.round(np.where(np.abs(flat) > 2, np.sign(flat) * 2, flat)[::100], 3).tolist())
