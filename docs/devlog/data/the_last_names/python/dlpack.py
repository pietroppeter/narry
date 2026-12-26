# DLPack for the package of the post *narry for Python*, a tolerance for each table, and an error asked for its kind instead of its words:
# everywhere.sh adds these lines to its __init__.py, after fourier.py.
_lib, _python = _door._lib, ctypes.pythonapi
_lib.na_lend.argtypes = [ctypes.c_ssize_t, ctypes.c_int, ctypes.c_int, ctypes.c_void_p]
_lib.na_borrow.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_void_p]
_lib.na_take_back.argtypes = [ctypes.c_void_p, ctypes.c_int]
_lib.na_take_back.restype = None
# a parcel travels in a capsule, Python's box for an address, whose name says what is in it: "used_" in front once somebody has taken it
_names = {False: (b"dltensor_versioned", b"used_dltensor_versioned"), True: (b"dltensor", b"used_dltensor")}
_valid = ctypes.PYFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_char_p)(("PyCapsule_IsValid", _python))
_inside = ctypes.PYFUNCTYPE(ctypes.c_void_p, ctypes.c_void_p, ctypes.c_char_p)(("PyCapsule_GetPointer", _python))
_renamed = ctypes.PYFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_char_p)(("PyCapsule_SetName", _python))
_thrown = ctypes.PYFUNCTYPE(None, ctypes.c_void_p)
_capsule = ctypes.PYFUNCTYPE(ctypes.py_object, ctypes.c_void_p, ctypes.c_char_p, _thrown)(("PyCapsule_New", _python))


@_thrown
def _nobody_took_it(capsule):
    for old, (name, _) in _names.items():
        if _valid(capsule, name):
            _lib.na_take_back(_inside(capsule, name), old)


def _dlpack(self, *, stream=None, max_version=None, dl_device=None, copy=None):
    if dl_device is not None and tuple(int(n) for n in dl_device) != (1, 0):
        raise BufferError("narry's numbers are in the processor's memory, device (1, 0)")
    if self.device != "cpu":
        if copy is False:
            raise BufferError(f"the array is on {self.device}: without a copy its numbers have no address")
        self = self.to_device("cpu")
    old = max_version is None or max_version[0] < 1
    parcel = ctypes.c_void_p()
    _door._checked(_lib.na_lend(self._h, copy is True, old, ctypes.byref(parcel)))
    return _capsule(parcel, _names[old][0], _nobody_took_it)


Array.__dlpack__ = _dlpack
Array.__dlpack_device__ = lambda self, /: (1, 0)


def from_dlpack(x, /, *, device=None, copy=None):
    ours = isinstance(x, Array)
    if ours and copy is False and device not in (None, x.device):
        raise BufferError("another device needs a copy")
    if ours and x.device != "cpu":
        return _one("copy", x).to_device(device or x.device)
    try:
        capsule = x.__dlpack__(max_version=(1, 0), copy=copy)
    except TypeError:                                    # a library from before version 1
        capsule = x.__dlpack__()
    place = id(capsule)
    for old, (name, taken) in _names.items():
        if _valid(place, name):
            answer = ctypes.c_ssize_t()
            _door._checked(_lib.na_borrow(_inside(place, name), False, old, ctypes.byref(answer)))
            _renamed(place, taken)
            a = Array(answer.value)
            return a if device in (None, a.device) else a.to_device(device)
    raise ValueError("this is no DLPack capsule, or somebody has taken it already")


def _by_kind(f):
    def told(*xs, **p):
        try:
            return f(*xs, **p)
        except ValueError as error:
            if _lib.na_no_answer() and not isinstance(error, LinAlgError):
                raise LinAlgError(str(error)) from None
            raise
    return staticmethod(told)


def _tolerance(name):
    return lambda x, /, *, rtol=None: _one(name, x, rtol) if isinstance(rtol, Array) else _one(name, x, rtol=rtol)


# the names as they were before their errors were read for words, each asked now for its kind
linalg.cholesky = lambda x, /, *, upper=False: _one("cholesky", x, upper=upper)
linalg.inv = lambda x, /: _one("inv", x)
linalg.solve = lambda x1, x2, /: _one("solve", x1, x2)
linalg.pinv, linalg.matrix_rank = _tolerance("pinv"), _tolerance("matrix_rank")
for _asked in ("cholesky", "inv", "solve", "pinv", "matrix_rank"):
    setattr(linalg, _asked, _by_kind(getattr(linalg, _asked)))
