"""The two small examples of the post and what they print, which the page shows from shown.txt: PYTHONPATH=<the package> python shown.py > shown.txt"""
import narry as ny
import numpy as np

for library in (np, ny):
    rng = library.random.RandomState(42)
    print(rng.randint(0, 10, size=3), rng.choice([10, 20, 30]))
print("----")
a = ny.asarray([[4.0, 2.0], [2.0, 5.0]])
b = ny.asarray([8.0, 12.0])
L = ny.linalg.cholesky(a)
print(ny.linalg.solve(a, b))
print(ny.linalg.cho_solve((L, True), b))
print(ny.linalg.solve_triangular(L, b, lower=True))
print(ny.linalg.solve_triangular(L, b))
