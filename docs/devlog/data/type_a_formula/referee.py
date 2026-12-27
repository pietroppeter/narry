"""Asks Python for the same heights as check.nim: `check | python3 referee.py`. The formula is what was understood, with ^ as **."""
import sys, math

names = {k: getattr(math, k) for k in "sin cos tan asin acos atan sinh cosh tanh exp log sqrt floor pi e".split()}
names |= {"abs": abs, "min": min, "max": max, "sign": lambda v: (v > 0) - (v < 0)}
right = worst = 0
for line in sys.stdin:
    p = [q.strip() for q in line.rstrip("\n").split(" | ")]
    if p[0] in ("mistake", "chance", "paint") or len(p) != 5:
        continue
    for (x, y), got in zip([(0.75, 1.5), (-1.25, 0.375), (2.0, -3.0)], p[2:]):
        try:
            want = eval(p[1].replace("^", "**"), names | dict(x=x, y=y, t=0.0, r=math.hypot(x, y), a=math.atan2(y, x)))
            if isinstance(want, complex): want = math.nan
        except (ValueError, ZeroDivisionError):
            want = math.nan
        got = float(got)
        far = 0.0 if want == got or (want != want and got != got) else abs(got - want) / max(abs(want), 1e-300)
        assert far < 1e-14, (line, want, got)
        worst = max(worst, far)
        right += 1
print(f"python | {right} heights, the farthest {worst:.1e} of itself away")
