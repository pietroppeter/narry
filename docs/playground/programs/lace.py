import narry as ny
from playground import picture

# air freezes when this many of its six neighbours are ice
freezes = [1]        # try [1, 3] or [1, 4]
size = 64

def around(x):
    six = [(1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1)]
    return sum(ny.roll(x, move, axis=(0, 1)) for move in six)

def growing():
    rule = ny.asarray([n in freezes for n in range(7)])
    age = ny.zeros((2 * size + 1, 2 * size + 1), dtype=ny.int64)
    age[size, size] = size + 20
    for step in range(size - 1):
        yield picture(age, low=0, high=size + 20, hexagons=True)
        ice = age > 0
        new = rule[around(ny.astype(ice, ny.int64))] & ~ice
        age = ny.where(new, size + 20 - step, age)

growing()
