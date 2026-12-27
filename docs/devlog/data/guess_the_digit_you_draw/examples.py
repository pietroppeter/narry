"""Asks the model about a few drawings made by hand, letter by letter, for the figures that stand still: writes examples.json. Run beside guess.py,
    uv run --with narry==0.2.1 --with scikit-learn==1.8.0 docs/devlog/data/guess_the_digit_you_draw/examples.py
"""
import json
from math import cos, pi, sin
from pathlib import Path

import guess

here = Path(__file__).parent


def arc(x, y, wide, tall, start, end, n=24):
    """Part of an ellipse; angles in turns, 0 at the right, growing downward."""
    turns = [start + (end - start) * i / n for i in range(n + 1)]
    return [[x + wide * cos(2 * pi * t), y + tall * sin(2 * pi * t)] for t in turns]


def line(*points, n=8):
    return [[a[0] + (b[0] - a[0]) * i / n, a[1] + (b[1] - a[1]) * i / n] for a, b in zip(points, points[1:]) for i in range(n)] + [list(points[-1])]


drawings = {
    "seven": [line([95, 70], [225, 66], [140, 262])],
    "barred": [line([95, 70], [225, 66], [140, 262]), line([115, 165], [215, 160])],
    "three": [arc(150, 108, 58, 50, -0.42, 0.25) + arc(150, 212, 68, 54, -0.25, 0.42)],
    "eight": [arc(150, 108, 58, 50, -0.42, 0.25) + arc(150, 212, 68, 54, -0.25, 0.42), line([95, 88], [92, 150], [86, 235])],
    "four": [line([110, 60], [90, 170], [225, 170]), line([190, 70], [180, 265])],
    "closed": [line([190, 60], [110, 85], [100, 165], [225, 170]), line([190, 60], [180, 265])],
    "nine": [arc(158, 115, 52, 55, 0, 1.0) + line([210, 115], [195, 262])],
    "heart": [arc(118, 115, 42, 42, 0.42, 1.0, 12) + arc(202, 115, 42, 42, 0.5, 1.08, 12) + line([238, 135], [160, 250], [82, 135])],
}

if __name__ == "__main__":
    guess.model = guess.learn(*guess.read((here / "drawings.txt").read_text()))
    out = {}
    for name, strokes in drawings.items():
        out[name] = {"strokes": [[[round(v, 1) for v in p] for p in s] for s in strokes]}
        out[name] |= json.loads(guess.answer(json.dumps(out[name]["strokes"])))
        ranked = sorted(range(10), key=lambda d: -out[name]["chances"][d])[:3]
        print(name, [(d, round(out[name]["chances"][d], 3)) for d in ranked], [max(range(10), key=lambda d: w[d]) for w in out[name]["without"]])
    (here / "examples.json").write_text(json.dumps(out) + "\n")
