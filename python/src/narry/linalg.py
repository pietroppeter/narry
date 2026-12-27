"""The linalg extension of the standard. `LinAlgError` is raised when the call was right and the numbers have no answer, such as a table with no inverse."""
import math

from . import _Answers, _call, _one, Array, astype, matmul, matrix_transpose, tensordot, vecdot
from ._library import LinAlgError

__all__ = """cholesky cross det diagonal eig eigh eigvals eigvalsh inv matmul matrix_norm matrix_power matrix_rank matrix_transpose outer pinv qr
slogdet solve svd svdvals tensordot trace vecdot vector_norm LinAlgError
solve_triangular cho_solve""".split()


def _named(names, name, *xs, **p):
    return _Answers(names, _call(name, *xs, **p))


def _order(ord):  # JSON has no infinity: its name goes through the door
    return str(ord) if ord in (math.inf, -math.inf) else ord


def _with_tolerance(name, x, rtol):  # one for the whole stack, or an array with one for each table
    return _one(name, x, rtol) if isinstance(rtol, Array) else _one(name, x, rtol=rtol)


def cholesky(x, /, *, upper=False): return _one("cholesky", x, upper=upper)
def cross(x1, x2, /, *, axis=-1): return _one("cross", x1, x2, axis=axis)
def det(x, /): return _one("det", x)
def diagonal(x, /, *, offset=0): return _one("diagonal", x, offset=offset)
def eig(x, /): return _named(("eigenvalues", "eigenvectors"), "eig", x)
def eigh(x, /): return _named(("eigenvalues", "eigenvectors"), "eigh", x)
def eigvals(x, /): return _one("eigvals", x)
def eigvalsh(x, /): return _one("eigvalsh", x)
def inv(x, /): return _one("inv", x)
def matrix_norm(x, /, *, keepdims=False, ord="fro"): return _one("matrix_norm", x, keepdims=keepdims, ord=_order(ord))
def matrix_power(x, n, /): return _one("matrix_power", x, n=n)
def matrix_rank(x, /, *, rtol=None): return _with_tolerance("matrix_rank", x, rtol)
def outer(x1, x2, /): return _one("outer", x1, x2)
def pinv(x, /, *, rtol=None): return _with_tolerance("pinv", x, rtol)
def qr(x, /, *, mode="reduced"): return _named(("Q", "R"), "qr", x, mode=mode)
def slogdet(x, /): return _named(("sign", "logabsdet"), "slogdet", x)
def solve(x1, x2, /): return _one("solve", x1, x2)
def svd(x, /, *, full_matrices=True): return _named(("U", "S", "Vh"), "svd", x, full_matrices=full_matrices)
def svdvals(x, /): return _one("svdvals", x)
def vector_norm(x, /, *, axis=None, keepdims=False, ord=2): return _one("vector_norm", x, axis=axis, keepdims=keepdims, ord=_order(ord))


# ---- beyond the standard, with SciPy's names and arguments
def solve_triangular(a, b, /, trans=0, lower=False, unit_diagonal=False):
    """The `x` for which `a @ x` is `b`, for a triangle `a`. As SciPy's, it reads the upper half unless `lower=True`, and `cholesky` gives a lower one."""
    trans = {"N": 0, "T": 1, "C": 2}.get(trans, trans)
    return _one("solve_triangular", a, b, upper=not lower, trans=trans, unit_diagonal=unit_diagonal)


def cho_solve(c_and_lower, b, /):
    """The `x` for which `a @ x` is `b`, from the pair `(cholesky(a), True)`: the factor of `a`, and whether it is the lower one."""
    c, lower = c_and_lower
    return _one("cho_solve", c, b, upper=not lower)


def trace(x, /, *, offset=0, dtype=None):
    if dtype is None:
        return _one("trace", x, offset=offset)
    return astype(_one("trace", astype(x, dtype), offset=offset), dtype)
