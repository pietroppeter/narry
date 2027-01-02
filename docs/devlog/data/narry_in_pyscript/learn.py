"""scikit-learn, with its own code untouched, learns from narry's arrays; its answers beside the ones it gives from NumPy's. Run in Pyodide with run.mjs."""
import json
import os

os.environ["SCIPY_ARRAY_API"] = "1"
import numpy as np
import sklearn
from sklearn.datasets import load_wine
from sklearn.decomposition import PCA
from sklearn.linear_model import Ridge

import narry as ny

wine = load_wine()
X, y = (wine.data - wine.data.mean(0)) / wine.data.std(0), wine.target.astype(float)
answers = []
with sklearn.config_context(array_api_dispatch=True):
    for name, model, learned in [("PCA", lambda: PCA(n_components=2, svd_solver="full"), "components_"), ("Ridge", lambda: Ridge(solver="svd"), "coef_")]:
        theirs, ours = getattr(model().fit(X, y), learned), getattr(model().fit(ny.asarray(X), ny.asarray(y)), learned)
        assert isinstance(ours, ny.Array)
        answers.append({"model": name, "apart": float(np.abs(np.asarray(ours) - theirs).max())})
print(json.dumps({"scikit-learn": sklearn.__version__, "numpy": np.__version__, "answers": answers}))
