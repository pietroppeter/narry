"""Guesses a digit that somebody draws: scikit-learn learns from narry's arrays, and narry turns a drawing into the picture it is asked about."""
import json
import os

os.environ["SCIPY_ARRAY_API"] = "1"  # lets scikit-learn and SciPy work on arrays that are not NumPy's
import narry as ny
import sklearn
from sklearn.calibration import CalibratedClassifierCV
from sklearn.decomposition import PCA
from sklearn.discriminant_analysis import LinearDiscriminantAnalysis
from sklearn.frozen import FrozenEstimator
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import PolynomialFeatures

sklearn.set_config(array_api_dispatch=True)

PEN, HIGH, WIDE = 5.0, 32.0, 20.0  # in small squares: how thick the line is, and the box a digit is stretched to


def upright(lines):
    """The same lines, leaned so that the left end of the top is above the left end of the bottom. `lines` is (n, 2, 2): from and to, x and y."""
    x, y = lines[:, :, 0], lines[:, :, 1]
    top, tall = ny.min(y), ny.max(y) - ny.min(y)
    if float(tall) == 0:
        return lines
    far = float(ny.max(ny.abs(x))) + 1
    left = lambda near: float(ny.min(ny.where(near, x, 2 * far)))
    lean = (left(y >= top + 0.98 * tall) - left(y <= top + 0.02 * tall)) / float(tall)
    lean = min(0.8, max(-0.8, lean))
    return ny.stack([x - lean * y, y], axis=2)


def in_the_box(lines):
    """The lines, moved and stretched into the middle of a sheet of 32 by 32."""
    low, high = ny.min(lines, axis=(0, 1)), ny.max(lines, axis=(0, 1))
    wide, tall = (max(float(v), 1e-9) for v in (high - low))
    down = (HIGH - PEN) / tall
    across = min((WIDE - PEN) / wide, 1.5 * down)  # a 1 stays narrow
    down = min(down, 4 * across)
    return (lines - (low + high) / 2) * ny.asarray([across, down]) + 16


def near(lines):
    """Which of the 1024 small squares the pen touches, for each line: (n, 1024)."""
    at = ny.arange(32, dtype=ny.float64) + 0.5
    x, y = ny.meshgrid(at, at)
    squares = ny.reshape(ny.stack([x, y], axis=2), (1, 1024, 2))
    start, way = lines[:, None, 0, :], lines[:, None, 1, :] - lines[:, None, 0, :]
    length = ny.sum(way * way, axis=2)
    along = ny.clip(ny.sum((squares - start) * way, axis=2) / ny.where(length == 0, 1.0, length), 0, 1)
    apart = squares - start - along[:, :, None] * way
    return ny.sum(apart * apart, axis=2) <= PEN * PEN / 4


def pictures(touched):
    """Sheets of 32 by 32 squares, true where there is ink, as pictures of 8 by 8: how much of each block of 16 is covered."""
    blocks = ny.reshape(ny.astype(touched, ny.float64), (-1, 8, 4, 8, 4))
    return ny.reshape(ny.sum(blocks, axis=(2, 4)) / 16, (-1, 64))


def segments(strokes):
    """Every step of the pen, from one point to the next; a dot is a step to itself."""
    steps = []
    for s in strokes:
        steps += [[a, b] for a, b in zip(s, s[1:])] or [[s[0], s[0]]]
    return ny.asarray(steps, dtype=ny.float64)


def picture(strokes):
    return pictures(ny.any(near(in_the_box(upright(segments(strokes)))), axis=0)[None, :])


def read(text):
    """Pictures and their digits: a line is a digit, a space, and 64 letters for 0 to 16."""
    lines = [l for l in text.splitlines() if l and not l.startswith("#")]
    pixels = [["0123456789abcdefg".index(c) for c in l[2:]] for l in lines]
    return ny.asarray(pixels, dtype=ny.float64) / 16, ny.asarray([int(l[0]) for l in lines])


def learn(X, y, last=800):
    """Learns from all but the `last` pictures, and from those how sure it may be."""
    model = make_pipeline(PCA(30), PolynomialFeatures(2, include_bias=False), LinearDiscriminantAnalysis())
    model.fit(X[:-last, :], y[:-last])
    sure = CalibratedClassifierCV(FrozenEstimator(model), method="temperature")
    return sure.fit(X[-last:, :], y[-last:])


def pieces(strokes, about=9):
    """Cuts the drawing into some `about` pieces of the same length. Gives the strokes with a point at every cut, and the piece of each step."""
    long = lambda a, b: ((a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2) ** 0.5
    one = sum(long(a, b) for s in strokes for a, b in zip(s, s[1:])) / about
    walks, piece = [], []
    k = -1
    for s in strokes:
        whole = sum(long(a, b) for a, b in zip(s, s[1:]))
        n = max(1, round(whole / one)) if one > 0 else 1
        each, gone, walk = whole / n, 0.0, [s[0]]
        k += 1
        left = n - 1  # cuts still to make in this stroke
        for b in s[1:]:
            while left and gone + long(walk[-1], b) >= each:
                a, part = walk[-1], (each - gone) / long(walk[-1], b)
                walk.append([a[0] + part * (b[0] - a[0]), a[1] + part * (b[1] - a[1])])
                piece.append(k)
                k, left, gone = k + 1, left - 1, 0.0
            if b != walk[-1]:
                gone += long(walk[-1], b)
                walk.append(b)
                piece.append(k)
        if len(walk) == 1:
            piece.append(k)
        walks.append(walk)
    return walks, piece


def answer(text):
    """What the page asks. `text` is a drawing, a list of strokes; the answer has the chances of the ten digits, what the model saw, and for each
    piece of the drawing the chances without it."""
    strokes, piece = pieces(json.loads(text))
    lines = segments(strokes)
    touched = near(in_the_box(upright(lines)))
    n = piece[-1] + 1
    of = ny.asarray(piece)
    kept = ny.concat([ny.ones((1, len(piece)), dtype=ny.bool), ny.arange(n)[:, None] != of[None, :]])  # everything, then all but one piece
    sheets = ny.astype(kept, ny.float64) @ ny.astype(touched, ny.float64) > 0
    seen = pictures(sheets)
    chances = model.predict_proba(seen)
    cut = [[] for _ in range(n)]
    steps = [[a, b] for s in strokes for a, b in (zip(s, s[1:]) if len(s) > 1 else [(s[0], s[0])])]
    for k, (a, b) in zip(piece, steps):
        cut[k] += [a, b] if not cut[k] else [b]
    return json.dumps({"chances": chances[0, :].tolist(), "without": chances[1:, :].tolist(), "pieces": cut,
                       "seen": ny.draw(ny.reshape(seen[0, :], (8, 8)), header=False, numbers=False)})


def begin(text):
    """What the page calls first: learns from the drawings, and says how many there were."""
    global model
    X, y = read(text)
    model = learn(X, y)
    return X.shape[0]
