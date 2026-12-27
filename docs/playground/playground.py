"""What the page Playground gives Python: `picture`, for the programs in it, and `start` and `more`, which the page itself calls."""
import inspect
import io
import sys
import traceback
import types
from contextlib import redirect_stderr, redirect_stdout

import narry as xp
from pyodide.code import eval_code

COLOURS = {  # from the lowest number to the highest
    "ice": ["#0d1b2e", "#24507d", "#7fb2d6", "#e3f1fa", "#ffffff"],
    "fire": ["#120d1f", "#6b1f52", "#d2553a", "#f6b14a", "#fff6d8"],
    "sea": ["#0c4a6e", "#4fa3b8", "#f4f1e8", "#d88a5a", "#7c2d3a"],
    "grey": ["#111111", "#f5f5f5"],
}


class Picture:
    def __init__(self, rgba, high, wide, hexagons):
        self.rgba, self.high, self.wide, self.hexagons = rgba, high, wide, hexagons


def picture(x, colours="ice", low=None, high=None, hexagons=False):
    """A table of numbers as a picture, a tile for each. `colours` is a name (ice, fire, sea, grey) or a list such as ["#000000", "#ffffff"],
    from `low` to `high`, which are the smallest and the largest number unless you say. `hexagons=True` leans the rows, for a floor of six-sided tiles."""
    x = xp.asarray(x)
    if x.ndim != 2: raise ValueError(f"a picture needs a table, with two axes: this array has {x.ndim}")
    if x.size == 0 or x.size > 1_000_000: raise ValueError(f"a picture has from 1 to 1,000,000 tiles: this one has {x.size}")
    x = xp.astype(x, xp.float64)
    fine = xp.isfinite(x)
    if low is None: low = float(xp.min(xp.where(fine, x, xp.inf)))
    if high is None: high = float(xp.max(xp.where(fine, x, -xp.inf)))
    stops = COLOURS.get(colours) if isinstance(colours, str) else colours
    if not stops: raise ValueError(f"the colours are {', '.join(COLOURS)}, or a list of your own")
    if len(stops) == 1: stops = [stops[0], stops[0]]
    stops = xp.asarray([[int(c.lstrip("#")[k:k + 2], 16) for k in (0, 2, 4)] + [255] for c in stops], dtype=xp.float64)
    # 256 colours between the stops, then a colour for each number
    at = xp.linspace(0, stops.shape[0] - 1, 256)
    left = xp.astype(xp.clip(xp.floor(at), 0, stops.shape[0] - 2), xp.int64)
    part = (at - xp.astype(left, xp.float64))[:, None]
    table = xp.take(stops, left, axis=0) * (1 - part) + xp.take(stops, left + 1, axis=0) * part
    level = xp.clip((x - low) / (high - low), 0, 1) if high > low else xp.zeros_like(x)
    level = xp.astype(xp.round(xp.where(fine, level, 0.0) * 255), xp.int64)
    rgba = xp.take(xp.astype(xp.round(table), xp.uint8), xp.reshape(level, (-1,)), axis=0)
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
