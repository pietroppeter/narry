"""Turns digits that other people wrote into the pictures the page learns from, with the page's own code (guess.py).

    git clone --depth 1 https://github.com/edwin-de-jong/mnist-digits-stroke-sequence-data
    tar -xzf mnist-digits-stroke-sequence-data/sequences.tar.gz
    uv run --with narry==0.2.1 --with scikit-learn==1.8.0 docs/devlog/data/guess_the_digit_you_draw/draw_them.py sequences

Writes drawings.txt, 4800 pictures to learn from, a line each: the digit, a space, and 64 letters, 0 to 9 and a to g for 0 to 16.
Then learns from them, asks about 8000 others, by other hands, and writes checked.json.

The data is "MNIST digits stroke sequence data" by Edwin D. de Jong, made from the MNIST digits of Yann LeCun, Corinna Cortes and
Christopher J.C. Burges, under CC BY-SA 3.0 (https://creativecommons.org/licenses/by-sa/3.0/), and so is drawings.txt.
"""
import json
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from guess import *

here, there = Path(__file__).parent, Path(sys.argv[1])
LEARN, SKIP, ASK = 4800, 2000, 8000  # the first 2000 of the test digits were used to choose the recipe, so they are not asked


def strokes(name):
    """The strokes of a digit: a point on each line, -1,-1 where the pen is lifted, -2,-2 at the end."""
    out = [[]]
    for line in (there / f"{name}-points.txt").read_text().split()[1:]:
        x, y = map(int, line.split(","))
        if x == -1: out.append([])
        elif x >= 0: out[-1].append([x, y])
    return [s for s in out if s]


def seen(name):
    return [round(16 * float(v)) for v in np.asarray(picture(strokes(name)))[0]]


def as_drawn(name):
    """The same picture without setting the digit upright or stretching it: only moved to the middle and made as large as the sheet."""
    lines = segments(strokes(name))
    low, high = ny.min(lines, axis=(0, 1)), ny.max(lines, axis=(0, 1))
    size = (HIGH - PEN) / max(float(ny.max(high - low)), 1e-9)
    return [float(v) for v in np.asarray(pictures(ny.any(near((lines - (low + high) / 2) * size + 16), axis=0)[None, :]))[0]]


def digits(kind, first, n, seen=seen, whole=16):
    labels = [int(v) for v in (there / f"{kind}labels.txt").read_text().split()][first:first + n]
    with ProcessPoolExecutor() as many:
        pixels = list(many.map(seen, [f"{kind}img-{i}" for i in range(first, first + n)], chunksize=100))
    return np.array(pixels) / whole, np.array(labels)


def score(model, X, y):
    return float(np.mean(np.asarray(model.predict(ny.asarray(X))) == y))


if __name__ == "__main__":
    X, y = digits("train", 0, LEARN)
    head = "# 4800 digits, 8 by 8, by draw_them.py from the MNIST digits stroke sequence data of Edwin D. de Jong. CC BY-SA 3.0.\n"
    (here / "drawings.txt").write_text(head + "".join(
        f"{c} " + "".join("0123456789abcdefg"[round(16 * v)] for v in row) + "\n" for row, c in zip(X, y)))
    asked, right = digits("test", SKIP, ASK)
    model = learn(ny.asarray(X), ny.asarray(y))
    chances = np.asarray(model.predict_proba(ny.asarray(asked)))
    answers, sure = chances.argmax(1), chances.max(1)
    bands = []
    for low, high in [(0, 0.5), (0.5, 0.8), (0.8, 0.95), (0.95, 0.99), (0.99, 1.01)]:
        w = (sure >= low) & (sure < high)
        bands.append({"from": low, "to": min(high, 1), "digits": int(w.sum()), "said": float(sure[w].mean()), "right": float((answers == right)[w].mean())})
    # the same recipe, taught with the 1797 digits that come with scikit-learn
    from sklearn.datasets import load_digits
    old = load_digits()
    order = np.random.RandomState(0).permutation(len(old.target))
    theirs = learn(ny.asarray(old.data[order] / 16), ny.asarray(old.target[order]), last=300)
    home = learn(ny.asarray(old.data[:1200] / 16), ny.asarray(old.target[:1200]), last=200)
    plain, _ = digits("test", SKIP, ASK, as_drawn, 1)
    confused = np.zeros((10, 10), int)
    np.add.at(confused, (right, answers), 1)
    out = {"learned": LEARN, "asked": ASK, "right": float((answers == right).mean()), "bands": bands, "confused": confused.tolist(),
           "oldAtHome": score(home, old.data[1200:] / 16, old.target[1200:]), "oldAbroad": score(theirs, asked, right), "oldAsDrawn": score(theirs, plain, right)}
    (here / "checked.json").write_text(json.dumps(out) + "\n")
    print(json.dumps(out, indent=1))
