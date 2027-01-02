## The colors of the town, from the look of the site, for the programs that run when the page is built. In the browser app.nim reads them from the page.
import narry
import ../../../theme
import view

proc palette*(): Palette {.raises: ArrayError.} =
  proc list(name: string): string =
    for (n, colors) in townColors:
      if n == name: return colors
    doAssert false, name
  paletteOf(list "paints", list "glow", list "mark", list "high", list "low", list "dim", list "bright")
