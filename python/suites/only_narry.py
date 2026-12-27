"""A pytest plugin: scikit-learn's array API tests run once for each library that is installed; with this they run on narry alone."""
import sklearn.utils._array_api as array_api

import narry  # noqa: F401  fails here, and not in 770 tests, when the package cannot be loaded


def only_narry(include_numpy_namespaces=True):
    yield "narry"


array_api.yield_namespaces = only_narry
