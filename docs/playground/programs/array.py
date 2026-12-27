import narry as xp

rows = 3        # 1 to 6
cols = 4        # 1 to 6

x = xp.reshape(xp.arange(rows * cols), (rows, cols))
print(xp.sum(x, axis=0))

# the last line is what you see: try x * x, or x.T
xp.draw(x, memory=True, mark=x[:, 0])
