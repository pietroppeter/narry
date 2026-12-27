import narry as xp
from playground import picture

heat = 2.2        # 0.5 to 5.0
size = 100        # 20 to 200
seed = 1          # 0 to 99

def cooling():
    chance = xp.random.RandomState(seed)
    up = xp.where(chance.random_sample((size, size)) < 0.5, 1, -1)
    place = xp.arange(size)
    white = (place[:, None] + place[None, :]) % 2 == 0
    while True:
        yield picture(up, "sea", low=-1, high=1)
        for half in (white, ~white):       # neighbours never turn together
            near = sum(xp.roll(up, move, axis=(0, 1))
                       for move in [(1, 0), (-1, 0), (0, 1), (0, -1)])
            cost = xp.astype(2 * up * near, xp.float64)
            turns = chance.random_sample((size, size)) < xp.exp(-cost / heat)
            up = xp.where(half & turns, -up, up)

cooling()
