"""tools/bench/programs.py on a NumPy of another year: gives an old NumPy the two names the programs use and it lacks, then runs them.
`python older.py NAME`."""
import collections
import pathlib
import runpy
import sys
import numpy as np

if not hasattr(np, "astype"):
    np.astype = lambda a, dtype: a.astype(dtype)
if not hasattr(np, "unique_counts"):
    counted = collections.namedtuple("counted", "values counts")
    np.unique_counts = lambda a: counted(*np.unique(a, return_counts=True))
programs = pathlib.Path(__file__).resolve().parents[4] / "tools" / "bench" / "programs.py"
sys.argv = [str(programs), sys.argv[1], "numpy"]
runpy.run_path(str(programs), run_name="__main__")
