"""Every call of the referee that Python can make: the same arguments, and NumPy's answer, to the bit or as near as the case allows. The arithmetic is proved in Nim
(tests/test_referee.nim); this proves that a call from Python arrives whole and that its answer comes back whole, on this system."""
import math
import struct

import pytest

import narry as xp
from reader import VALUES, cases, made

SKIP = {  # what the standard does not have, or says another way
    "index_array", "complex", "sum_tiled", "setitem_overlap"}
SPREAD = {"concat", "stack"}                        # their arrays come as one argument
SEVERAL = {"meshgrid", "broadcast_arrays", "result_type_many"}   # theirs one after the other
IN_PLACE = {"iadd": "__iadd__", "isub": "__isub__", "imul": "__imul__", "itruediv": "__itruediv__", "ifloordiv": "__ifloordiv__", "imod": "__imod__", "ipow": "__ipow__"}
OPERATOR = {"add": "+", "subtract": "-", "multiply": "*", "divide": "/", "floor_divide": "//", "remainder": "%", "pow": "**", "equal": "==", "not_equal": "!=", "less": "<",
            "less_equal": "<=", "greater": ">", "greater_equal": ">=", "matmul": "@"}


def viewed(x, view):
    if view == "reversed": return x[::-1, ...]
    if view == "every-second": return x[::2, ...]
    if view == "transposed": return xp.permute_dims(x, tuple(range(x.ndim))[::-1])
    assert view in (None, "whole"), view
    return x


def key(text, shape, arrays):
    """What narry's brackets in Nim say, as Python's: `^1` is the last, and a range holds its end."""
    parts, out, axis = text.split(","), [], 0
    covers = lambda k: arrays[k].ndim if arrays[k].dtype is xp.bool else 1
    for part in parts:
        if part == "new": out.append(None)
        elif part in ("a", "b", "c"):
            out.append(arrays[part])
            axis += covers(part)
        elif part == "rest":
            out.append(...)
            axis = len(shape) - sum(covers(k) if k in ("a", "b", "c") else k != "new" for k in parts[parts.index("rest") + 1:])
        else:
            n = shape[axis]
            axis += 1
            part, _, step = part.partition("|")
            step = int(step or 1)
            place = lambda t: n - int(t[1:]) if t[0] == "^" else int(t)
            if part == "_": out.append(slice(None, None, step))
            elif ".." in part:
                low, high = part.split("..")
                first, last = (0, n - 1) if step > 0 else (n - 1, 0)
                first, last = first if low == "_" else place(low), last if high == "_" else place(high)
                if (last - first) * step < 0: out.append(slice(0, 0))
                else: out.append(slice(first, last + 1 if step > 0 else last - 1 if last > 0 else None, step))
            else: out.append(place(part))
    return tuple(out)


def drawn(f, a):
    """A draw from a generator, after the ones that a case made before it."""
    seed = a.pop("seed")
    rng = xp.random.RandomState(int(seed) if seed.ndim == 0 else seed.tolist())
    for step in filter(None, a.pop("before", "").split(",")):
        name, n = step.split(":")
        if name == "one_normal":
            for _ in range(int(n)): rng.standard_normal()
        elif name == "randint": rng.randint(0, 100, int(n))
        elif name == "bytes8": rng.randint(0, 200, int(n), dtype=xp.uint8)
        elif name == "shuffle": rng.shuffle(xp.arange(int(n)))
        else: getattr(rng, name)(int(n))
    if f == "shuffle":
        rng.shuffle(a["x"])
        return a["x"]
    whole = [a.pop(n) for n in ("a", "x", "n", "low", "high") if n in a]
    got = getattr(rng, f)(*(map(int, whole) if f == "randint" else whole), **a)
    return got if isinstance(got, xp.Array) else xp.asarray(got, dtype=a.get("dtype"))


