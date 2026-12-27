import narry as ny
from playground import picture

heat = 2.2        # 0.5 to 5.0
size = 100        # 20 to 200
seed = 1          # 0 to 99

def cooling():
    chance = ny.random.RandomState(seed)
    up = ny.where(chance.random_sample((size, size)) < 0.5, 1, -1)
    place = ny.arange(size)
    white = (place[:, None] + place[None, :]) % 2 == 0
    while True:
        yield picture(up, "sea", low=-1, high=1)
        for half in (white, ~white):       # neighbours never turn together
            near = sum(ny.roll(up, move, axis=(0, 1))
                       for move in [(1, 0), (-1, 0), (0, 1), (0, -1)])
            cost = ny.astype(2 * up * near, ny.float64)
            turns = chance.random_sample((size, size)) < ny.exp(-cost / heat)
            up = ny.where(half & turns, -up, up)

cooling()
