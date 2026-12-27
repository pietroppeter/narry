import narry as xp
from playground import picture

x, y = -0.7436, 0.1318 # where to look
closer = 8.0       # 0.0 to 9.0
turns = 300        # 20 to 400
size = 240

wide = 3 / 2**closer
across = xp.linspace(x - wide / 2, x + wide / 2, size)
up = xp.linspace(y + wide / 2, y - wide / 2, size)
c = across[None, :] + 1j * up[:, None]

z = xp.zeros_like(c)
stays = xp.zeros((size, size))
for turn in range(turns):
    z = xp.where(abs(z) < 2, z * z + c, z)
    stays += abs(z) < 2

picture(xp.where(stays == turns, 0.0, xp.log(1 + stays)), "fire")
