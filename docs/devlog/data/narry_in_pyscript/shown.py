"""What the figure asks of Python: run a program, then say what it printed, what its last line gives, and the picture of that if it has one."""
import io
import sys
import traceback
from contextlib import redirect_stdout

from pyodide.code import eval_code

names = {}


def run(program):
    printed, picture, said = io.StringIO(), "", ""
    try:
        with redirect_stdout(printed):
            last = eval_code(program, names)
        if hasattr(last, "_repr_svg_"): picture = last._repr_svg_()
        elif last is not None: said = repr(last)
    except BaseException as problem:
        said = traceback.format_exception_only(problem)[-1].strip().removeprefix("narry._library.")
    return [printed.getvalue(), said, picture]
