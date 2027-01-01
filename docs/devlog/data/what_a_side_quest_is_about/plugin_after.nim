## As it is since 1 January 2027: the figure of the post *A Nimony plugin that knows arrays*: in which order the operations of `a + b * c` are
## done, with two loops and with one. Each square is one operation on one item, and the arrows go from
## each operation to the next. SVG text, with the classes of the drawings of an array.
import std/strformat

const
  items = 4
  side = 44
  gapAcross = 24
  gapDown = 34
  left = 50
  top = 24        # the squares start under a title

proc arrow(x1, y1, x2, y2: int): string =
  &"""<line class="way" x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" marker-end="url(#way-head)"/>"""

proc grid(y: int; title: string; oneLoop: bool): string =
  ## Two rows of squares, the products above the sums, and the way from the first operation to the last.
  proc x(item: int): int = left + item * (side + gapAcross)
  let rows = [y + top, y + top + side + gapDown]
  result = &"""<text class="loops" x="4" y="{y + 13}">{title}</text>"""
  for row, name in ["b * c", "a + …"]:
    result.add &"""<g class="ax{row} shape"><text class="axlab" x="4" y="{rows[row] + 26}">{name}</text>"""
    for item in 0 ..< items:
      result.add &"""<rect x="{x(item)}" y="{rows[row]}" width="{side}" height="{side}"/>""" &
        &"""<text class="count" x="{x(item) + side div 2}" y="{rows[row] + 28}" text-anchor="middle">{["×", "+"][row]}</text>"""
    result.add "</g>"
  let (under, over) = (rows[0] + side, rows[1])   # the space between the two rows
  if oneLoop:
    for item in 0 ..< items:
      let middle = x(item) + side div 2
      result.add arrow(middle, under + 3, middle, over - 4)
      if item < items - 1: result.add arrow(x(item) + side + 3, over - 3, x(item + 1) - 3, under + 4)
  else:
    for row in rows:
      for item in 0 ..< items - 1:
        result.add arrow(x(item) + side + 3, row + side div 2, x(item + 1) - 4, row + side div 2)
    result.add arrow(x(items - 1) + side div 2, under + 3, x(0) + side div 2 + 4, over - 4)

proc walks*(): string =
  const width = left + items * side + (items - 1) * gapAcross + 4
  const height = 2 * (top + 2 * side + gapDown) + 30
  &"""<svg class="arr" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width} {height}" width="{width}" height="{height}" role="img" aria-label="With two loops, the arrows go along the four products, back to the start, and along the four sums. With one loop, they go from each product down to its sum, then up to the next product.">""" &
    """<defs><marker id="way-head" viewBox="0 0 8 8" refX="6" refY="4" markerWidth="5" markerHeight="5" orient="auto"><path class="way-head" d="M0 0 L8 4 L0 8 z"/></marker></defs>""" &
    grid(0, "two loops", oneLoop = false) & grid(height div 2 + 8, "one loop", oneLoop = true) & "</svg>"
