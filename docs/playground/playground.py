"""What the page Playground gives Python: `picture`, for the programs in it, and `start` and `more`, which the page itself calls."""
import inspect
import io
import sys
import traceback
import types
from contextlib import redirect_stderr, redirect_stdout

import narry as ny
from pyodide.code import eval_code

COLORS = {  # from the lowest number to the highest
    "ice": ["#0d1b2e", "#24507d", "#7fb2d6", "#e3f1fa", "#ffffff"],
    "fire": ["#120d1f", "#6b1f52", "#d2553a", "#f6b14a", "#fff6d8"],
    "sea": ["#0c4a6e", "#4fa3b8", "#f4f1e8", "#d88a5a", "#7c2d3a"],
    "gray": ["#111111", "#f5f5f5"],
}
COLORS_BEFORE = {"grey": "gray"}      # a program shared by its address may still say it


class Picture:
    def __init__(self, rgba, high, wide, hexagons):
        self.rgba, self.high, self.wide, self.hexagons = rgba, high, wide, hexagons


def picture(x, colors="ice", low=None, high=None, hexagons=False, **before):
    """A table of numbers as a picture, a tile for each. `colors` is a name (ice, fire, sea, gray) or a list such as ["#000000", "#ffffff"],
    from `low` to `high`, which are the smallest and the largest number unless you say. `hexagons=True` leans the rows, for a floor of six-sided tiles."""
    colors = before.pop("colours", colors)      # as it was written until 2 January 2027
    if before: raise TypeError(f"picture has no argument called {next(iter(before))}")
    x = ny.asarray(x)
    if x.ndim != 2: raise ValueError(f"a picture needs a table, with two axes: this array has {x.ndim}")
    if x.size == 0 or x.size > 1_000_000: raise ValueError(f"a picture has from 1 to 1,000,000 tiles: this one has {x.size}")
    x = ny.astype(x, ny.float64)
    fine = ny.isfinite(x)
    if low is None: low = float(ny.min(ny.where(fine, x, ny.inf)))
    if high is None: high = float(ny.max(ny.where(fine, x, -ny.inf)))
    stops = COLORS.get(COLORS_BEFORE.get(colors, colors)) if isinstance(colors, str) else colors
    if not stops: raise ValueError(f"the colors are {', '.join(COLORS)}, or a list of your own")
    if len(stops) == 1: stops = [stops[0], stops[0]]
    stops = ny.asarray([[int(c.lstrip("#")[k:k + 2], 16) for k in (0, 2, 4)] + [255] for c in stops], dtype=ny.float64)
    # 256 colors between the stops, then a color for each number
    at = ny.linspace(0, stops.shape[0] - 1, 256)
    left = ny.astype(ny.clip(ny.floor(at), 0, stops.shape[0] - 2), ny.int64)
    part = (at - ny.astype(left, ny.float64))[:, None]
    table = ny.take(stops, left, axis=0) * (1 - part) + ny.take(stops, left + 1, axis=0) * part
    level = ny.clip((x - low) / (high - low), 0, 1) if high > low else ny.zeros_like(x)
    level = ny.astype(ny.round(ny.where(fine, level, 0.0) * 255), ny.int64)
    rgba = ny.take(ny.astype(ny.round(table), ny.uint8), ny.reshape(level, (-1,)), axis=0)
    return Picture(bytes(rgba._bytes()), x.shape[0], x.shape[1], hexagons)


playing = None      # the program's pictures, when its last line gives more than one


def _shown(last):
    """The answer the page gets: text, drawing (SVG), then the picture's numbers, height, width and whether its tiles are hexagons."""
    if isinstance(last, Picture): return ["", "", last.rgba, last.high, last.wide, last.hexagons]
    if hasattr(last, "_repr_svg_"):
        if getattr(last, "size", 0) > 2000 and getattr(last, "ndim", 0) == 2 and last.dtype.name[:7] != "complex": return _shown(picture(last))
        return ["", last._repr_svg_(), None, 0, 0, False]
    return ["" if last is None else repr(last), "", None, 0, 0, False]


def _mistake(problem):
    """The mistake in a line, with the line of the program where it happened."""
    line = problem.lineno if isinstance(problem, SyntaxError) else None
    for frame in traceback.extract_tb(problem.__traceback__):
        if frame.filename == "<program>": line = frame.lineno
    said = "".join(traceback.format_exception_only(problem)).strip().splitlines()[-1].removeprefix("narry._library.")
    return f"Line {line}: {said}" if line else said


def _turn(work):
    printed, answer, wrong = io.StringIO(), ["", "", None, 0, 0, False], False
    try:
        with redirect_stdout(printed), redirect_stderr(printed): answer = _shown(work())
    except StopIteration: return [printed.getvalue(), "", "", None, 0, 0, False, False, False]
    except BaseException as problem:
        answer[0], wrong = _mistake(problem), True
        globals()["playing"] = None
    return [printed.getvalue(), *answer, playing is not None, wrong]


def start(program):
    """Runs a program from nothing. The answer: what it printed, what `_shown` says, whether there is `more`, whether it went wrong."""
    global playing
    playing = None

    def work():
        global playing
        last = eval_code(program, {"__name__": "__main__"}, filename="<program>")
        if not inspect.isgenerator(last): return last
        playing = last
        return next(playing)
    return _turn(work)


def more():
    """The next picture of a program whose last line gives many."""
    global playing
    answer = _turn(lambda: next(playing))
    if not answer[7]: playing = None
    return answer


module = types.ModuleType("playground", "Pictures for the programs of the page Playground.")
module.picture = picture
sys.modules["playground"] = module


def alive(): return True
