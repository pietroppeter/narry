## Two smooth pictures of 256 by 256, saved with narry, for compared.py to read: `nim r compared.nim FOLDER`.
import std/os
import narry, narry/picture
let x = linspace(-3.0, 3.0, 256)
let grid = meshgrid(x, x)
let waves = sin(grid[0] ^ 2 + grid[1] ^ 2)
savePicture(paramStr(1) / "table.png", waves)
savePicture(paramStr(1) / "red_green_blue.png", stack([(grid[0] + 3.0) / 6.0, (grid[1] + 3.0) / 6.0, (waves + 1.0) / 2.0], axis = 2))
