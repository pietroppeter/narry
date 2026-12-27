# The snow crystal of the playground, as it was on 27 December 2026: docs/playground/programs/snow.py has the one of today.
import narry as ny
from playground import picture

water = 0.50     # 0.30 to 0.90
added = 0.001    # 0.000 to 0.050
size = 60        # 30 to 90

def around(x):   # the sum of the six neighbours
    six = [(1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1)]
    return sum(ny.roll(x, move, axis=(0, 1)) for move in six)

def growing():
    place = ny.arange(-size, size + 1)
    row, col = place[:, None], place[None, :]
    far = ny.sqrt(ny.astype(row**2 + row * col + col**2, ny.float64))
    air = ny.where(far == 0, 1.0, water)
    for step in range(5000):
        ice = air >= 1
        if step % 5 == 0:
            yield picture(ny.where(ice, 1.0, air / 3), low=0, high=1, hexagons=True)
            if ny.any(ice & (far > size - 5)):
                break
        near = ice | (around(ny.astype(ice, ny.int64)) > 0)
        stays = ny.where(near, air + added, 0.0)
        moves = ny.where(near, 0.0, air)
        air = stays + (moves + around(moves) / 6) / 2
        air = ny.where(far >= size, water, air)

growing()
