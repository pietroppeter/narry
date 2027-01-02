## An array saved as a picture, one pixel for each number: `savePicture("waves.png", a)`.
##
## A table of numbers is painted with a choice of colors, from the smallest number to the largest. An array with red, green and blue
## along its last axis is painted as it is. The first row is at the top. `picture` gives the same PNG as text, for a program that
## wants no file: one that puts it in a web page, for example.
##
## It is for looking at many numbers at once. To see how an array is made, number by number, there is `narry/draw`.
##
## The entry point does not import this module: `import narry/picture` beside `import narry`, so a program that saves no picture
## carries none of it. It needs no other package: the PNG, and the compression inside it, are written here.
import dtypes, values, shapes, backend
import compat/[failing, files]
include compat/canfail

# ---- Colors

const
  viridis* = ["#440154", "#481a6c", "#472f7d", "#414487", "#39568c", "#31688e", "#2a788e", "#23888e",
              "#1f988b", "#22a884", "#35b779", "#54c568", "#7ad151", "#a5db36", "#d2e21b", "#fde725"]
    ## From dark purple through green to yellow: the colors a picture has when none are named, as in matplotlib. They get lighter
    ## at an even pace, also for somebody who does not see red and green apart. These are 16 of matplotlib's 256
    ## (by Nathaniel Smith, Stéfan van der Walt and Eric Firing, in the public domain), and the ones between are mixed.
  magma* = ["#000004", "#0b0924", "#20114b", "#3b0f70", "#57157e", "#721f81", "#8c2981", "#a8327d",
            "#c43c75", "#de4968", "#f1605d", "#fa7f5e", "#fe9f6d", "#febf84", "#fddea0", "#fcfdbf"]
    ## From black through purple and orange to a pale yellow, by the same authors.
  grays* = ["#000000", "#ffffff"]
    ## From black to white.
  greys* {.deprecated: "it is called grays since 0.3.3".} = grays
    ## The name of `grays` in 0.3.2.

  unset = 0.0 / 0.0          # what `low` and `high` are when nobody gives them

type Shade = array[3, int]   # red, green and blue, 0 to 255

proc hexDigit(c: char): int =
  if c >= '0' and c <= '9': result = ord(c) - ord('0')
  elif c >= 'a' and c <= 'f': result = ord(c) - ord('a') + 10
  elif c >= 'A' and c <= 'F': result = ord(c) - ord('A') + 10
  else: result = -1

proc shadeOf(color: string): Shade {.canFail.} =
  result = [0, 0, 0]
  var right = color.len == 7 and color[0] == '#'
  if right:
    for k in 0 ..< 3:
      let high = hexDigit(color[1 + 2 * k])
      let low = hexDigit(color[2 + 2 * k])
      if high < 0 or low < 0: right = false
      result[k] = 16 * high + low
  if not right: fail("a color is written \"#rrggbb\", such as \"#ff8800\", not \"" & color & "\"")

proc ladder(colors: openArray[string]): seq[Shade] {.canFail.} =
  ## 256 colors, from the first of the list to the last, with the ones between mixed.
  if colors.len == 0: fail("a picture needs at least one color")
  var given: seq[Shade] = @[]
  for k in 0 ..< colors.len: given.add shadeOf(colors[k])
  result = @[]
  for k in 0 ..< 256:
    let steps = k * (given.len - 1)      # in parts of 255 between two colors
    let at = steps div 255
    let past = steps mod 255
    var mixed = given[at]
    if past > 0:
      for c in 0 ..< 3: mixed[c] = (given[at][c] * (255 - past) + given[at + 1][c] * past + 127) div 255
    result.add mixed

# ---- Inside a PNG

type
  Bytes = seq[uint8]
  Packed = object          # bits on their way to bytes, the lowest first
    bytes: Bytes
    waiting: uint32
    count: int