def answer(case):
    """The call in Python, and its answer."""
    f = case.function
    a = {n: made(v) if isinstance(v, tuple) and len(v) == 3 and isinstance(v[0], str) else v for n, v in case.args.items()}
    part, view = a.pop("part", None), a.pop("view", None)
    if "dtype" in a: a["dtype"] = getattr(xp, a["dtype"])
    if f.startswith("random_"): return drawn(f if f == "random_sample" else f[7:], a)
    first = next((n for n in ("x", "x1") if n in a), None)
    if view: a[first] = viewed(a[first], view)
    if f.endswith("block_at"):                         # NumPy's spelling of a block
        f = {"block_at": "getitem", "set_block_at": "setitem", "iadd_block_at": "iadd"}[f]
        if a["index"] == "a,_,b":                      # with an axis between, that one is named whole
            a["a"], a["_"], a["b"] = xp.ix_(a["a"], range(a["x"].shape[1]), a["b"])
            a["index"] = "a,c,b"
            a["c"] = a.pop("_")
        else: a["a"], a["b"] = xp.ix_(a["a"], a["b"])
    if f == "getitem": return a["x"][key(a["index"], a["x"].shape, a)]
    if f == "setitem":
        a["x"][key(a["index"], a["x"].shape, a)] = a["value"]
        return a["x"]
    if f in IN_PLACE:
        whole = a.get("x", a.get("x1"))
        at = key(a["index"], whole.shape, a) if "index" in a else ...
        got = getattr(whole[at], IN_PLACE[f])(a["x2"])
        whole[at] = got
        return whole
    if f == "slice": return a["x"][(slice(None),) * (a["axis"] % a["x"].ndim) + (slice(a["start"], a["stop"], a["step"]),)]
    if f in ("result_type", "result_type_many"): return xp.zeros((0,), dtype=xp.result_type(*a.values()))
    if f == "result_type_number": return xp.zeros((0,), dtype=xp.result_type(a["x"], a["number"]))
    if f == "matrix_transpose": return a["x"].mT
    if f == "tensordot" and "axes1" in a: a["axes"] = (a.pop("axes1"), a.pop("axes2"))
    if f == "tile" and isinstance(a["repetitions"], int): a["repetitions"] = (a["repetitions"],)
    function = getattr(xp, f, None) or getattr(xp.linalg, f, None)
    if f in ("fft", "ifft", "rfft", "irfft", "hfft", "ihfft", "fftn", "ifftn", "rfftn", "irfftn", "fftshift", "ifftshift", "fftfreq", "rfftfreq"):
        function = getattr(xp.fft, f)
    if f in OPERATOR and part is None:
        return eval(f"x1 {OPERATOR[f]} x2", {"x1": a["x1"], "x2": a["x2"]})
    if f in SPREAD: got = function([v for n, v in a.items() if n[0] == "x" and n[1:].isdigit()], **{n: v for n, v in a.items() if not n[1:].isdigit()})
    elif f in SEVERAL: got = function(*(v for n, v in a.items() if n[1:].isdigit()), **{n: v for n, v in a.items() if not n[1:].isdigit()})
    elif f == "clip": got = xp.clip(a["x"], a.get("min"), a.get("max"))
    else:
        named = {"axis", "keepdims", "dtype", "correction", "include_initial", "descending", "stable", "n", "norm", "s", "k", "offset", "ord", "indexing",
                 "endpoint", "side", "sorter", "prepend", "append", "invert", "shape", "axes", "d"}
        by_name = {n: v for n, v in a.items() if n in named}
        for n in {"astype": ["dtype"], "permute_dims": ["axes"], "eye": [], "matrix_power": ["n"], "fftfreq": ["n"], "rfftfreq": ["n"], "broadcast_to": ["shape"], "reshape": ["shape"], "full": ["shape"],
                  "zeros": ["shape"], "ones": ["shape"], "empty": ["shape"]}.get(f, []):
            a["last"] = by_name.pop(n)
        plain = [v for n, v in a.items() if n not in named]
        if f == "full": plain = plain[::-1]
        got = function(*plain, **by_name)
    if f in ("unique_all", "unique_counts", "unique_inverse"): return getattr(got, part)
    if f == "nonzero": return xp.stack(got, axis=1) if len(case.out[1]) == 2 and case.out[1][1] == len(got) else xp.stack(got)
    return got if part is None else got[part]


