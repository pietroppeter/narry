import narry as ny

rows = 3        # 1 to 6
cols = 4        # 1 to 6

x = ny.reshape(ny.arange(rows * cols), (rows, cols))
print(ny.sum(x, axis=0))

# the last line is what you see: try x * x, or x.T
ny.draw(x, memory=True, mark=x[:, 0])
