"""Random numbers, beyond the standard: NumPy's `RandomState`, with its names, its arguments and its numbers. A seed gives the numbers that NumPy gives.

    rng = xp.random.RandomState(42)
    rng.normal(size=(2, 3))

There is no generator hidden in the module, so there is no `xp.random.normal`: a program makes its own, and says with which seed.
"""
import json
import os

from . import Array, _backends, _library, _name, _shape, asarray, int64

__all__ = ["RandomState"]


class RandomState:
    """A generator of random numbers. The same seed gives the same numbers, on every system; without one it starts from the system's own. `device` says where its arrays
    are made. A draw without a `size` gives one number."""

    def __init__(self, seed=None, *, device=None):
        self._h = None
        if device not in (None, *_backends):
            raise ValueError(f"narry has no backend {device!r}")
        self._device = device
        self._h = _library.generator(json.dumps(self._words(seed)))

    def __del__(self, free=_library.free_generator):
        if self._h is not None:
            free(self._h)

    def __reduce__(self):
        raise TypeError("a RandomState cannot be copied or stored: make another with the same seed")

    @staticmethod
    def _words(seed):
        if seed is None:
            seed = int.from_bytes(os.urandom(4), "little")
        return int(seed) if hasattr(seed, "__index__") and not getattr(seed, "ndim", 0) else [int(s) for s in seed]

    def seed(self, seed=None):
        """Starts again from a seed."""
        self._draw("seed", seed=self._words(seed))

    def _draw(self, name, *xs, size=None, **params):
        from . import _default
        got = _library.random(self._h, name, [x._h for x in xs], json.dumps(dict(
            params, size=[] if size is None else _shape(size), backend=self._device or _default), default=int))
        if got is None:
            return None
        got = Array(got)
        return got if size is not None or got.ndim > 0 else got._number()

    def random_sample(self, size=None):
        """Floats from 0 to 1, without the 1."""
        return self._draw("random_sample", size=size)

    random = random_sample

    def rand(self, *shape):
        """`random_sample` with the shape written as arguments."""
        return self.random_sample(shape or None)

    def uniform(self, low=0.0, high=1.0, size=None):
        """Floats from `low` to `high`."""
        return self._draw("uniform", low=float(low), high=float(high), size=size)

    def standard_normal(self, size=None):
        """Numbers of the bell curve around 0."""
        return self._draw("standard_normal", size=size)

    def randn(self, *shape):
        """`standard_normal` with the shape written as arguments."""
        return self.standard_normal(shape or None)

    def normal(self, loc=0.0, scale=1.0, size=None):
        """Numbers of the bell curve around `loc`, as wide as `scale`."""
        return self._draw("normal", loc=float(loc), scale=float(scale), size=size)

    def exponential(self, scale=1.0, size=None):
        """How long one waits for what happens every `scale` on average."""
        return self._draw("exponential", scale=float(scale), size=size)

    def randint(self, low, high=None, size=None, dtype=None):
        """Whole numbers from `low` to `high`, without `high`. With one argument, from 0 to it."""
        low, high = (0, low) if high is None else (low, high)
        return self._draw("randint", low=low, high=high, size=size, dtype=_name(dtype or int64))

    def permutation(self, x):
        """The numbers below `x` in a random order, or the rows of an array."""
        return self._draw("permutation", n=x) if isinstance(x, int) else self._draw("permutation", asarray(x))

    def shuffle(self, x):
        """Puts the rows of an array in a random order, in place."""
        if not isinstance(x, Array):
            raise TypeError("shuffle writes into an array of narry's")
        self._draw("shuffle", x)

    def choice(self, a, size=None, replace=True, p=None):
        """Some of the numbers below `a`, or some rows of an array. `p` is how likely each is, and with `replace=False` none comes twice."""
        weights = [] if p is None else [asarray(p)]
        if isinstance(a, int):
            return self._draw("choice", *weights, n=a, size=size, replace=replace, weighed=p is not None)
        return self._draw("choice", asarray(a), *weights, size=size, replace=replace, weighed=p is not None)
