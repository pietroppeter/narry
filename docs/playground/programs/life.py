import narry as ny
from playground import picture

size = 96         # 32 to 200
alive = 0.25      # 0.05 to 0.60
seed = 37         # 0 to 99

def playing():
    chance = ny.random.RandomState(seed).random_sample((size, size))
    board = ny.astype(chance < alive, ny.int64)
    glow = ny.astype(board, ny.float64)
    while True:
        yield picture(glow, "fire", low=0, high=1)
        near = sum(ny.roll(board, (i, j), axis=(0, 1))
                   for i in (-1, 0, 1) for j in (-1, 0, 1)) - board
        board = ny.astype((near == 3) | ((near == 2) & (board == 1)), ny.int64)
        glow = ny.maximum(ny.astype(board, ny.float64), glow * 0.8)

playing()
