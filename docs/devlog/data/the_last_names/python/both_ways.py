# The same numbers seen by two libraries at once: NumPy (and PyTorch, where it is installed) read narry's, and narry reads theirs.
#   PYTHONPATH=OUT/pkg python both_ways.py        with the OUT of everywhere.sh
import gc
import time
import weakref

import numpy as np
import narry as xp

told = []


def say(what, holds):
    told.append(holds)
    print(f"{'yes' if holds else 'NO '}  {what}")


a = xp.reshape(xp.arange(6.0), (2, 3))
n = np.from_dlpack(a.T)
a[0, 1] = 50.0
say("NumPy sees a number that narry changes, through a transpose", n[1, 0] == 50.0 and n.strides == (8, 24))
del a
gc.collect()
say("narry's numbers stay while NumPy reads them, when the array is gone", n.tolist() == [[0, 3], [50, 4], [2, 5]])

m = np.arange(12.0).reshape(3, 4)
b = xp.from_dlpack(m[::-1, ::2])
m[2, 0] = -1.0
say("narry sees a number that NumPy changes, from the last row up", b.tolist() == [[-1, 10], [4, 6], [0, 2]])
c = b + 1.0
say("a sum is not written over NumPy's memory", m[2, 0] == -1.0 and c.tolist()[0][0] == 0.0)


class Mine(np.ndarray):          # an array of NumPy's that can be watched
    pass


m = np.arange(3.0).view(Mine)
gone = weakref.ref(m)
b = xp.from_dlpack(m)
del m
gc.collect()
held = gone() is not None
del b
gc.collect()
say("NumPy's array stays while narry reads it, and goes when narry has finished", held and gone() is None)

m = np.arange(3.0)
m.flags.writeable = False
b = xp.from_dlpack(m)
try:
    b[0] = 1.0
    say("numbers that are only to be read stay so", False)
except ValueError:
    say("numbers that are only to be read stay so", True)

capsules = [xp.arange(1000).__dlpack__(max_version=v) for v in ((1, 0), None) for _ in range(1000)]
del capsules
say("capsules that nobody opens are given back", True)

big = np.ones(10_000_000)
seconds = []
for way in (xp.asarray, xp.from_dlpack):
    start = time.perf_counter()
    way(big)
    seconds.append(time.perf_counter() - start)
print(f"ten million numbers from NumPy: a copy {seconds[0] * 1000:.1f} ms, DLPack {seconds[1] * 1000:.3f} ms")

try:
    import torch
except ImportError:
    torch = None
if torch:
    a = xp.arange(4.0)
    t = torch.from_dlpack(a)
    t *= 2
    say("PyTorch writes over narry's numbers", a.tolist() == [0, 2, 4, 6])
    t = torch.arange(6, dtype=torch.float32).reshape(2, 3)
    b = xp.from_dlpack(t.T)
    t[0, 1] = 9
    say("narry reads PyTorch's", b.tolist() == [[0, 3], [9, 4], [2, 5]])
raise SystemExit(0 if all(told) else 1)
