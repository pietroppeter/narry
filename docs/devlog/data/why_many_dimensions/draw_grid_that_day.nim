## The rule that draws an array with any number of axes, as it was in the library, in `draw.nim`, on 24 December 2026:
## a copy to read, which nothing compiles.

proc drawGrid(d: var Drawing; s: Strided; o: DrawOptions; lo, hi: float; x0, avail: int; centre: bool;
              notes: var seq[string]): int =
  ## The array as its shape says, from `x0`, in at most `avail` units. Returns the width it took.
  let n = s.shape.len
  let arrows = o.arrows
  let padLeft = if arrows and n >= 2: 24 else: 0
  let p = plan(s, o, avail - padLeft)
  let g = p.g
  let axCols = p.first + g - 1
  let axRows = p.first + g - 2
  let axGrids = p.first + g - 3
  let axLines = p.first + g - 4
  let pixel = o.look == lkColour and n >= 1 and s.shape[n - 1] >= 3
  let xs = places(p.cs, p.t)
  let ys = places(p.rs, p.t)
  let colsCut = p.cs.len < p.cols
  let rowsCut = p.rs.len < p.rows
  let gridW = p.cs.len * p.t + gaps(p.cs) * gapWidth + (if rowsCut: 20 else: 0)
  let gridH = p.rs.len * p.t + gaps(p.rs) * gapWidth + (if colsCut: 10 else: 0)
  let across = p.perLine * gridW + (p.perLine - 1) * gap
  var left = x0 + padLeft
  if centre and avail - padLeft > across: left = left + (avail - padLeft - across) div 2
  let padTop = if arrows and g >= 1: 16 else: 0
  let caption = if g >= 3: 13 else: 0
  let heading = if g >= 4: 15 else: 0
  let gridLines = if g == 3: (p.gs.len + p.perLine - 1) div p.perLine else: p.ls.len
  let lineH = heading + caption + gridH + 8
  let top = d.height + padTop
  # the last two axes, as arrows in the colours of their jumps, on the first grid
  if arrows and g >= 1 and p.cs.len > 0:
    let class = "ax" & $(axCols mod 3)
    let y = top - 7                    # over the names of the grids, when there are any
    let reach = min(gridW - 2, 40)
    d.arrow(left, y, left + reach, y, class)
    d.text(left + reach + 4, y + 4, axisName(o, axCols), "axlab " & class)
  if arrows and g >= 2 and p.rs.len > 0:
    let class = "ax" & $(axRows mod 3)
    let y = top + heading + caption
    let reach = min(gridH - 2, 40)
    d.arrow(left - 9, y, left - 9, y + reach, class)
    d.parts.add "<text class=\"axlab " & class & "\" text-anchor=\"middle\" transform=\"translate(" & $(left - 14) &
      " " & $(y + max(reach div 2, 17)) & ") rotate(-90)\">" & axisName(o, axRows) & "</text>"
  # the names: a heading over each line of grids, a caption over each grid
  for line in 0 ..< gridLines:
    let y = top + line * lineH
    if g >= 4: d.text(left, y + 11, stepName(o, axLines, p.ls[line]), "cap line" & (if arrows: " ax" & $(axLines mod 3) else: ""))
    if g >= 3:
      for k in 0 ..< p.perLine:
        let which = if g == 3: line * p.perLine + k else: k
        if which < p.gs.len:
          # a name that is wider than its grid gives way to the number of the step
          var name = stepName(o, axGrids, p.gs[which])
          if name.len * 5 > gridW + gap - 2: name = $p.gs[which]
          d.text(left + k * (gridW + gap), y + heading + 10, name, "cap" & (if arrows: " ax" & $(axGrids mod 3) else: ""))
  # the tiles, in reading order
  let m = count(s.memory)
  var index = newSeq[int](n)
  var ghostly = false
  let tilesW = gridW - (if rowsCut: 20 else: 0)
  let tilesH = gridH - (if colsCut: 10 else: 0)
  for jl in 0 ..< p.ls.len:
    for jg in 0 ..< p.gs.len:
      let onLine = if g == 3: jg div p.perLine else: jl
      let gx = left + (if g == 3: jg mod p.perLine else: jg) * (gridW + gap)
      let gy = top + onLine * lineH + heading + caption
      # where steps are skipped: dots in the gap, and the number of the steps beside it
      for j in 0 ..< p.cs.len:
        if j > 0 and p.cs[j] != p.cs[j - 1] + 1:
          d.text(gx + xs[j] - gapWidth div 2, gy + tilesH div 2 + 4, "⋯", "skip", "middle")
        if colsCut and edgeOfRun(p.cs, j):
          d.text(gx + xs[j] + p.inner div 2, gy + tilesH + 8, $p.cs[j], "pos", "middle")
      for j in 0 ..< p.rs.len:
        if j > 0 and p.rs[j] != p.rs[j - 1] + 1:
          d.text(gx + tilesW div 2, gy + ys[j] - gapWidth div 2 + 4, "⋮", "skip", "middle")
        if rowsCut and edgeOfRun(p.rs, j):
          d.text(gx + tilesW + 3, gy + ys[j] + p.inner div 2 + 3, $p.rs[j], "pos")
      for jr in 0 ..< p.rs.len:
        for jc in 0 ..< p.cs.len:
          let line = p.ls[jl]
          let grid = p.gs[jg]
          let row = p.rs[jr]
          let col = p.cs[jc]
          if g >= 1: index[axCols] = col
          if g >= 2: index[axRows] = row
          if g >= 3: index[axGrids] = grid
          if g >= 4: index[axLines] = line
          let where = position(s, index)
          if where < 0 or where >= m: continue
          let ordinal = ((line * p.grids + grid) * p.rows + row) * p.cols + col
          let x = gx + xs[jc]
          let y = gy + ys[jr]
          let tap = if o.tap: " data-i=\"" & $ordinal & "\"" else: ""
          let box = " x=\"" & $x & "\" y=\"" & $y & "\" width=\"" & $p.inner & "\" height=\"" & $p.inner & "\""
          var ghost = false
          if o.ghosts:
            for k in 0 ..< n:
              if s.strides[k] == 0 and index[k] > 0: ghost = true
          case o.look
          of lkColour:
            if pixel:
              let step = s.strides[n - 1]
              if where + 2 * step >= 0 and where + 2 * step < m:
                d.parts.add "<rect class=\"px\" fill=\"" & rgb(byte(number(s.memory, where)),
                  byte(number(s.memory, where + step)), byte(number(s.memory, where + 2 * step))) & "\"" &
                  box & tap & "/>"
            else:
              let v = byte(number(s.memory, where))
              d.parts.add "<rect class=\"px\" fill=\"" & rgb(v, v, v) & "\"" & box & tap & "/>"
          of lkGrey:
            let v = byte(number(s.memory, where))
            let tint = if o.tintByGrid: grid else: o.tint
            d.parts.add "<rect class=\"px\" fill=\"" & tinted(v, tint) & "\"" & box & tap & "/>"
            if p.numbers:
              d.text(x + p.inner div 2, y + p.inner div 2 + 3, $v, numberClass(v, tint), "middle")
          of lkShade:
            var class = "tile t" & $level(number(s.memory, where), lo, hi)
            if ghost:
              class = "ghost"
              ghostly = true
            if ordinal == o.sel and p.numbers: class.add " sel"
            d.tile(x, y, p.inner, (if p.numbers: label(s.memory, where) else: ""), class, tap)
          if ordinal == o.sel and not (o.look == lkShade and p.numbers):
            d.parts.add "<rect class=\"pick\" x=\"" & $(x - 1) & "\" y=\"" & $(y - 1) & "\" width=\"" &
              $(p.inner + 2) & "\" height=\"" & $(p.inner + 2) & "\"/>"
  d.height = top + gridLines * lineH - 6
  if g < 2: d.height = max(d.height, top + pitch)
  result = padLeft + (if centre: max(across, 0) + (left - x0 - padLeft) else: across)
  # in words: which axis went where, and what was left out
  if g >= 2: notes.add goes(o, axRows, "down") & ", " & goes(o, axCols, "across")
  elif g == 1: notes.add goes(o, axCols, "across")
  if g >= 4: notes.add "a grid for each " & axisOne(o, axGrids) & ", a line of grids for each " & axisOne(o, axLines)
  elif g == 3: notes.add "a grid for each " & axisOne(o, axGrids)
  if pixel: notes.add "a tile is a pixel: its " & $s.shape[n - 1] & " " & axisName(o, n - 1) & " are mixed"
  for k in 0 ..< p.first:
    if s.shape[k] > 1: notes.add axisName(o, k) & ": only the first of " & $s.shape[k] & " is drawn"
  if p.ls.len < p.lines: notes.add axisName(o, axLines) & ": " & runsText(p.ls) & " of " & $p.lines & " are drawn"
  if p.gs.len < p.grids: notes.add axisName(o, axGrids) & ": " & runsText(p.gs) & " of " & $p.grids & " are drawn"
  if rowsCut: notes.add axisName(o, axRows) & ": " & runsText(p.rs) & " of " & $p.rows & " are drawn"
  if colsCut: notes.add axisName(o, axCols) & ": " & runsText(p.cs) & " of " & $p.cols & " are drawn"
  if ghostly: notes.add "a tile in dashes is a ghost: it is not in memory, a stride of 0 reads its neighbour again"
