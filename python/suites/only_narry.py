"""A pytest plugin: scikit-learn's array API tests run once for each library that is installed; with this they run on narry alone. With NARRY_DEVICE=gpu
in the environment they run on arrays of 32 bits that are on the GPU, as scikit-learn itself tests PyTorch on a Mac's."""
import os

import sklearn.utils._array_api as array_api
import sklearn.utils._testing as testing

import narry  # noqa: F401  fails here, and not in 770 tests, when the package cannot be loaded

device = os.environ.get("NARRY_DEVICE")
for_tests = testing._array_api_for_tests


def only_narry(include_numpy_namespaces=True):
    yield "narry"


array_api.yield_namespaces = only_narry
if device:
    narry.zeros(1, device=device)  # fails here when there is no GPU

    def only_that_device(include_numpy_namespaces=True):
        yield "narry", device, "float32"

    def on_that_device(array_namespace, device_name=None, dtype_name=None):
        return for_tests(array_namespace)[0], device_name

    array_api.yield_namespace_device_dtype_combinations = only_that_device
    testing._array_api_for_tests = on_that_device
