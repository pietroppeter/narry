"""narry: an array library written in Nim, with the names of the Python array API standard.

    import narry as xp
    x = xp.asarray([[1.0, 2.0], [3.0, 4.0]])
    xp.sum(x, axis=0)

Libraries that take arrays of the standard, such as scikit-learn and SciPy, take narry's. The functions are those of
https://data-apis.org/array-api/latest/, with the extensions `narry.linalg` and `narry.fft`. The arithmetic is all in Nim: here
are only the names, and what Python writes between brackets.
"""
import builtins
import ctypes
import itertools
import json
import math
import sys

from . import _library as _door
from ._library import LinAlgError as _LinAlgError

__array_api_version__ = "2025.12"
_here = sys.modules[__name__]
__version__ = _door.version()


class DType:
    def __init__(self, name, letter, bits):
        self.name, self._letter, self._bits = name, letter, bits

    def __repr__(self):
        return f"narry.{self.name}"


_dtypes = [DType(n, l, b) for n, l, b in [
    ("bool", "b", 8), ("int8", "i", 8), ("int16", "i", 16), ("int32", "i", 32), ("int64", "i", 64),
    ("uint8", "u", 8), ("uint16", "u", 16), ("uint32", "u", 32), ("uint64", "u", 64),
    ("float32", "f", 32), ("float64", "f", 64), ("complex64", "c", 64), ("complex128", "c", 128)]]
_backends = _door.backends()
globals().update({d.name: d for d in _dtypes})
_named = {d.name: d for d in _dtypes}
_by_letter = {f"{d._letter}{d._bits // 8}": d for d in _dtypes}
_bool, _int64, _float64, _complex128 = _named["bool"], _named["int64"], _named["float64"], _named["complex128"]
e, inf, nan, pi, newaxis = math.e, math.inf, math.nan, math.pi, None
_default = "cpu"


def set_backend(name):
    """Which of narry's backends a new array is made on: one of `__array_namespace_info__().devices()`."""
    global _default
    _default = _on(name)


_gpu = None                                              # its name, once it has been opened
_holds = {}


def _on(device):
    """The backend a call names, or the one of who names none. The first time it is the GPU, that is opened."""
    global _gpu
    if device is None:
        return _default
    if device == "gpu" and "gpu" not in _backends:
        raise RuntimeError("no array on a GPU here: in a web page narry for Python computes on the processor")
    if device not in _backends:
        raise ValueError(f"narry has no device {device!r}: it has {', '.join(_backends)}")
    if device == "gpu" and _gpu is None:
        try:
            _gpu = _door.say("open_gpu", [], json.dumps({"library": _door.webgpu()}))
        except ValueError as e:
            raise RuntimeError(f"no array on a GPU here: {e}") from None
    return device


def _held(device):
    """What a device holds: the dtypes by name, and what stands there for a float, a complex and a whole number that came without a dtype."""
    if device not in _holds:
        _holds[device] = json.loads(_door.say("dtypes", [], json.dumps({"backend": device})))
    return _holds[device]


def _fitted(d, device):
    """A dtype nobody named, or the one that a device without it uses in its place: a GPU has no `float64`."""
    if device == "cpu" or d.name in _held(device)["held"]:
        return d
    return _named[_held(device)[{"f": "float", "c": "complex"}.get(d._letter, "int")]]


def _there(d, device):
    """A dtype that a program named, on a device. A GPU has whole numbers of 32 bits only, and other libraries ask for `int64` without a thought, for labels
    and for places: there it means `int32` (decision 0131). `float64` is an error: `dtype=xp.float32` says that the last digits may go."""
    if d is None or device == "cpu" or d._letter not in "iu" or d.name in _held(device)["held"]:
        return d
    return _named["int32" if d._letter == "i" else "uint32"]


def _moved(x, device):
    """An array on another device. Whole numbers that would not fit there are an error, before they are lost."""
    d = _there(x.dtype, device)
    if d is not x.dtype:
        if x.size and d._bits < x.dtype._bits and not (_fits(int(min(x)), d) and _fits(int(max(x)), d)):
            raise OverflowError(f"whole numbers that {device} cannot hold: there they have 32 bits, up to {iinfo(d).max}")
        x = _one("astype", x, dtype=d.name)
    return _one("to", x, backend=device)


def _call(name, *xs, **params):
    got = _door.call(name, [x._h for x in xs], json.dumps(params, default=int) if params else "")
    return [Array(h) for h in got]


def _one(name, *xs, **params):
    return _call(name, *xs, **params)[0]


