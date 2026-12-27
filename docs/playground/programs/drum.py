import math
import narry as ny
from playground import picture

tone = 7          # 0 to 40
size = 27         # 9 to 31

# a round skin, held still at its edge
place = ny.linspace(-1, 1, size)
skin = place[:, None]**2 + place[None, :]**2 < 1
row, col = ny.nonzero(skin)

# each point is pulled by the points beside it
apart = abs(row[:, None] - row[None, :]) + abs(col[:, None] - col[None, :])
pull = ny.where(apart == 0, 4.0, ny.where(apart == 1, -1.0, 0.0))
tones, shapes = ny.linalg.eigh(pull)
print("times the lowest tone:", round(math.sqrt(float(tones[tone] / tones[0])), 3))

def sounding():
    shape = shapes[:, tone] / ny.max(abs(shapes[:, tone]))
    table = ny.zeros((size, size))
    while True:
        for turn in range(24):
            table[skin] = shape * math.cos(2 * math.pi * turn / 24)
            yield picture(table, "sea", low=-1, high=1)

sounding()
