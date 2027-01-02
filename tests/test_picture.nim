## Arrays as pictures (`narry/picture`): what `picture` writes is read back here, pixel by pixel, by a small reader of our own PNGs
## that checks every sum in them. matplotlib and Pillow read the same files when this was written; here nothing but Nim is needed.
import std/assertions
import narry
import narry/picture

include narry/compat/canfail

type Picture = object
  columns, rows, channels: int
  palette, pixels: seq[int]

proc byteAt(s: string; k: int): int = ord(s[k])
proc four(s: string; k: int): int64 =
  result = ((int64(byteAt(s, k)) * 256 + int64(byteAt(s, k + 1))) * 256 + int64(byteAt(s, k + 2))) * 256 + int64(byteAt(s, k + 3))

proc crc(s: string; first, last: int): int64 =
  var c = 0xFFFFFFFF'u32
  for k in first ..< last:
    c = c xor uint32(byteAt(s, k))
    for b in 0 ..< 8:
      if (c and 1'u32) == 1'u32: c = 0xEDB88320'u32 xor (c shr 1'u32)
      else: c = c shr 1'u32
  result = int64(c xor 0xFFFFFFFF'u32)

proc inflated(z: seq[int]): seq[int] =
  ## Undoes deflate's fixed code, the only one narry writes, from the definition (RFC 1951).
  result = @[]
  var at = 16                                  # bits; the two bytes of zlib's head are passed
  proc bits(z: seq[int]; at: var int; n: int): int =
    result = 0
    var worth = 1
    for k in 0 ..< n:
      result = result + worth * ((z[at div 8] shr (at mod 8)) and 1)
      worth = worth * 2
      at = at + 1
  proc code(z: seq[int]; at: var int; n, start: int): int =
    result = start
    for k in 0 ..< n: result = result * 2 + bits(z, at, 1)
  assert z[0] == 0x78 and (z[0] * 256 + z[1]) mod 31 == 0
  assert bits(z, at, 3) == 3
  while true:
    var s = code(z, at, 7, 0)
    if s <= 23: s = s + 256
    else:
      s = code(z, at, 1, s)
      if s >= 48 and s <= 191: s = s - 48
      elif s >= 192 and s <= 199: s = s - 192 + 280
      else: s = code(z, at, 1, s) - 400 + 144
    if s == 256: break
    if s < 256: result.add s
    else:
      var length = 258
      if s < 285:
        let extra = (if s < 265: 0 else: (s - 261) div 4)
        length = 3
        for k in 257 ..< s: length = length + (1 shl (if k < 265: 0 else: (k - 261) div 4))
        length = length + bits(z, at, extra)
      let d = code(z, at, 5, 0)
      var distance = 1
      for k in 0 ..< d: distance = distance + (1 shl (if k < 4: 0 else: k div 2 - 1))
      distance = distance + bits(z, at, (if d < 4: 0 else: d div 2 - 1))
      assert distance <= result.len and distance <= 32768
      for k in 0 ..< length: result.add result[result.len - distance]
  var a = 1
  var b = 0
  for k in 0 ..< result.len:
    a = (a + result[k]) mod 65521
    b = (b + a) mod 65521
  let n = z.len
  assert (at + 7) div 8 == n - 4
  assert z[n - 4] * 256 + z[n - 3] == b and z[n - 2] * 256 + z[n - 1] == a

proc readBack(png: string): Picture =
  result = Picture(columns: 0, rows: 0, channels: 0, palette: @[], pixels: @[])
  assert byteAt(png, 0) == 0x89 and png[1] == 'P' and png[2] == 'N' and png[3] == 'G'
  var at = 8
  var z: seq[int] = @[]
  var ended = false
  while at < png.len:
    assert not ended
    let n = int(four(png, at))
    assert four(png, at + 8 + n) == crc(png, at + 4, at + 8 + n)
    let first = at + 8
    case png[at + 5]
    of 'H':
      result.columns = int(four(png, first))
      result.rows = int(four(png, first + 4))
      assert byteAt(png, first + 8) == 8
      result.channels = (if byteAt(png, first + 9) == 3: 1 elif byteAt(png, first + 9) == 2: 3 else: 4)
    of 'L':
      for k in first ..< first + n: result.palette.add byteAt(png, k)
    of 'D':
      for k in first ..< first + n: z.add byteAt(png, k)
    else: ended = true
    at = at + n + 12
  assert ended
  let lines = inflated(z)
  let c = result.channels
  let wide = result.columns * c
  assert lines.len == result.rows * (wide + 1)
  for r in 0 ..< result.rows:
    let way = lines[r * (wide + 1)]
    for k in 0 ..< wide:
      let here = result.pixels.len
      let left = (if k >= c: result.pixels[here - c] else: 0)
      let above = (if r > 0: result.pixels[here - wide] else: 0)
      let corner = (if k >= c and r > 0: result.pixels[here - wide - c] else: 0)
      var guess = 0
      if way == 1: guess = left
      elif way == 2: guess = above
      elif way == 4:
        let p = left + above - corner
        guess = corner
        if abs(p - above) <= abs(p - corner): guess = above
        if abs(p - left) <= abs(p - above) and abs(p - left) <= abs(p - corner): guess = left
      result.pixels.add (lines[r * (wide + 1) + 1 + k] + guess) mod 256

proc same(a, b: seq[int]): bool =
  result = a.len == b.len
  if result:
    for k in 0 ..< a.len:
      if a[k] != b[k]: result = false

proc run() {.canFail.} =
  for backend in Backend:
    # every number from 0 to 255, in gray, is its own gray, the first row at the top
    let all = reshape(arange(256, dtInt32, backend), [8, 32])
    let gray = readBack(picture(all, grays, low = 0, high = 255))
    assert gray.columns == 32 and gray.rows == 8 and gray.channels == 1 and same(gray.pixels, toInts(all))
    for k in 0 ..< 256: assert gray.palette[3 * k] == k and gray.palette[3 * k + 2] == k

    # the smallest and the largest take the first and the last color; a view is read as it is seen
    let table = asarray([[1, 2, 3], [4, 5, 9]], dtInt32, backend)
    let named = readBack(picture(table.T, ["#102030", "#ff8800"]))
    assert named.columns == 2 and named.rows == 3
    assert named.pixels[0] == 0 and named.pixels[5] == 255 and named.pixels[1] == 96       # (4 - 1) / 8 of 256
    assert named.palette[0] == 16 and named.palette[2] == 48 and named.palette[765] == 255 and named.palette[766] == 136
    # what is beyond the ends takes their colors
    assert same(readBack(picture(table, low = 2, high = 4)).pixels, @[0, 0, 128, 255, 255, 255])
    assert same(readBack(picture(asarray([5, 5], dtInt32, backend))).pixels, @[0, 0])      # nothing between smallest and largest
    assert same(readBack(picture(table > 3, grays)).pixels, @[0, 0, 0, 255, 255, 255])
    assert same(readBack(picture(table > 0, grays)).pixels, @[255, 255, 255, 255, 255, 255])

    # a square for each number
    let large = readBack(picture(table, zoom = 3))
    assert large.columns == 9 and large.rows == 6 and large.pixels[0] == large.pixels[20] and large.pixels[53] == 255

    # red, green and blue: floats to 1, integers to 255, cut beyond
    let red = asarray([[[1.0, 0.0, 0.5], [2.0, -1.0, 0.2]]], dtFloat32, backend)
    let pixel = readBack(picture(red))
    assert pixel.channels == 3 and pixel.columns == 2 and pixel.rows == 1 and same(pixel.pixels, @[255, 0, 128, 255, 0, 51])
    assert same(readBack(picture(asarray([[[1, 300, 128, 7]]], dtInt32, backend))).pixels, @[1, 255, 128, 7])

    # a NaN is transparent, an infinity is the end it is past
    let odd = asarray([0.0, 0.0 / 0.0, 1.0, 1.0 / 0.0, -1.0 / 0.0], dtFloat32, backend)
    let holes = readBack(picture(odd, grays))
    assert holes.channels == 4 and same(holes.pixels, @[0, 0, 0, 255, 0, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 255])

    assert fails(picture(table, ["red"])) and fails(picture(table, ["#12345g"])) and fails(picture(table, zoom = 0))
    assert fails(picture(table, low = 3, high = 1)) and fails(picture(zeros([0, 4], dtFloat32, backend)))
    assert fails(picture(zeros([2, 2, 2], dtFloat32, backend))) and fails(picture(sum(table)))
    let none: seq[string] = @[]
    assert fails(picture(table, none))

  # what compresses, what does not, and what repeats from far away (more than 32768 bytes back)
  let noise = randomState(3).randint(0, 256, [150, 300])
  let twice = concat([noise, noise, zeros([40, 300], dtInt64)], axis = 0)
  let png = picture(twice, grays, low = 0, high = 255)
  assert same(readBack(png).pixels, toInts(twice))
  let wave = linspace(0.0, 1.0, 120)
  let rgb = stack([broadcastTo(wave, [50, 120]), broadcastTo(wave * wave, [50, 120]), randomState(4).uniform(0.0, 1.0, [50, 120])], axis = 2)
  assert same(readBack(picture(rgb)).pixels, toInts(astype(floor(rgb * 255.0 + 0.5), dtInt64)))
  assert picture(zeros([300, 300])).len < 2000
  assert greys == grays           # its name in 0.3.2
  assert fails(picture(asarray([1 + 2'j, 2 + 0'j])))
  when not defined(js):
    assert refuses(savePicture("no such folder/a.png", wave))

try:
  run()
except ArrayError as e:
  assert false, e.msg