class Array:
    __slots__ = ("_h", "_about", "__weakref__")

    def __init__(self, handle):
        self._h, self._about = handle, None

    def __del__(self, free=_door.free):
        free(self._h)

    def _describe(self):
        if self._about is None:
            d, shape, backend = _door.describe(self._h)
            self._about = _dtypes[d], tuple(shape), _backends[backend]
        return self._about

    dtype = property(lambda self: self._describe()[0])
    shape = property(lambda self: self._describe()[1])
    device = property(lambda self: self._describe()[2])
    ndim = property(lambda self: len(self.shape))
    size = property(lambda self: math.prod(self.shape))
    T = property(lambda self: _one("matrix_transpose", self))
    mT = property(lambda self: _one("matrix_transpose", self))

    def __array_namespace__(self, *, api_version=None):
        """The one question a library asks to find the functions that go with an array."""
        return _here

    def to_device(self, device, /, *, stream=None):
        return _moved(self, _on(device))

    # ---- numbers out: NumPy, a Python number, text
    def _bytes(self):
        d = self.dtype
        raw = bytearray(builtins.max(1, self.size * d._bits // 8))
        _door.read(self._h, ctypes.addressof((ctypes.c_char * len(raw)).from_buffer(raw)))
        return raw

    def __array__(self, dtype=None, copy=None):
        """NumPy's own array, with numbers of its own unless `copy=False` asks for narry's."""
        import numpy
        if copy is False:
            a = numpy.from_dlpack(self)
            if dtype is not None and numpy.dtype(dtype) != a.dtype:
                raise ValueError("another dtype needs a copy")
            return a
        a = numpy.frombuffer(self._bytes(), _numpys(self.dtype), self.size).reshape(self.shape)
        return a if dtype is None else a.astype(dtype)

    def __reduce__(self):  # for pickle and copy.deepcopy, which other libraries use on their settings
        return _unpacked, (self.dtype.name, self.shape, bytes(self._bytes()), self.device)

    # ---- lending the numbers to another library, without a copy: DLPack
    def __dlpack_device__(self, /):
        return 1, 0                                      # the processor's memory

    def __dlpack__(self, /, *, stream=None, max_version=None, dl_device=None, copy=None):
        if dl_device is not None and tuple(int(n) for n in dl_device) != (1, 0):
            raise BufferError("narry's numbers are in the processor's memory, device (1, 0)")
        if self.device != "cpu":
            if copy is False:
                raise BufferError(f"the array is on {self.device}: without a copy its numbers have no address")
            self = self.to_device("cpu")
        return _door.lend(self._h, copy is True, max_version is None or max_version[0] < 1)

    def _number(self):
        if self.size != 1:
            raise TypeError("only an array of one item is a number")
        if self.device != "cpu":
            self = self.to_device("cpu")
        kind = {"b": ctypes.c_bool, "i": ctypes.c_int64, "u": ctypes.c_uint64, "f": ctypes.c_double}
        wide = {"b": _bool, "i": _int64, "u": _named["uint64"], "f": _float64, "c": _complex128}[self.dtype._letter]
        raw = (self if self.dtype is wide else astype(self, wide))._bytes()
        if self.dtype._letter == "c":
            return complex(*(ctypes.c_double * 2).from_buffer(raw))
        return kind[self.dtype._letter].from_buffer(raw).value

    def __bool__(self): return builtins.bool(self._number())
    def __int__(self): return int(self._number())
    def __float__(self): return float(self._number())
    def __complex__(self): return complex(self._number())
    def __index__(self):
        if self.dtype._letter not in "iu":
            raise TypeError("only whole numbers can be an index")
        return self._number()

    def __len__(self):
        if self.ndim == 0:
            raise TypeError("an array with no axis has no length")
        return self.shape[0]

    def __iter__(self): return iter(unstack(self))

    def tolist(self):
        if self.ndim == 0:
            return self._number()
        return [x.tolist() for x in self]

    def _repr_svg_(self): return draw(self)              # what a notebook shows

    def __str__(self): return _door.text(self._h)
    def __repr__(self): return f"narry.Array({self}, dtype={self.dtype.name})"

    # ---- brackets, as Python writes them, in narry's requests
    def _view(self, key):
        """What the slices and the whole numbers of a key read; the arrays that pick, by axis; and whether something stands
        between them, when NumPy puts the axes they give first."""
        key = list(key) if isinstance(key, tuple) else [key]
        for i, k in enumerate(key):
            if isinstance(k, builtins.bool) or isinstance(k, (list, range)) or type(k).__module__ == "numpy" and hasattr(k, "__array_interface__"):
                key[i] = asarray(k, device=self.device)
        used = builtins.sum(k.ndim if isinstance(k, Array) and k.dtype is _bool else 1 for k in key if k is not None and k is not Ellipsis)
        if used > self.ndim:
            raise IndexError(f"{used} indices for an array with {self.ndim} axes")
        dots = [i for i, k in enumerate(key) if k is Ellipsis]
        if len(dots) > 1:
            raise IndexError("only one ... can stand for the axes not named")
        if dots:
            key[dots[0]:dots[0] + 1] = [slice(None)] * (self.ndim - used)
        else:
            key += [slice(None)] * (self.ndim - used)
        x, axis, picks, places = self, 0, {}, []
        for place, k in enumerate(key):
            if k is None:
                x = _one("expand_dims", x, axis=axis)
                axis += 1
            elif isinstance(k, slice):
                if k != slice(None):
                    part = {n: v.__index__() for n, v in (("start", k.start), ("stop", k.stop)) if v is not None}
                    x = _one("slice", x, axis=axis, step=1 if k.step is None else k.step.__index__(), **part)
                axis += 1
            else:
                places.append(place)
                if isinstance(k, Array) and (k.ndim > 0 or k.dtype is _bool):
                    if k.dtype is _bool and k.shape != x.shape[axis:axis + k.ndim]:
                        raise IndexError(f"a mask of shape {k.shape} on axes of shape {x.shape[axis:axis + k.ndim]}")
                    if k.dtype._letter not in "biu":
                        raise IndexError(f"an array of {k.dtype.name} is no index")
                    picks[axis] = k
                    axis += k.ndim if k.dtype is _bool else 1
                else:
                    at, n = k.__index__(), x.shape[axis]
                    if not -n <= at < n:
                        raise IndexError(f"index {at} on an axis of length {n}")
                    x = _one("pick", x, axis=axis, at=at % n)
        return x, picks, len(places) > 0 and places[-1] - places[0] + 1 > len(places)

    def _one_axis(self, picks):
        """The array with the axes that are picked from joined into one, the positions on it, and which axis it is."""
        each = {}
        for a, k in picks.items():
            if k.dtype is _bool:
                each.update((a + i, w) for i, w in enumerate(nonzero(k)))
            else:
                each[a] = k
        axes = sorted(each)
        first = axes[0] if axes == list(range(axes[0], axes[0] + len(axes))) else 0
        x = self
        if axes != list(range(first, first + len(axes))):  # apart: the ones that are picked from come first
            x = permute_dims(x, axes + [a for a in range(x.ndim) if a not in axes])
        lengths = x.shape[first:first + len(axes)]
        flat = 0
        for n, k in zip(lengths, broadcast_arrays(*(astype(each[a], _fitted(_int64, self.device)) for a in axes))):
            if k.size > 0 and _bool_of(any((k < -n) | (k >= n))):
                raise IndexError(f"an index on an axis of length {n} is outside it")
            flat = flat * n + where(k < 0, k + n, k)
        return x, flat, first, len(axes)

    def __getitem__(self, key):
        x, picks, apart = self._view(key)
        if not picks:
            return x
        (axis, k), = list(picks.items())[:1]
        if len(picks) == 1 and k.dtype is _bool and k.ndim > 0:
            if k.ndim > 1:  # a mask over several axes: those axes become one
                x = reshape(x, x.shape[:axis] + (k.size,) + x.shape[axis + k.ndim:])
                k = reshape(k, (k.size,))
            got, count = _one("take_where", x, k, axis=axis), 1
        elif k.dtype is _bool and k.ndim == 0:  # x[True]
            x = _one("expand_dims", x, axis=axis)
            return _one("take_where", x, reshape(k, (1,)), axis=axis)
        else:
            x, flat, axis, axes = x._one_axis(picks)
            if axes > 1:
                x = reshape(x, x.shape[:axis] + (math.prod(x.shape[axis:axis + axes]),) + x.shape[axis + axes:])
            got, count = _one("take", x, flat, axis=axis), flat.ndim
        if apart and axis > 0:
            order = list(range(axis, axis + count))
            got = permute_dims(got, order + [a for a in range(got.ndim) if a not in order])
        return got

    def __setitem__(self, key, value):
        x, picks, apart = self._view(key)
        value = _beside(x, value)
        if value.dtype is not x.dtype:
            if result_type(value.dtype, x.dtype) is not x.dtype and _rank[value.dtype._letter] > _rank[x.dtype._letter]:
                raise TypeError(f"{value.dtype.name} does not go into an array of {x.dtype.name}: astype says how")
            value = astype(value, x.dtype)
        if not picks:
            _call("write", x, value)
            return
        (axis, k), = list(picks.items())[:1]
        if len(picks) == 1 and k.dtype is _bool and value.ndim == 0:
            mask = reshape(k, k.shape + (1,) * (x.ndim - axis - k.ndim))
            _call("write_where", x, mask, value)
            return
        if k.dtype is _bool and k.ndim == 0 and len(picks) == 1:
            if k:
                x[...] = value[0] if value.ndim > x.ndim else value
            return
        x, flat, axis, axes = x._one_axis(picks)
        rest = x.shape[:axis] + x.shape[axis + axes:]
        if apart and axis > 0:  # the value has the picked axes first, and the array has them at `axis`
            value = broadcast_to(value, flat.shape + rest)
            value = permute_dims(value, list(range(flat.ndim, flat.ndim + axis)) + list(range(flat.ndim)) + list(range(flat.ndim + axis, value.ndim)))
        else:
            value = broadcast_to(value, x.shape[:axis] + flat.shape + x.shape[axis + axes:])
        _call("scatter", x, flat, value, axis=axis, axes=axes)


def _unpacked(dtype, shape, raw, device):
    keep = ctypes.create_string_buffer(raw, builtins.max(1, len(raw)))
    return Array(_door.from_address(dtype, shape, _rows(shape), ctypes.addressof(keep), device))


def _rows(shape):
    """The strides of numbers in reading order, counted in items."""
    steps = [1] * len(shape)
    for i in range(len(shape) - 2, -1, -1):
        steps[i] = steps[i + 1] * shape[i + 1]
    return steps


def _numpys(d):
    return f"{'|' if d._bits == 8 else '<'}{d._letter}{d._bits // 8}"


_bool_of = builtins.bool
_rank = {"b": 0, "u": 1, "i": 1, "f": 2, "c": 3}


def _with(d, value):
    """The dtype of a Python number beside an array of dtype `d`: the array's own, when the number fits its family."""
    if isinstance(value, builtins.bool):
        return d
    if isinstance(value, int):
        return _int64 if d is _bool else d
    if isinstance(value, float):
        return d if d._letter in "fc" else _float64
    return d if d._letter == "c" else _named["complex64" if d is _named["float32"] else "complex128"]


def _beside(x, value):
    """What stands beside an array, as an array."""
    if isinstance(value, Array):
        return value
    if not isinstance(value, (int, float, complex)):
        return asarray(value)
    d = _bool if isinstance(value, builtins.bool) and x.dtype is _bool else _with(x.dtype, value)
    return full((), value, dtype=_fitted(d, x.device), device=x.device)


def _fits(value, d):
    return d._letter not in "iu" or iinfo(d).min <= value <= iinfo(d).max


def _outside(x, value):
    """Whether a number is a whole one that the whole numbers of an array cannot hold, as 300 beside `uint8`."""
    return type(value) is int and isinstance(x, Array) and not _fits(value, x.dtype)


def _pair(name):
    def f(x1, x2, /):
        if not isinstance(x1, Array):
            x1 = _beside(x2, x1)
        return _one(name, x1, _beside(x1, x2))
    f.__name__ = name
    return f


def _comparison(name):
    plain = _pair(name)

    def f(x1, x2, /):
        # beside a number outside its dtype every item compares alike: as 0 does
        if _outside(x1, x2):
            return full(x1.shape, getattr(int, _in_python[name])(0, x2), device=x1.device)
        if _outside(x2, x1):
            return full(x2.shape, getattr(int, _in_python[name])(x1, 0), device=x2.device)
        return plain(x1, x2)
    f.__name__ = name
    return f


def divide(x1, x2, /):
    if _outside(x1, x2) or _outside(x2, x1):  # whole numbers are divided as floats
        x1, x2 = (float(x) if type(x) is int else x for x in (x1, x2))
    return _divide(x1, x2)


def pow(x1, x2, /):
    if isinstance(x1, Array) and type(x2) in (int, float) and math.isfinite(x2) and (
            x1.dtype._letter in "fc" or x1.dtype._letter in "iu" and isinstance(x2, float)):
        return _one("pow_number", x1, to=float(x2))
    return _pow(x1, x2)


_in_python = dict(equal="__eq__", not_equal="__ne__", less="__lt__", less_equal="__le__", greater="__gt__", greater_equal="__ge__")
_divide, _pow = _pair("divide"), _pair("pow")


def _alone(name):
    def f(x, /):
        return _one(name, x)
    f.__name__ = name
    return f


for _n in """negative positive abs square reciprocal sign sqrt exp log sin cos expm1 log1p log2 log10 tan asin acos atan
sinh cosh tanh asinh acosh atanh floor ceil trunc round real imag conj logical_not isnan isfinite isinf signbit
bitwise_invert matrix_transpose unique_values""".split():
    globals()[_n] = _alone(_n)
for _n in """add subtract multiply floor_divide remainder logaddexp atan2 hypot copysign nextafter maximum
minimum logical_and logical_or logical_xor bitwise_and bitwise_or
bitwise_xor bitwise_left_shift bitwise_right_shift matmul""".split():
    globals()[_n] = _pair(_n)
for _n in _in_python:
    globals()[_n] = _comparison(_n)
_operators = dict(add="add", sub="subtract", mul="multiply", truediv="divide", floordiv="floor_divide", mod="remainder",
                  pow="pow", matmul="matmul", eq="equal", ne="not_equal", lt="less", le="less_equal", gt="greater",
                  ge="greater_equal", lshift="bitwise_left_shift", rshift="bitwise_right_shift")
_operators["and"], _operators["or"], _operators["xor"] = "bitwise_and", "bitwise_or", "bitwise_xor"


def _operator(f):
    def g(self, other):
        return f(self, other) if isinstance(other, (Array, int, float, complex)) else NotImplemented
    return g


def _in_place(f):
    def g(self, other):  # `a += b` writes into a, as NumPy's does: every view of it sees the change
        self[...] = f(self, other)
        return self
    return g


for _n, _f in _operators.items():
    _g = globals()[_f]
    setattr(Array, f"__{_n}__", _operator(_g))
    if _n not in ("eq", "ne", "lt", "le", "gt", "ge"):
        setattr(Array, f"__r{_n}__", _operator(lambda a, b, _g=_g: _g(b, a)))
        setattr(Array, f"__i{_n}__", _in_place(_g))
Array.__neg__, Array.__pos__, Array.__abs__ = (_alone(n) for n in ("negative", "positive", "abs"))
Array.__invert__ = _alone("bitwise_invert")
Array.__hash__ = None


def _axis(axis):
    return list(axis) if isinstance(axis, tuple) else axis


def _fold(name):
    def f(x, /, *, axis=None, keepdims=False):
        return _one(name, x, axis=_axis(axis), keepdims=keepdims)
    return f


for _n in "max min any all mean argmax argmin count_nonzero".split():
    globals()[_n] = _fold(_n)


def _name(dtype, device=None):
    return None if dtype is None else _there(dtype, _on(device)).name


def sum(x, /, *, axis=None, dtype=None, keepdims=False):
    return _one("sum", x, axis=_axis(axis), dtype=_name(dtype, x.device), keepdims=keepdims)
def prod(x, /, *, axis=None, dtype=None, keepdims=False):
    return _one("prod", x, axis=_axis(axis), dtype=_name(dtype, x.device), keepdims=keepdims)
def var(x, /, *, axis=None, correction=0.0, keepdims=False):
    return _one("var", x, axis=_axis(axis), correction=float(correction), keepdims=keepdims)
def std(x, /, *, axis=None, correction=0.0, keepdims=False):
    return _one("std", x, axis=_axis(axis), correction=float(correction), keepdims=keepdims)
def cumulative_sum(x, /, *, axis=None, dtype=None, include_initial=False):
    a = _one("cumulative_sum", x, axis=axis, dtype=_name(dtype, x.device), include_initial=include_initial)
    return a if _there(dtype, x.device) in (None, a.dtype) else astype(a, dtype)
def cumulative_prod(x, /, *, axis=None, dtype=None, include_initial=False):
    a = _one("cumulative_prod", x, axis=axis, dtype=_name(dtype, x.device), include_initial=include_initial)
    return a if _there(dtype, x.device) in (None, a.dtype) else astype(a, dtype)


# ---- making arrays
def asarray(obj, /, *, dtype=None, device=None, copy=None):
    if isinstance(obj, Array):
        moved = obj if device in (None, obj.device) else obj.to_device(device)
        if _there(dtype, moved.device) not in (None, moved.dtype):
            return astype(moved, dtype)
        return _one("copy", obj) if copy and moved is obj else moved
    if not hasattr(obj, "__array_interface__"):
        flat, shape = [], []

        def walk(o, depth):
            if isinstance(o, Array):
                o = o.tolist()
            if hasattr(o, "__array_interface__"):
                import numpy
                o = numpy.asarray(o).tolist()
            if isinstance(o, (list, tuple, range)):
                if len(shape) == depth:
                    shape.append(len(o))
                if shape[depth] != len(o):
                    raise ValueError("rows of different lengths")
                if set(map(type, o)) <= {builtins.bool, int, float, complex}:
                    flat.extend(o)
                    return
                for i in o:
                    walk(i, depth + 1)
            else:
                flat.append(o)
        walk(obj, 0)
        kinds = {type(o) for o in flat}
        if not kinds <= {builtins.bool, int, float, complex}:
            raise TypeError(f"no array of {kinds}")
        guess = _complex128 if complex in kinds else _float64 if float in kinds or not kinds else \
            _int64 if int in kinds else _bool
        if dtype is not None and dtype._letter in "iu" and guess is _int64 and flat:
            for v in (builtins.min(flat), builtins.max(flat)):
                if not _fits(v, dtype):
                    raise OverflowError(f"{v} does not fit in {dtype.name}")
        elif guess is _int64 and flat and not _fits(builtins.max(flat), _int64) and builtins.min(flat) >= 0:
            guess = _named["uint64"]
        c = {"b": ctypes.c_bool, "i": ctypes.c_int64, "u": ctypes.c_uint64, "f": ctypes.c_double, "c": ctypes.c_double}[guess._letter]
        if guess is _complex128:
            flat = [part for z in flat for part in (complex(z).real, complex(z).imag)]
        elif dtype is not None and dtype.name == "uint64" and guess is _int64:
            guess, c = dtype, ctypes.c_uint64
        row = (c * builtins.max(1, len(flat)))(*flat)
        a = Array(_door.from_address(guess.name, shape, _rows(shape), ctypes.addressof(row), "cpu"))
        device = _on(device)
        dtype = _there(dtype, device) or _fitted(guess, device)
        if guess is _int64 and dtype.name == "int32" and flat and not builtins.all(_fits(v, dtype) for v in (builtins.min(flat), builtins.max(flat))):
            raise OverflowError(f"a whole number that {device} cannot hold: its largest is {iinfo(dtype).max}")
        a = a if dtype is guess else astype(a, dtype)
        return a if device == "cpu" else a.to_device(device)
    if copy is False:
        a = from_dlpack(obj)
        if dtype not in (None, a.dtype) or device not in (None, a.device):
            raise ValueError("another dtype or device needs a copy")
        return a
    about = obj.__array_interface__
    letter = about["typestr"][1:]
    if letter not in _by_letter:
        raise TypeError(f"narry holds no {about['typestr']}")
    d = _by_letter[letter]
    width, address = d._bits // 8, about["data"][0] if about.get("data") else None
    steps = about.get("strides")
    if about["typestr"][0] == ">" or address is None or address % (width // (2 if d._letter == "c" else 1)) or \
            (steps is not None and builtins.any(n % width for n in steps)):
        import numpy  # turned around, or not where narry can read them
        obj = numpy.array(obj, dtype=_numpys(d), order="C")
        about = obj.__array_interface__
        address, steps = about["data"][0], None
    shape = list(about["shape"])
    a = Array(_door.from_address(d.name, shape, _rows(shape) if steps is None else [n // width for n in steps], address, "cpu"))
    a = a if dtype in (None, d) else astype(a, dtype)    # still on the processor, where every dtype is
    return a if _on(device) == "cpu" else a.to_device(_on(device))


def from_dlpack(x, /, *, device=None, copy=None):
    """An array on the numbers of another library, which are not copied unless `copy=True` asks for it."""
    if isinstance(x, Array) and x.device != "cpu":
        if copy is False and device not in (None, x.device):
            raise BufferError("another device needs a copy")
        return _one("copy", x) if device in (None, x.device) else x.to_device(device)
    if copy is False and device not in (None, "cpu"):
        raise BufferError("another device needs a copy")
    try:
        capsule = x.__dlpack__(max_version=(1, 0), copy=copy)
    except TypeError:                                    # a library from before version 1
        capsule = x.__dlpack__()
    a = Array(_door.borrow(capsule, copy is True))
    return a if device in (None, a.device) else a.to_device(device)


def _shape(shape):
    return [shape] if isinstance(shape, int) else [int(n) for n in shape]


def full(shape, fill_value, *, dtype=None, device=None):
    if isinstance(fill_value, Array):
        fill_value = fill_value._number()
    if dtype is None:
        dtype = {builtins.bool: _bool, int: _int64, complex: _complex128}.get(type(fill_value), _float64)
        dtype = _fitted(dtype, _on(device))
    dtype = _there(dtype, _on(device))
    if dtype._letter == "c":
        z = complex(fill_value)
        row = (ctypes.c_double * 2)(z.real, z.imag)
        one = Array(_door.from_address("complex128", [], [], ctypes.addressof(row), "cpu"))
        return _one("copy", broadcast_to(astype(one, dtype).to_device(_on(device)), tuple(_shape(shape))))
    if dtype._letter == "f":
        v = float(fill_value)
        if v != v or v in (inf, -inf):  # JSON has no word for these
            row = ctypes.c_double(v)
            one = Array(_door.from_address("float64", [], [], ctypes.addressof(row), "cpu"))
            return _one("copy", broadcast_to(astype(one, dtype).to_device(_on(device)), tuple(_shape(shape))))
        return _one("full", shape=_shape(shape), value=v, dtype=dtype.name, backend=_on(device))
    if not _fits(int(fill_value), dtype):
        raise OverflowError(f"{int(fill_value)} does not fit in {dtype.name}")
    if int(fill_value) > 2**63 - 1:
        row = ctypes.c_uint64(int(fill_value))
        one = Array(_door.from_address("uint64", [], [], ctypes.addressof(row), "cpu"))
        return _one("copy", broadcast_to(astype(one, dtype).to_device(_on(device)), tuple(_shape(shape))))
    return _one("full_int", shape=_shape(shape), value=int(fill_value), dtype=dtype.name, backend=_on(device))


def zeros(shape, *, dtype=None, device=None): return full(shape, 0.0 if dtype is None else 0, dtype=dtype, device=device)
def ones(shape, *, dtype=None, device=None): return full(shape, 1.0 if dtype is None else 1, dtype=dtype, device=device)
def empty(shape, *, dtype=None, device=None): return zeros(shape, dtype=dtype, device=device)
def zeros_like(x, /, *, dtype=None, device=None): return zeros(x.shape, dtype=dtype or x.dtype, device=device or x.device)
def ones_like(x, /, *, dtype=None, device=None): return ones(x.shape, dtype=dtype or x.dtype, device=device or x.device)
def empty_like(x, /, *, dtype=None, device=None): return zeros_like(x, dtype=dtype, device=device)
def full_like(x, /, fill_value, *, dtype=None, device=None):
    return full(x.shape, fill_value, dtype=dtype or x.dtype, device=device or x.device)


def arange(start, /, stop=None, step=1, *, dtype=None, device=None):
    if stop is None:
        start, stop = 0, start
    whole = builtins.all(isinstance(n, int) for n in (start, stop, step))
    return _one("arange_int" if whole else "arange", start=start, stop=stop, step=step, dtype=_name(dtype, device), backend=_on(device))


def linspace(start, stop, /, num, *, dtype=None, device=None, endpoint=True):
    return _one("linspace", start=float(start), stop=float(stop), num=num, endpoint=endpoint, dtype=_name(dtype, device),
                backend=_on(device))
def eye(n_rows, n_cols=None, /, *, k=0, dtype=None, device=None):
    return _one("eye", n_rows=n_rows, n_cols=n_rows if n_cols is None else n_cols, k=k, dtype=_name(dtype, device),
                backend=_on(device))
def tril(x, /, *, k=0): return _one("tril", x, k=k)
def triu(x, /, *, k=0): return _one("triu", x, k=k)
def meshgrid(*arrays, indexing="xy"): return tuple(_call("meshgrid", *arrays, indexing=indexing))


# ---- dtypes
def astype(x, dtype, /, *, copy=True, device=None):
    dtype = _fitted(_there(dtype, x.device), x.device)  # what is on a GPU already has 32 bits: more of them would add nothing
    if not copy and x.dtype is dtype:
        return x
    return _one("astype", x, dtype=dtype.name)


def result_type(*things):
    ds = [t.dtype if isinstance(t, Array) else t for t in things if isinstance(t, (Array, DType))]
    a = _one("full_int", shape=[], value=0, dtype=ds[0].name)
    if len(ds) > 1:
        a = _one("concat", *[_one("full_int", shape=[0], value=0, dtype=d.name) for d in ds], axis=0)
    d = a.dtype
    for n in things:
        if isinstance(n, (int, float, complex)):
            d = _with(d, n)
    return d


def can_cast(source, to, /):
    source = source.dtype if isinstance(source, Array) else source
    try:
        return result_type(source, to) is to
    except ValueError:
        return False


_families = {"bool": "b", "signed integer": "i", "unsigned integer": "u", "integral": "iu", "real floating": "f",
             "complex floating": "c", "numeric": "iufc"}


def isdtype(dtype, kind):
    if isinstance(kind, tuple):
        return builtins.any(isdtype(dtype, k) for k in kind)
    return dtype is kind if isinstance(kind, DType) else dtype._letter in _families[kind]


class _Info:
    def __init__(self, **facts):
        self.__dict__.update(facts)


def finfo(d, /):
    d = d.dtype if isinstance(d, Array) else d
    bits, real = (d._bits // 2, _named[f"float{d._bits // 2}"]) if d._letter == "c" else (d._bits, d)
    eps, top, low = (2.0**-52, sys.float_info.max, 2.0**-1022) if bits == 64 else (2.0**-23, (2 - 2.0**-23) * 2.0**127, 2.0**-126)
    return _Info(bits=bits, eps=eps, max=top, min=-top, smallest_normal=low, dtype=real)


def iinfo(d, /):
    d = d.dtype if isinstance(d, Array) else d
    signed = d._letter == "i"
    return _Info(bits=d._bits, max=2 ** (d._bits - signed) - 1, min=-(2 ** (d._bits - 1)) if signed else 0, dtype=d)


# ---- shapes
def reshape(x, /, shape, *, copy=None): return _one("reshape", x, shape=_shape(shape), copy=copy)
def permute_dims(x, /, axes): return _one("permute_dims", x, axes=list(axes))
def expand_dims(x, /, axis=0):
    axes = axis if isinstance(axis, tuple) else (axis,)
    ndim = x.ndim + len(axes)
    if builtins.any(not -ndim <= a < ndim for a in axes) or len({a % ndim for a in axes}) < len(axes):
        raise IndexError(f"axis {axis} of an answer with {ndim} axes")
    for a in sorted(a % ndim for a in axes):
        x = _one("expand_dims", x, axis=a)
    return x
def squeeze(x, /, axis):
    axes = axis if isinstance(axis, tuple) else (axis,)
    for a in sorted((a % x.ndim if x.ndim else a for a in axes), reverse=True):
        x = _one("squeeze", x, axis=a)
    return x
def broadcast_to(x, /, shape): return _one("broadcast_to", x, shape=list(shape))
def broadcast_shapes(*shapes):
    out = []
    for sizes in itertools.zip_longest(*(reversed(s) for s in shapes), fillvalue=1):
        wide = {n for n in sizes if n != 1}
        if len(wide) > 1: raise ValueError(f"shapes {shapes} do not broadcast")
        out.append(wide.pop() if wide else 1)
    return tuple(reversed(out))
def broadcast_arrays(*arrays): return tuple(_call("broadcast_arrays", *arrays))
def concat(arrays, /, *, axis=0):
    if axis is None:
        arrays, axis = [reshape(a, (-1,)) for a in arrays], 0
    return _one("concat", *arrays, axis=axis)
def stack(arrays, /, *, axis=0): return _one("stack", *arrays, axis=axis)
def unstack(x, /, *, axis=0):  # one by one: a call has room for 64 answers
    return tuple(_one("pick", x, axis=axis % x.ndim, at=i) for i in range(x.shape[axis]))
def flip(x, /, *, axis=None): return _one("flip", x, axis=_axis(axis))
def moveaxis(x, source, destination, /): return _one("moveaxis", x, source=_axis(source), destination=_axis(destination))
def roll(x, /, shift, *, axis=None): return _one("roll", x, shift=_axis(shift), axis=_axis(axis))
def tile(x, repetitions, /): return _one("tile", x, repetitions=list(repetitions))
def repeat(x, repeats, /, *, axis=None):
    return _one("repeat", x, repeats, axis=axis) if isinstance(repeats, Array) else _one("repeat", x, repeats=repeats, axis=axis)


# ---- choosing and searching
def where(condition, x1, x2, /):
    if not isinstance(x1, Array):
        x1 = _beside(x2, x1) if isinstance(x2, Array) else full((), x1, dtype=None if type(x1) is type(x2) else _float64)
    return _one("where", condition, x1, _beside(x1, x2))
def clip(x, /, min=None, max=None):
    if min is None and max is None:
        return _one("copy", x)
    bounds = [b.dtype for b in (min, max) if isinstance(b, Array)]
    if bounds:  # the arrays decide the dtype before a number does
        x = astype(x, result_type(x.dtype, *bounds), copy=False)
    if min is None:
        return _one("clip_above", x, _beside(x, max))
    if max is None:
        return _one("clip_below", x, _beside(x, min))
    return _one("clip", x, _beside(x, min), _beside(x, max))
def take(x, indices, /, *, axis=None):
    return _one("take", reshape(x, (-1,)) if axis is None else x, asarray(indices), axis=axis or 0)
def take_along_axis(x, indices, /, *, axis=-1): return _one("take_along_axis", x, indices, axis=axis)
def nonzero(x, /): return tuple(_call("nonzero", x))
def searchsorted(x1, x2, /, *, side="left", sorter=None):
    return _one("searchsorted", x1, _beside(x1, x2), *([] if sorter is None else [sorter]), side=side)
def sort(x, /, *, axis=-1, descending=False, stable=True): return _one("sort", x, axis=axis, descending=descending)
def argsort(x, /, *, axis=-1, descending=False, stable=True): return _one("argsort", x, axis=axis, descending=descending)
def diff(x, /, *, axis=-1, n=1, prepend=None, append=None):
    if n == 0:
        return x
    ends = [a if isinstance(a, Array) and a.ndim > 0 else broadcast_to(_beside(x, a), [1 if i == axis % x.ndim else m for i, m in enumerate(x.shape)])
            for a in (prepend, x, append) if a is not None]
    return _one("diff", concat(ends, axis=axis) if len(ends) > 1 else x, axis=axis, n=n)
def isin(x1, x2, /, *, invert=False):
    if _outside(x1, x2) or _outside(x2, x1):
        x = x1 if isinstance(x1, Array) else full((), 0)
        return full(x.shape, invert, device=x.device)
    x1 = x1 if isinstance(x1, Array) else _beside(x2, x1)
    return _one("isin", x1, _beside(x1, x2), invert=invert)


class _Answers(tuple):
    """Several arrays, by name or in order."""
    def __new__(cls, names, arrays):
        self = super().__new__(cls, arrays)
        self.__dict__.update(zip(names, arrays))
        return self


def unique_all(x, /): return _Answers(("values", "indices", "inverse_indices", "counts"), _call("unique_all", x))
def unique_counts(x, /): return _Answers(("values", "counts"), _call("unique_counts", x))
def unique_inverse(x, /): return _Answers(("values", "inverse_indices"), _call("unique_inverse", x))
def vecdot(x1, x2, /, *, axis=-1): return _one("vecdot", x1, x2, axis=axis)
def tensordot(x1, x2, /, *, axes=2):
    return _one("tensordot", x1, x2, axes=axes if isinstance(axes, int) else [list(a) for a in axes])


class __array_namespace_info__:
    def capabilities(self):
        return {"boolean indexing": True, "data-dependent shapes": True, "max dimensions": None}
    def default_device(self): return _default
    def devices(self):
        """`"gpu"` is among them when it can be used here."""
        def works(name):
            try:
                return _on(name) is not None
            except RuntimeError:
                return False
        return tuple(b for b in _backends if works(b))
    def default_dtypes(self, *, device=None):
        whole = _fitted(_int64, _on(device))
        return {"real floating": _fitted(_float64, _on(device)), "complex floating": _fitted(_complex128, _on(device)), "integral": whole, "indexing": whole}
    def dtypes(self, *, device=None, kind=None):
        held = _held(_on(device))["held"]
        return {d.name: d for d in _dtypes if d.name in held and (kind is None or isdtype(d, kind))}


# ---- beyond the standard
class Drawing(str):
    """The text of an SVG picture. A notebook shows the picture; `save("x.svg")` writes it to a file."""
    def _repr_svg_(self): return builtins.str(self)
    def save(self, path):
        with open(path, "w", encoding="utf-8") as f:
            f.write(self)


def _say(name, *xs, **params):
    return _door.say(name, [x._h for x in xs], json.dumps(params, default=int))


def draw(x, /, *, memory=False, header=True, notes=False, arrows=True, numbers=True, edge=0, mark=(), legend=""):
    """A picture of an array: a grid of tiles, shaded by their numbers. `memory` draws the memory over it, with an arc for each stride, `notes` says in words what is
    where, `edge` is how many steps of a long axis are drawn at each end, and `mark` marks some items: a view of the array, or places counted in reading order."""
    view = [mark] if isinstance(mark, Array) else []
    return Drawing(_say("draw", x, *view, memory=memory, header=header, notes=notes, arrows=arrows, numbers=numbers, edge=edge,
                        mark=[] if view else list(mark), legend=legend))


def draw_text(x, /, *, memory=False):
    """The same picture in letters, for a terminal."""
    return _say("draw_text", x, memory=memory)


def strides(x, /):
    """How far a step along each axis goes in memory, counted in items. (NumPy's `x.strides` counts bytes.)"""
    return tuple(json.loads(_say("strides", x)))


def shares_memory(x1, x2, /):
    """Whether two arrays read the same piece of memory, so that a write through one may be seen through the other."""
    return json.loads(_say("shares_memory", x1, x2))


def bincount(x, /, weights=None, minlength=0):
    """How many times each whole number comes in a row of them, from 0 on, or the sum of the weights beside it. NumPy's name; scikit-learn asks for it."""
    return _one("bincount", x, *([] if weights is None else [weights]), minlength=minlength)


def gpu_counts():
    """What the GPU was asked so far: how many `kernels` it ran, how many times a program `waits`, and how many requests were answered `by_processor`."""
    return json.loads(_say("gpu_counts"))


def gpu_strict(on=True):
    """Whether what the GPU has no kernel for is an error. Otherwise the processor answers it, and `gpu_counts` counts it."""
    _say("gpu_strict", on=on)


def ix_(*places):
    """The crossing of some rows and some columns, to go between brackets: `x[xp.ix_([0, 2], [1, 3])]` is a table of 2 by 2. NumPy's name."""
    rows = [nonzero(p)[0] if p.dtype is _bool else p for p in map(asarray, places)]
    if builtins.any(r.ndim != 1 for r in rows):
        raise ValueError("ix_ takes lists of places, with one axis each")
    return tuple(reshape(r, [r.size if i == k else 1 for i in range(len(rows))]) for k, r in enumerate(rows))


def _plain(x):
    """The numbers of an array in reading order, as Python's."""
    raw, letter = memoryview(x._bytes()), x.dtype._letter
    width = x.dtype._bits // (16 if letter == "c" else 8)
    form = "?" if letter == "b" else {4: "f", 8: "d"}[width] if letter in "fc" else {1: "b", 2: "h", 4: "i", 8: "q"}[width]
    row = raw.cast(form.upper() if letter == "u" else form).tolist() if x.size else []
    return [complex(*z) for z in zip(row[::2], row[1::2])] if letter == "c" else row


class vectorize:
    """A function of numbers, for whole arrays: `vectorize(f)(x, y)` calls `f` once for each pair of numbers, in reading order. NumPy's name, and as with
    NumPy it is Python's speed, not the library's. What `f` gives says the dtype, or `otypes` with one dtype in a list; floats are as precise as
    the arrays that went in. Also a decorator."""
    def __init__(self, f, otypes=None):
        self.f, self.dtype = f, None if otypes is None else otypes[0]
        self.__doc__, self.__name__ = getattr(f, "__doc__", None), getattr(f, "__name__", "vectorize")

    def __call__(self, *args):
        arrays = [a for a in args if isinstance(a, Array)]
        device = arrays[0].device if arrays else None
        if builtins.any(a.device != device for a in arrays):
            raise ValueError("vectorize: the arrays are on more than one device")
        shape = broadcast_shapes(*(a.shape for a in arrays))
        count = math.prod(shape)
        columns = [_plain(broadcast_to(a, shape)) if isinstance(a, Array) else itertools.repeat(a, count) for a in args]
        answers = [self.f(*numbers) for numbers in zip(*columns)] if columns else [self.f()]
        if self.dtype is None and not answers:
            raise ValueError("vectorize: no numbers went in, so say the dtype of the answer: otypes=[xp.float64]")
        y = asarray(answers, dtype=self.dtype)
        floats = {a.dtype for a in arrays if a.dtype._letter in "fc"}
        if self.dtype is None and floats and floats <= {_named["float32"], _named["complex64"]} and y.dtype._letter in "fc":
            y = astype(y, _named["float32" if y.dtype._letter == "f" else "complex64"])
        return reshape(y if device in (None, "cpu") else y.to_device(device), shape)


from . import fft, linalg, random  # noqa: E402  (they need the names above)