def ulps(a, b, single):
    if a == b or a != a and b != b: return 0 if a != a or math.copysign(1, a) == math.copysign(1, b) else 1
    if a != a or b != b or math.isinf(a) or math.isinf(b): return math.inf
    place = lambda v: (lambda n, top: n if n < top else top - n)(int.from_bytes(struct.pack(">f" if single else ">d", v), "big"), 1 << (31 if single else 63))
    return abs(place(a) - place(b))


def near_as_numbers(h, w, single, epsilons, eps):
    """Within some epsilons of the modulus of the one wanted; an infinity or a NaN in a part is wanted as it is (tools/referee.nim)."""
    if not (math.isfinite(w.real) and math.isfinite(w.imag)):
        return ulps(h.real, w.real, single) <= epsilons and ulps(h.imag, w.imag, single) <= epsilons
    size = max(abs(w.real), abs(w.imag))
    return size > 0 and abs(complex(h.real / size - w.real / size, h.imag / size - w.imag / size)) <= epsilons * eps * abs(complex(w.real / size, w.imag / size))


TOP = {True: 3.4028234663852886e38, False: 1.7976931348623157e308}


def _largest_beside(case):
    """The largest size of the two arguments, for each number of the answer."""
    x1, x2 = (xp.abs(made(v)) if isinstance(v, tuple) else abs(v) for v in case.args.values())
    return xp.reshape(xp.broadcast_to(xp.maximum(x1, x2), case.out[1]), (-1,)).tolist()


def same(case, got):
    dtype, shape, want = case.out
    if got.dtype.name != dtype or got.shape != shape: return f"{got.dtype.name} {got.shape}, NumPy's is {dtype} {shape}"
    have = xp.reshape(got, (-1,)).tolist() if got.size else []
    if isinstance(want[0] if want else 0, (bool, int)): return None if have == want else f"{have[:9]}, NumPy's is {want[:9]}"
    single, whole = dtype in ("float32", "complex64"), dtype.startswith("complex")
    eps = 2.0 ** (-23 if single else -52)
    parts = lambda row: [p for z in row for p in (z.real, z.imag)] if whole else row
    size = lambda v: abs(v) if math.isfinite(abs(v)) else 0.0
    most = max(map(size, parts(want)), default=0.0)
    beside = _largest_beside(case) if case.function == "logaddexp" else None
    for i, (h, w) in enumerate(zip(parts(have), parts(want))):
        if ulps(h, w, single) <= case.near["tol"]: continue
        if case.near["signal"] and abs(h - w) <= case.near["signal"] * eps * most: continue
        if whole and case.near["whole"] and near_as_numbers(have[i // 2], want[i // 2], single, case.near["whole"], eps): continue
        # the last digit of a function of the C library changes with the system, and two cases make it larger (`nearWithAnotherLibrary` in tools/conformance.nim):
        # `logaddexp`, where a logarithm and the largest argument nearly cancel, and a number so near the end of the range that the next one is infinity
        if beside and abs(h - w) <= case.near["tol"] * eps * beside[i]: continue
        if case.near["tol"] and math.isinf(h) and math.isfinite(w) and h * w > 0 and ulps(w, math.copysign(TOP[single], w), single) <= case.near["tol"]: continue
        return f"[{i}] {h!r}, NumPy's is {w!r}"


FILES = [p for p in sorted(VALUES.glob("*_values.nim")) if p.name[:-len("_values.nim")] not in SKIP | {
    "dtypes", "default_dtypes", "finfo", "iinfo", "isdtype", "can_cast", "broadcast_shapes"}]


@pytest.mark.parametrize("path", FILES, ids=lambda p: p.name[:-len("_values.nim")])
def test_values(path):
    wrong, count = [], 0
    for case in cases(path):
        count += 1
        try: says = same(case, answer(case))
        except Exception as e: says = f"{type(e).__name__}: {e}"
        if says: wrong.append(f"{case}: {says}")
    assert not wrong, f"{len(wrong)} of {count}:\n" + "\n".join(wrong[:12])
    assert count > 0


def test_there_are_files():
    assert len(FILES) > 130