proc putBits(p: var Packed; bits: uint32; n: int) =
  p.waiting = p.waiting or (bits shl uint32(p.count))
  p.count = p.count + n
  while p.count >= 8:
    p.bytes.add uint8(p.waiting and 255'u32)
    p.waiting = p.waiting shr 8'u32
    p.count = p.count - 8

proc putCode(p: var Packed; code, n: int) =
  ## A code goes in from its highest bit.
  var turned = 0
  var rest = code
  for k in 0 ..< n:
    turned = turned * 2 + rest mod 2
    rest = rest div 2
  putBits(p, uint32(turned), n)

proc putSymbol(p: var Packed; s: int) =
  ## A byte, the end (256) or a length (257 and on), in the code that deflate fixes in advance.
  if s < 144: putCode(p, 48 + s, 8)
  elif s < 256: putCode(p, 400 + s - 144, 9)
  elif s < 280: putCode(p, s - 256, 7)
  else: putCode(p, 192 + s - 280, 8)

proc putLength(p: var Packed; length: int) =
  # lengths 3 to 258: the code doubles the lengths it stands for every four codes
  if length == 258: putSymbol(p, 285)
  elif length < 11: putSymbol(p, 254 + length)
  else:
    var extra = 1
    var first = 11
    while length >= first + (4 shl extra):
      first = first + (4 shl extra)
      extra = extra + 1
    let past = length - first
    putSymbol(p, 261 + 4 * extra + (past shr extra))
    putBits(p, uint32(past and ((1 shl extra) - 1)), extra)

proc putDistance(p: var Packed; distance: int) =
  # distances 1 to 32768: the same, every two codes
  if distance < 5: putCode(p, distance - 1, 5)
  else:
    var extra = 1
    var first = 5
    while distance >= first + (2 shl extra):
      first = first + (2 shl extra)
      extra = extra + 1
    let past = distance - first
    putCode(p, 2 + 2 * extra + (past shr extra), 5)
    putBits(p, uint32(past and ((1 shl extra) - 1)), extra)

proc deflated(data: Bytes): Bytes =
  ## The bytes made shorter, as zlib writes them (RFC 1950 and 1951): a stretch that was there before, up to 32768 bytes back, becomes its
  ## length and its distance. It looks at the last 16 places where the same three bytes started.
  const
    window = 32768
    tries = 16
  var p = Packed(bytes: @[0x78'u8, 0x01'u8], waiting: 0'u32, count: 0)
  putBits(p, 3'u32, 3)                     # the last block, in the fixed code
  var newest = newSeq[int](window)         # for three bytes, the last place they started, plus one
  var before = newSeq[int](window)         # for a place, the one before it, plus one
  let n = data.len
  var at = 0
  while at < n:
    var best = 0
    var back = 0
    if at + 2 < n:
      let key = ((int(data[at]) shl 10) xor (int(data[at + 1]) shl 5) xor int(data[at + 2])) and (window - 1)
      var there = newest[key] - 1
      let most = (if n - at < 258: n - at else: 258)
      var left = tries
      while there >= 0 and at - there <= window and left > 0 and best < most:
        var same = 0
        while same < most and data[there + same] == data[at + same]: same = same + 1
        if same > best:
          best = same
          back = at - there
        let earlier = before[there and (window - 1)] - 1
        if earlier >= there: break          # that place was written over since
        there = earlier
        left = left - 1
    var step = 1
    if best >= 3:
      putLength(p, best)
      putDistance(p, back)
      step = best
    else: putSymbol(p, int(data[at]))
    for k in 0 ..< step:
      if at + 2 < n:
        let key = ((int(data[at]) shl 10) xor (int(data[at + 1]) shl 5) xor int(data[at + 2])) and (window - 1)
        before[at and (window - 1)] = newest[key]
        newest[key] = at + 1
      at = at + 1
  putSymbol(p, 256)
  if p.count > 0: putBits(p, 0'u32, 8 - p.count)
  var a = 1                                # Adler-32, zlib's check
  var b = 0
  for k in 0 ..< n:
    a = (a + int(data[k])) mod 65521
    b = (b + a) mod 65521
  result = p.bytes
  result.add uint8(b shr 8)
  result.add uint8(b and 255)
  result.add uint8(a shr 8)
  result.add uint8(a and 255)

proc addFour(s: var Bytes; x: uint32) =
  s.add uint8(x shr 24'u32)
  s.add uint8((x shr 16'u32) and 255'u32)
  s.add uint8((x shr 8'u32) and 255'u32)
  s.add uint8(x and 255'u32)

proc crcTable(): seq[uint32] =
  result = @[]
  for n in 0 ..< 256:
    var c = uint32(n)
    for k in 0 ..< 8:
      if (c and 1'u32) == 1'u32: c = 0xEDB88320'u32 xor (c shr 1'u32)
      else: c = c shr 1'u32
    result.add c

proc addChunk(png: var Bytes; kind: string; data: Bytes; table: seq[uint32]) =
  ## A piece of a PNG: its length, its name, its bytes and their check.
  addFour(png, uint32(data.len))
  var c = 0xFFFFFFFF'u32
  for k in 0 ..< 4:
    let x = uint8(ord(kind[k]))
    png.add x
    c = table[int((c xor uint32(x)) and 255'u32)] xor (c shr 8'u32)
  for k in 0 ..< data.len:
    png.add data[k]
    c = table[int((c xor uint32(data[k])) and 255'u32)] xor (c shr 8'u32)
  addFour(png, c xor 0xFFFFFFFF'u32)

proc paeth(a, b, c: int): int =
  ## Of left, above and above left, the one nearest to left + above - above left.
  let p = a + b - c
  let pa = abs(p - a)
  let pb = abs(p - b)
  let pc = abs(p - c)
  if pa <= pb and pa <= pc: result = a
  elif pb <= pc: result = b
  else: result = c

proc filtered(pixels: Bytes; row, wide, channels, way: int; line: var Bytes): int =
  ## A line of a picture with every byte as its difference from its neighbors (`way` is PNG's filter: 0 none, 1 left, 2 above, 4 Paeth),
  ## and the sum of the differences: the smaller, the better it usually compresses.
  result = 0
  let start = row * wide
  for k in 0 ..< wide:
    let left = (if k >= channels: int(pixels[start + k - channels]) else: 0)
    let above = (if row > 0: int(pixels[start + k - wide]) else: 0)
    let corner = (if row > 0 and k >= channels: int(pixels[start + k - wide - channels]) else: 0)
    var guess = 0
    if way == 1: guess = left
    elif way == 2: guess = above
    elif way == 4: guess = paeth(left, above, corner)
    let x = (int(pixels[start + k]) - guess) and 255
    line[k] = uint8(x)
    result = result + (if x < 128: x else: 256 - x)

proc pngOf(pixels: Bytes; rows, columns, channels: int; palette: seq[Shade]): string =
  ## A PNG of pixels of `channels` bytes each. With a palette, a pixel is a place in it.
  const ways = [0, 1, 2, 4]
  let wide = columns * channels
  var lines: Bytes = @[]
  var line = newSeq[uint8](wide)
  for r in 0 ..< rows:
    var way = 0
    if channels > 1:
      var least = -1
      for k in 0 ..< ways.len:
        let sum = filtered(pixels, r, wide, channels, ways[k], line)
        if least < 0 or sum < least:
          least = sum
          way = ways[k]
    discard filtered(pixels, r, wide, channels, way, line)
    lines.add uint8(way)
    for k in 0 ..< wide: lines.add line[k]
  let table = crcTable()
  var png: Bytes = @[0x89'u8, 0x50'u8, 0x4E'u8, 0x47'u8, 0x0D'u8, 0x0A'u8, 0x1A'u8, 0x0A'u8]
  var head: Bytes = @[]
  addFour(head, uint32(columns))
  addFour(head, uint32(rows))
  head.add 8'u8                                                                    # bits for a number
  head.add (if palette.len > 0: 3'u8 elif channels == 3: 2'u8 else: 6'u8)          # palette, RGB, RGB and how solid
  for k in 0 ..< 3: head.add 0'u8
  addChunk(png, "IHDR", head, table)
  if palette.len > 0:
    var shades: Bytes = @[]
    for k in 0 ..< palette.len:
      for c in 0 ..< 3: shades.add uint8(palette[k][c])
    addChunk(png, "PLTE", shades, table)
  addChunk(png, "IDAT", deflated(lines), table)
  addChunk(png, "IEND", @[], table)
  result = newString(png.len)
  for k in 0 ..< png.len: result[k] = char(png[k])

# ---- Pictures

proc numbersOf(a: Array): seq[float] {.canFail.} =
  ## The numbers in reading order, as floats.
  let v = values(a)
  result = @[]
  if v.f.len > 0: result = v.f
  for k in 0 ..< v.i.len: result.add float(v.i[k])
  for k in 0 ..< v.u.len: result.add float(v.u[k])

proc isNumber(x: float): bool = x == x
proc isFinite(x: float): bool = x - x == 0.0

proc level(x, low, high: float): int =
  ## Which of 256 colors, from `low` to `high`.
  if not isNumber(x): result = 0
  elif x >= high and high > low: result = 255
  elif x <= low or not (high > low): result = 0
  else:
    result = int((x / 2.0 - low / 2.0) / (high / 2.0 - low / 2.0) * 256.0)     # halves: the difference of two large numbers may not fit
    if result > 255: result = 255

proc enlarged(pixels: Bytes; rows, columns, channels, zoom: int): Bytes =
  result = @[]
  for r in 0 ..< rows:
    for again in 0 ..< zoom:
      for c in 0 ..< columns:
        let at = (r * columns + c) * channels
        for wider in 0 ..< zoom:
          for k in 0 ..< channels: result.add pixels[at + k]

proc picture*(a: Array; colors: openArray[string] = viridis; low: float = unset; high: float = unset; zoom: int = 1): string {.canFail.} =
  ## The array as a picture, one pixel for each number: the bytes of a PNG, in a string. `savePicture` writes them in a file, and
  ## takes the same arguments.
  ##
  ## - **A table** (two axes) is painted with `colors`, a list from the color of the smallest number to the color of the largest. Those
  ##   between are mixed. `viridis`, `magma` and `grays` are lists that are ready. An array with one axis is a picture of one row.
  ## - `low` and `high` are the numbers that take the first and the last color. Without them they are the smallest and the largest of
  ##   the array, so give them when several pictures are to be compared. What is beyond them takes the color of the end it is past.
  ##   Bools go from false to true. A NaN is transparent.
  ## - **Red, green and blue** along a third axis of 3 are painted as they are, and a fourth number says how solid the pixel is: floats
  ##   from 0 to 1, or integers from 0 to 255. What is beyond is cut. `colors`, `low` and `high` say nothing here.
  ## - With `zoom = 4` each number is a square of 4 by 4 pixels.
  ##
  ## matplotlib's `imsave(path, a, cmap, vmin, vmax)` is the closest thing in Python.
  ##
  ## ```nim
  ## import narry/picture
  ## let ramp = reshape(arange(256), [16, 16])
  ## let png = picture(ramp, ["#101030", "#ff8800"], zoom = 2)
  ## echo png[1 .. 3]
  ## ```
  ## ```text
  ## PNG
  ## ```
  let axes = shape(a)
  let kind = dtype(a)
  let whole = isInteger(kind)
  if zoom < 1: fail("zoom is 1 or more, not " & $zoom)
  if isComplex(kind): fail("a picture of complex numbers has no order to paint: take real, imag or abs first")
  let painted = axes.len == 3 and (axes[2] == 3 or axes[2] == 4)
  if not painted and axes.len != 1 and axes.len != 2:
    fail("a picture is a table, or an array with red, green and blue along a third axis, not an array of shape " & shapeText(axes))
  let rows = (if axes.len == 1: 1 else: axes[0])
  let columns = (if axes.len == 1: axes[0] else: axes[1])
  if rows == 0 or columns == 0: fail("an array of shape " & shapeText(axes) & " has nothing to paint")
  let numbers = numbersOf(a)
  var pixels: Bytes = @[]
  if painted:
    let most = (if whole: 255.0 else: 1.0)
    for k in 0 ..< numbers.len:
      let x = numbers[k] / most
      pixels.add (if not (x > 0.0): 0'u8 elif x >= 1.0: 255'u8 else: uint8(int(x * 255.0 + 0.5)))
    return pngOf(enlarged(pixels, rows, columns, axes[2], zoom), rows * zoom, columns * zoom, axes[2], @[])

  let shades = ladder(colors)
  var first = low
  var last = high
  var holes = false
  if kind == dtBool:
    if not isNumber(first): first = 0.0
    if not isNumber(last): last = 1.0
  var least = 0.0
  var largest = 0.0
  var any = false
  for k in 0 ..< numbers.len:
    let x = numbers[k]
    if not isNumber(x): holes = true
    elif isFinite(x):
      if not any or x < least: least = x
      if not any or x > largest: largest = x
      any = true
  if not isNumber(first): first = least
  if not isNumber(last): last = largest
  if isNumber(low) and isNumber(high) and not (low < high): fail("low is " & $low & " and high is " & $high & ": low has to be the smaller")
  for k in 0 ..< numbers.len:
    let x = numbers[k]
    if holes:
      let shade = shades[level(x, first, last)]
      for c in 0 ..< 3: pixels.add (if isNumber(x): uint8(shade[c]) else: 0'u8)
      pixels.add (if isNumber(x): 255'u8 else: 0'u8)
    else: pixels.add uint8(level(x, first, last))
  if holes: result = pngOf(enlarged(pixels, rows, columns, 4, zoom), rows * zoom, columns * zoom, 4, @[])
  else: result = pngOf(enlarged(pixels, rows, columns, 1, zoom), rows * zoom, columns * zoom, 1, shades)

when canWriteFiles:
  proc savePicture*(path: string; a: Array; colors: openArray[string] = viridis; low: float = unset; high: float = unset; zoom: int = 1) {.canFail.} =
    ## Saves the array as a PNG, one pixel for each number. The arguments after the path are those of `picture`, which says what each
    ## does. A web page has no files: there, use `picture`.
    ##
    ## ```nim
    ## import narry/picture
    ## let x = linspace(-3.0, 3.0, 256)
    ## let grid = meshgrid(x, x)
    ## savePicture("waves.png", sin(grid[0] ^ 2 + grid[1] ^ 2))
    ## savePicture("waves-gray.png", sin(grid[0] * 3), grays, low = -1, high = 1)
    ## echo "saved"
    ## ```
    ## ```text
    ## saved
    ## ```
    writeWhole(path, picture(a, colors, low, high, zoom))
