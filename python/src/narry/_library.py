"""The compiled library, called with ctypes. Each function here is one of `python/library/capi.nim`."""
import ctypes
import importlib.util
import os
import sys
from pathlib import Path

# CDLL lets go of Python's lock during a call, so other threads go on. The library lets one call in at a time by itself.
_lib = ctypes.CDLL(str(Path(__file__).parent / {"darwin": "libnarry.dylib", "win32": "narry.dll"}.get(sys.platform, "libnarry.so")))
_handle, _int, _address = ctypes.c_ssize_t, ctypes.c_int, ctypes.c_void_p
_room, _axes = 64, 32
for _name, _takes, _gives in [
        ("na_error", [], ctypes.c_char_p), ("na_version", [], ctypes.c_char_p), ("na_backends", [], ctypes.c_char_p),
        ("na_call", [ctypes.c_char_p, _address, _int, ctypes.c_char_p, _address, _int], _int),
        ("na_say", [ctypes.c_char_p, _address, _int, ctypes.c_char_p, _address, _int], _int),
        ("na_generator", [ctypes.c_char_p, _address], _int), ("na_free_generator", [_handle], None),
        ("na_random", [_handle, ctypes.c_char_p, _address, _int, ctypes.c_char_p, _address, _int], _int),
        ("na_from", [ctypes.c_char_p, _int, _address, _address, _handle, ctypes.c_char_p, _address], _int),
        ("na_read", [_handle, _address], _int), ("na_text", [_handle, _address, _int], _int),
        ("na_about", [_handle, _address, _address, _address, _address, _int], _int), ("na_free", [_handle], None),
        ("na_lend", [_handle, _int, _int, _address], _int), ("na_borrow", [_address, _int, _int, _address], _int),
        ("na_take_back", [_address, _int], None)]:
    getattr(_lib, _name).argtypes, getattr(_lib, _name).restype = _takes, _gives


class LinAlgError(ValueError):
    """The call was right, and these numbers have no answer: a table with no inverse, or one that is not positive."""


def _checked(code):
    if code < 0:
        raise (LinAlgError if code == -2 else ValueError)(_lib.na_error().decode(errors="replace"))
    return code


def version():
    return _lib.na_version().decode()


def backends():
    return _lib.na_backends().decode().split(",")


def call(name, handles, params):
    """A function by its name, some arrays, and the other arguments as JSON."""
    answers = (_handle * _room)()
    n = _checked(_lib.na_call(name.encode(), (_handle * len(handles))(*handles), len(handles), params.encode() or None, answers, _room))
    return answers[:n]


def generator(seed):
    """A generator of random numbers. The seed is a whole number or a list of them, as JSON."""
    answer = _handle()
    _checked(_lib.na_generator(seed.encode(), ctypes.byref(answer)))
    return answer.value


def random(rng, name, handles, params):
    """A draw from a generator, called as `call` is."""
    answers = (_handle * 1)()
    n = _checked(_lib.na_random(rng, name.encode(), (_handle * len(handles))(*handles), len(handles), params.encode(), answers, 1))
    return answers[0] if n else None


def from_address(dtype, shape, steps, address, backend):
    """An array with its own copy of the numbers at an address. The strides count items."""
    answer, sizes = _handle(), _handle * len(shape)
    _checked(_lib.na_from(dtype.encode(), len(shape), sizes(*shape), sizes(*steps), address, backend.encode(), ctypes.byref(answer)))
    return answer.value


def read(x, address):
    _checked(_lib.na_read(x, address))


def _words(ask, room=1024):
    """The words that a function writes. When there is no room for all of them, it is asked again with more."""
    while True:
        target = ctypes.create_string_buffer(room)
        n = _checked(ask(target, room))
        if n <= room:
            return target.raw[:n].decode()
        room = n


def text(x):
    return _words(lambda target, room: _lib.na_text(x, target, room))


def say(name, handles, params):
    """What a function answers with words, such as a drawing."""
    return _words(lambda target, room: _lib.na_say(name.encode(), (_handle * len(handles))(*handles), len(handles), params.encode(), target, room), 65536)


def describe(x):
    room, dtype, backend, ndim = _axes, _int(), _int(), _int()
    while True:
        shape = (_handle * room)()
        _checked(_lib.na_about(x, ctypes.byref(dtype), ctypes.byref(backend), ctypes.byref(ndim), shape, room))
        if ndim.value <= room:
            return dtype.value, tuple(shape[:ndim.value]), backend.value
        room = ndim.value


def webgpu():
    """Where the library of WebGPU is: the one that the package wgpu carries, or the file that NARRY_WGPU names."""
    if os.environ.get("NARRY_WGPU"):
        return os.environ["NARRY_WGPU"]
    package = importlib.util.find_spec("wgpu")
    files = [f for place in package.submodule_search_locations for f in Path(place, "resources").glob("*wgpu_native-release.*")] if package else []
    if not files:
        raise ValueError('it needs the library of WebGPU, which comes with `pip install "narry[gpu]"`')
    return str(files[0])


free = _lib.na_free
free_generator = _lib.na_free_generator


# ---- DLPack: a parcel travels in a capsule, Python's box for an address, whose name says what is in it: "used_" in front once
# somebody has taken it

_python = ctypes.pythonapi
_names = {False: (b"dltensor_versioned", b"used_dltensor_versioned"), True: (b"dltensor", b"used_dltensor")}
_valid = ctypes.PYFUNCTYPE(_int, _address, ctypes.c_char_p)(("PyCapsule_IsValid", _python))
_inside = ctypes.PYFUNCTYPE(_address, _address, ctypes.c_char_p)(("PyCapsule_GetPointer", _python))
_renamed = ctypes.PYFUNCTYPE(_int, _address, ctypes.c_char_p)(("PyCapsule_SetName", _python))
_thrown = ctypes.PYFUNCTYPE(None, _address)
_capsule = ctypes.PYFUNCTYPE(ctypes.py_object, _address, ctypes.c_char_p, _thrown)(("PyCapsule_New", _python))


@_thrown
def _nobody_took_it(capsule):
    for old, (name, _) in _names.items():
        if _valid(capsule, name):
            _lib.na_take_back(_inside(capsule, name), old)


def lend(x, copied, old):
    """The array as a capsule for another library. `old` is the parcel of before version 1 of DLPack."""
    parcel = _address()
    _checked(_lib.na_lend(x, copied, old, ctypes.byref(parcel)))
    return _capsule(parcel, _names[old][0], _nobody_took_it)


def borrow(capsule, copied):
    """An array on the numbers of another library's capsule."""
    place = id(capsule)
    for old, (name, taken) in _names.items():
        if _valid(place, name):
            answer = _handle()
            _checked(_lib.na_borrow(_inside(place, name), copied, old, ctypes.byref(answer)))
            _renamed(place, taken)
            return answer.value
    raise ValueError("this is no DLPack capsule, or somebody has taken it already")
