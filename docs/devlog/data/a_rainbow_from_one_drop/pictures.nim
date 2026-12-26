## Paints the still pictures of the post *A rainbow from one drop* and writes them as PPM files in the folder it is given.
## pictures.sh turns them into the JPEG files the page shows.
import std/os
import narry
import rainbow

let folder = paramStr(1)

proc save(name: string; picture: Array) =
  ## Rows, columns, 3 colours from 0 to 1.
  let s = shape(picture)
  var text = "P6\n" & $s[1] & " " & $s[0] & "\n255\n"
  for x in toFloats(picture): text.add char(int(x * 255.0 + 0.5))
  writeFile(folder / name & ".ppm", text)

let like = zeros([1])
let all = {offTheDrop, oneBounce, twoBounces}
save("sky", paint(view(480, 720, like), skyTable(all, like, rays = 20000), 15.0))

# the same field, with water that bends every colour as much as yellow
block:
  let v = view(427, 640, like)
  let white = paint(v, skyTable(all, like, rays = 20000, sameForAll = 1.333), 5.0)
  let real = paint(v, skyTable(all, like, rays = 20000), 5.0)
  save("white", concat([white, ones([427, 12, 3]), real], axis = 1))
