"""Reads NumPy's values, as the referee keeps them in reference/values/ (tools/reference.py writes them, tools/referee.nim reads them in Nim)."""
import re
import struct
from pathlib import Path

import narry as xp

VALUES = Path(__file__).resolve().parents[2] / "reference/values"


class Case:
    def __init__(self, function, label):
        self.function, self.label, self.near, self.args, self.out = function, label, {"tol": 0, "whole": 0, "signal": 0}, {}, None

    def __repr__(self): return f"{self.function} {self.label}"


def _numbers(dtype, words):
    """The numbers of an array as Python's own, in reading order."""
    letter = getattr(xp, dtype)._letter
    if letter == "b":
        return [w == "1" for w in words]
    if letter in "iu":
        return [int(w) for w in words]
    single = dtype in ("float32", "complex64")
    parts = [struct.unpack(">f" if single else ">d", bytes.fromhex(w))[0] for w in words]
    return parts if letter == "f" else [complex(*parts[i:i + 2]) for i in range(0, len(parts), 2)]


def _array(line):
    head, words = line.split(":")
    dtype, shape = head.split()
    return dtype, () if shape == "-" else tuple(map(int, shape.split(","))), _numbers(dtype, words.split())


def made(a):
    dtype, shape, numbers = a
    return xp.reshape(xp.asarray(numbers, dtype=getattr(xp, dtype)), shape)


def _plain(kind, text):
    if kind == "none": return None
    if kind == "int": return int(text)
    if kind == "bool": return text in ("1", "true", "True")
    if kind == "ints": return () if text in ("", "-") else tuple(map(int, text.split(",")))
    if kind == "str": return text
    bits = [struct.unpack(">d", bytes.fromhex(w))[0] for w in text.split()]
    return bits[0] if kind == "float" else complex(*bits)


def cases(path):
    function = case = None
    for line in path.read_text().splitlines():
        word, _, rest = line.partition(" ")
        if word == "function": function = rest
        elif word == "case": case = Case(function, rest)
        elif word in ("tol", "whole", "signal") and case: case.near[word] = int(rest)
        elif word == "in":
            name, _, a = rest.partition(" ")
            case.args[name] = _array(a)
        elif word == "arg":
            name, kind, text = (re.split(" ", rest, maxsplit=2) + [""])[:3]
            case.args[name] = _plain(kind, text)
        elif word == "out":
            case.out = _array(rest)
            yield case
