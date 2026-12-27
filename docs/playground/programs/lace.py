import narry as xp
from playground import picture

# air freezes when this many of its six neighbours are ice
freezes = [1]        # try [1, 3] or [1, 4]
size = 64

def around(x):
    six = [(1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1)]
    return sum(xp.roll(x, move, axis=(0, 1)) for move in six)

def growing():
    rule = xp.asarray([n in freezes for n in range(7)])
    age = xp.zeros((2 * size + 1, 2 * size + 1), dtype=xp.int64)
    age[size, size] = size + 20
    for step in range(size - 1):
        yield picture(age, low=0, high=size + 20, hexagons=True)
        ice = age > 0
        new = rule[around(xp.astype(ice, xp.int64))] & ~ice
        age = xp.where(new, size + 20 - step, age)

growing()
