## The still pictures of the post, as SVG that holds the JPEG file, so that the page needs no other file.
import std/[base64, os]
import digits, deep, panel, ends

proc still*(file, label: string; wide, high: int): string =
  "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " & $wide & " " & $high & "\" width=\"" & $wide & "\" preserveAspectRatio=\"xMidYMid slice\" role=\"img\" aria-label=\"" & label &
    "\"><image width=\"" & $wide & "\" height=\"" & $high & "\" href=\"data:image/jpeg;base64," & encode(readFile(currentSourcePath().parentDir / file)) & "\"/></svg>"

proc stillAtlas*(): string =
  ## What the explorer shows before its script runs.
  let (x, y) = (parseLong(whole.x), parseLong(whole.y))
  atlasPanel(still("map.jpg", "The Mandelbrot set", 780, 780), still("set.jpg", "The Julia set of the point in its middle", 300, 300),
             facts(x, y, whole.width, whole.width / 780.0, follow(long(0.0), long(0.0), x, y, 600), 600))

proc stillEnds*(): string =
  endsPanel(13, [still("ends0.jpg", "In float32", side, side), still("ends1.jpg", "In float64", side, side), still("ends2.jpg", "Beside a path", side, side)])
