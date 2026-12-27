## Between the Nim and the Python of the post *The last names*, which run in one program: a parcel of DLPack's goes from one to the other as its address.
import narry
import narry/dlpack
import ../../../python

const capsules* = """
import ctypes
_api = ctypes.pythonapi
_api.PyCapsule_New.restype = ctypes.py_object
_api.PyCapsule_New.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_void_p]
_api.PyCapsule_GetPointer.restype = ctypes.c_void_p
_api.PyCapsule_GetPointer.argtypes = [ctypes.py_object, ctypes.c_char_p]
_api.PyCapsule_SetName.argtypes = [ctypes.py_object, ctypes.c_char_p]
_full, _taken = b"dltensor_versioned", b"used_dltensor_versioned"

class FromNim:                                    # what NumPy asks for a parcel
    def __init__(self, parcel):
        self.parcel = parcel
    def __dlpack__(self, **asked):
        return _api.PyCapsule_New(self.parcel, _full, None)
    def __dlpack_device__(self):
        return (1, 0)

def for_nim(x):                                   # the address of the parcel that x gives
    capsule = x.__dlpack__(max_version=(1, 0))
    parcel = _api.PyCapsule_GetPointer(capsule, _full)
    _api.PyCapsule_SetName(capsule, _taken)       # so that nobody takes it twice
    return parcel
"""

proc lend*(name: string; x: Array) =
  ## Python's variable `name` is now something that any library there can read with `from_dlpack`.
  discard runPython(name & " = FromNim(" & $cast[int](toDlpack(x)) & ")")

proc borrow*(name: string): Array =
  ## An array on the numbers of Python's variable `name`.
  fromDlpack(cast[ptr DLParcel](pythonValue("for_nim(" & name & ")")))
