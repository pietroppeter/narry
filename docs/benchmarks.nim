## A run of the benchmark (`tools/bench/run.py`), read for the page *Benchmark* and for the posts about it: the
## times, how narry's compare with NumPy's, and the two drawings. The page reads the last run
## (`docs/data/bench/`, a file for each machine); a post reads the copy of the run it tells, in its own data folder, so its numbers stay.
import std/[json, math, strformat, strutils, algorithm]
from tabelline import Text, html

type
  Bench* = object
    data*: JsonNode
  Verdict* = enum vFaster, vEven, vSlower

const
  inGroups* = ["elementwise", "comparisons", "reductions", "picking", "sorting", "making", "dtypes", "views", "formulas"]
    ## The groups whose sizes count items; `product`, `calls` and `curves` are apart.
  threeSizes* = [10, 1000, 1_000_000]
  curveSizes* = [10, 1000, 10_000, 1_000_000, 10_000_000]
  even* = 1.25   ## within this factor, in either direction, two times count as the same
  shadeLimits = [2.0, 5.0]   ## how many times faster or slower the second and the third shade of a colour start

proc readBench*(path: string): Bench = Bench(data: parseFile(path))

proc label*(b: Bench): string = b.data["label"].getStr   ## the name of its machine

proc ran*(b: Bench; program: string): bool = b.data["times"].hasKey(program)   ## whether the run has this program

proc has*(b: Bench; program, group, name: string; size: int): bool =
  b.data["times"]{program, group, name, $size} != nil

proc ns*(b: Bench; program, group, name: string; size: int): float =
  ## Nanoseconds an item, in the fastest round.
  doAssert b.has(program, group, name, size), &"the run has no {program}, {group}, {name} at {size}"
  b.data["times"][program][group][name][$size].getFloat

iterator cases*(b: Bench; group: string): string =
  for name, _ in b.data["times"]["numpy"][group]: yield name

proc ratio*(b: Bench; group, name: string; size: int; program = "nim"; beside = "numpy"): float =
  ## The time of `program` over the time of NumPy: 2 takes twice as long, 0.5 half.
  b.ns(program, group, name, size) / b.ns(beside, group, name, size)

func verdict*(ratio: float): Verdict =
  if ratio < 1 / even: vFaster elif ratio > even: vSlower else: vEven

proc ratios*(b: Bench; size: int; program = "nim"; beside = "numpy"): seq[tuple[group, name: string, ratio: float]] =
  ## Every operation of the nine groups at one size, the one that compares best first.
  for g in inGroups:
    for name in b.cases(g): result.add (g, name, b.ratio(g, name, size, program, beside))
  result.sort(proc (x, y: auto): int = cmp(x.ratio, y.ratio))

proc count*(b: Bench; size: int; v: Verdict; program = "nim"; beside = "numpy"): int =
  for r in b.ratios(size, program, beside):
    if verdict(r.ratio) == v: inc result

proc typical*(b: Bench; size: int; program = "nim"; beside = "numpy"): float =
  ## The geometric mean of the ratios: twice as fast here and half as fast there make 1.
  var logs = 0.0
  let all = b.ratios(size, program, beside)
  for r in all: logs += ln(r.ratio)
  exp(logs / float(all.len))

func short*(x: float): string =
  ## Two digits, for a reader: 0.28, 3.7, 42.
  if x >= 9.95: insertSep($int(round(x)), ',')
  elif x >= 0.995: formatFloat(x, ffDecimal, 1)
  elif x >= 0.0995: formatFloat(x, ffDecimal, 2)
  else: formatFloat(x, ffDecimal, 3)

func words*(ratio: float): string =
  ## `2.3 faster`, `1.4 slower`, or `even`.
  case verdict(ratio)
  of vEven: "even"
  of vFaster: short(1 / ratio) & " faster"
  of vSlower: short(ratio) & " slower"

func items*(n: int): string =
  case n
  of 1_000_000: "a million"
  of 10_000_000: "10 million"
  else: insertSep($n, ',')

# --------------------------------------------------------------------------------- the drawings
# They name no colour: the classes `.bench` of docs/theme.nim have them, the sea of narry and the purple of
# the reference. Every mark has a `<title>`, which a browser shows when the pointer rests on it.

func esc(s: string): string = s.multiReplace(("&", "&amp;"), ("<", "&lt;"), (">", "&gt;"), ("\"", "&quot;"))

func label(x, y: float; anchor, s: string; class = "lab"): string =
  &"""<text class="{class}" x="{x:.1f}" y="{y:.1f}" text-anchor="{anchor}">{esc(s)}</text>"""

proc tiles*(b: Bench; size: int; program = "nim"): string =
  ## Every operation at one size as a tile, in the column of its ratio with NumPy: on the left narry is faster.
  const
    width = 350.0
    tile = 6.0
    gap = 1.5
    firstBin = -7      # a column is a factor of the square root of two
    lastBin = 8
    across = 3         # tiles beside each other in a column
  let columnWidth = (width - 2) / float(lastBin - firstBin + 1)
  var columns: array[firstBin .. lastBin, seq[string]]
  for r in b.ratios(size, program):
    let bin = clamp(int(round(2 * log2(r.ratio))), firstBin, lastBin)
    let class = case verdict(r.ratio)
      of vFaster: "ours"
      of vEven: "same"
      of vSlower: "theirs"
    columns[bin].add &"""<rect class="{class}" WHERE width="{tile}" height="{tile}"><title>{esc(r.name)}: {words(r.ratio)}</title></rect>"""
  var tallest = 0
  for c in columns: tallest = max(tallest, (c.len + across - 1) div across)
  let base = float(tallest) * (tile + gap) + 6
  var marks = ""
  for bin, column in columns:
    let left = 1 + float(bin - firstBin) * columnWidth + (columnWidth - float(across) * (tile + gap) + gap) / 2
    for i, one in column:
      let (x, y) = (left + float(i mod across) * (tile + gap), base - float(i div across + 1) * (tile + gap))
      marks.add one.replace("WHERE", &"""x="{x:.1f}" y="{y:.1f}"""")
  func at(bin: int): float = 1 + (float(bin - firstBin) + 0.5) * columnWidth
  var axis = &"""<line class="axis" x1="0" y1="{base:.1f}" x2="{width}" y2="{base:.1f}"/>"""
  for (bin, s) in [(-6, "8× faster"), (-3, "3×"), (0, "even"), (3, "3×"), (6, "8× slower")]:
    axis.add &"""<line class="axis" x1="{at(bin):.1f}" y1="{base:.1f}" x2="{at(bin):.1f}" y2="{base + 4:.1f}"/>"""
    axis.add label(at(bin), base + 17, "middle", s)
  let height = int(base + 22)   # `{x:.0f}` would write a point after the number, which SVG refuses
  &"""<svg class="arr bench" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width} {height}" width="{width}" height="{height}" role="img" aria-label="{b.ratios(size, program).len} operations at {items(size)} items: {b.count(size, vFaster, program)} faster than NumPy, {b.count(size, vEven, program)} even, {b.count(size, vSlower, program)} slower">{axis}{marks}</svg>"""

proc curves*(b: Bench): string =
  ## The ten typical operations at five sizes: a small panel each, two lines, nanoseconds an item. Both axes are
  ## logarithmic, and every panel covers the same three and a half decades, so that slopes and distances compare.
  const
    panelWidth = 168.0
    panelHeight = 128.0
    (plotLeft, plotRight, plotTop, plotBottom) = (28.0, 155.0, 24.0, 104.0)
    decades = 3.5
    ticks = [(10, "10"), (1000, "1K"), (10_000, "10K"), (1_000_000, "1M"), (10_000_000, "10M")]
  var panels = ""
  var i = 0
  func x(n: int): float = plotLeft + (log10(float(n)) - 1) / 6 * (plotRight - plotLeft)
  for name in b.cases("curves"):
    var low = 1e30
    for n in curveSizes:
      for program in ["nim", "numpy"]: low = min(low, b.ns(program, "curves", name, n))
    let bottom = log10(low) - 0.15
    proc y(ns: float): float = plotBottom - (log10(ns) - bottom) / decades * (plotBottom - plotTop)
    var one = label(0, 11, "start", name, "name")
    for d in int(ceil(bottom)) .. int(floor(bottom + decades)):
      let at = y(pow(10.0, float(d)))
      one.add &"""<line class="grid" x1="{plotLeft}" y1="{at:.1f}" x2="{plotRight}" y2="{at:.1f}"/>"""
      one.add label(plotLeft - 4, at + 3.5, "end", (if d >= 3: $int(pow(10.0, float(d - 3))) & "K" elif d >= 0: $int(pow(10.0, float(d))) else: formatFloat(pow(10.0, float(d)), ffDecimal, -d)))
    for (n, s) in ticks: one.add label(x(n), plotBottom + 14, "middle", s)
    for (program, class) in [("numpy", "theirs"), ("nim", "ours")]:
      var path, dots = ""
      for n in curveSizes:
        let t = b.ns(program, "curves", name, n)
        path.add &"""{(if path.len == 0: "M" else: "L")}{x(n):.1f} {y(t):.1f}"""
        let mark = if program == "nim": &"""<rect class="{class}" x="{x(n) - 3.5:.1f}" y="{y(t) - 3.5:.1f}" width="7" height="7">"""
                   else: &"""<circle class="{class}" cx="{x(n):.1f}" cy="{y(t):.1f}" r="3.5">"""
        dots.add mark & &"""<title>{(if program == "nim": "narry" else: "NumPy")}, {items(n)} items: {short(t)} ns an item</title>""" &
          (if program == "nim": "</rect>" else: "</circle>")
      one.add &"""<path class="line {class}" d="{path}"/>{dots}"""
    panels.add &"""<g transform="translate({i mod 2 * int(panelWidth + 14)} {24 + i div 2 * int(panelHeight + 8)})">{one}</g>"""
    inc i
  let legend = """<rect class="ours" x="0" y="4" width="7" height="7"/>""" & label(12, 11, "start", "narry, Nim 2") &
    """<circle class="theirs" cx="128" cy="7.5" r="3.5"/>""" & label(136, 11, "start", "NumPy, one thread") & label(350, 11, "end", "ns an item")
  let height = 24 + (i + 1) div 2 * int(panelHeight + 8)
  &"""<svg class="arr bench" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 350 {height}" width="350" height="{height}" role="img" aria-label="Ten operations at five sizes, narry beside NumPy">{legend}{panels}</svg>"""

# --------------------------------------------------------------------------------- whole programs
# A run of `tools/bench/whole.py` (docs/data/whole/, a file for each machine): what people do with an array, on every way to
# run narry. And the same programs on the library as it was, for the post How fast is narry?

type
  Way* = tuple[name, dtype, beside, title, under: string]
    ## A column of `board`: a way to run and its dtype, the way it is compared with in the same dtype, and what stands over the column, in two lines.
  Moment* = tuple[commit, name: string]   ## a version of the library in the history

const programs* = [("planets", "Five planets, 200 steps"), ("bell", "One long formula"), ("standardise", "Standardise a table"), ("chances", "Scores to chances"),
  ("clusters", "A step of k-means"), ("over", "Pick with a mask"), ("orders", "Sort and count"), ("life", "Game of life"), ("learn", "Regression by hand"),
  ("product", "Matrix product"), ("solve", "500 equations"), ("spectrogram", "Spectrogram"), ("fit", "Fit ten classes"), ("pca", "PCA")]
  ## The programs of tools/bench/programs.nim, and their names for a reader.

proc hasWhole*(b: Bench; way, dtype, program: string): bool = b.data["times"]{way, dtype, program} != nil

proc bestOf(passes: JsonNode): float =
  result = Inf
  for p in passes: result = min(result, p[0].getFloat)

proc ms*(b: Bench; way, dtype, program: string): float =
  ## Milliseconds of a whole program, in the fastest run of all.
  doAssert b.hasWhole(way, dtype, program), &"the run has no {way}, {dtype}, {program}"
  bestOf(b.data["times"][way][dtype][program])

proc wholeRatio*(b: Bench; program: string; w: Way): float = b.ms(w.name, w.dtype, program) / b.ms(w.beside, w.dtype, program)

proc wholeTypical*(b: Bench; w: Way): float =
  ## The geometric mean over the programs.
  var logs, n = 0.0
  for (p, _) in programs:
    if b.hasWhole(w.name, w.dtype, p): (logs += ln(b.wholeRatio(p, w)); n += 1)
  exp(logs / n)

proc wholeSpread*(b: Bench): tuple[middle, nine: float] =
  ## How far apart the passes are, the slowest over the fastest: the middle program, and the one at nine tenths.
  var all: seq[float]
  for way, by in b.data["times"]:
    for dtype, its in by:
      for p, passes in its:
        var most = 0.0
        for one in passes: most = max(most, one[0].getFloat)
        all.add most / bestOf(passes)
  sort(all)
  (all[all.len div 2], all[all.len * 9 div 10])

func tone(ratio: float): string =
  ## The class of a cell: `f` for faster and `s` for slower, 1 to 3 for how much.
  let far = max(ratio, 1 / ratio)
  if verdict(ratio) == vEven: "e" else: (if ratio < 1: "f" else: "s") & (if far < shadeLimits[0]: "1" elif far < shadeLimits[1]: "2" else: "3")

func tint*(ratio: float): string =
  ## The colour of `board` for a cell of a table: the sea for faster than NumPy, the purple for slower, grey for about the same.
  let t = tone(ratio)
  if t == "e": return "var(--neutral-2)"
  let (ink, much) = if t[0] == 'f': ("--secondary", [16, 32, 50]) else: ("--primary", [14, 29, 46])
  &"color-mix(in srgb, var({ink}) {much[ord(t[1]) - ord('1')]}%, var(--paper))"

func colourKey*(): Text =
  ## What the colours of `tint` mean, for the foot of a table: a line for faster, for about the same and for slower, with the shades in use.
  func dots(ratios: varargs[float]): string =
    for r in ratios: result.add "<span class=\"swatch\" style=\"--swatch:" & tint(r) & "\"></span>"
  let (two, five) = ($int(shadeLimits[0]), $int(shadeLimits[1]))
  html("<div class=\"colour-key\">" & dots(1 / 1.5, 1 / 3.0, 1 / 9.0) & "faster than NumPy<br>" &
       dots(1.0) & "about the same, within " & $int((even - 1) * 100) & "%<br>" &
       dots(1.5, 3.0, 9.0) & "slower than NumPy<br>" &
       "Each time is compared with NumPy's on the same number of cores. The three shades: up to " & two & " times, " & two & " to " & five & " times, more than " & five & " times.</div>")

func cell(ratio: float): string =
  case verdict(ratio)
  of vEven: "="
  of vFaster: "↑" & short(1 / ratio)
  of vSlower: "↓" & short(ratio)

proc board*(b: Bench; ways: openArray[Way]): string =
  ## A row for each program, a column for each way to run, and in a cell how many times faster (↑, the sea) or slower (↓, the purple) than NumPy.
  const (width, names, rowHeight, top) = (350.0, 118.0, 23.0, 34.0)
  let ways = @ways   # what `row` below holds on to
  let w = (width - names) / float(ways.len)
  var s = ""
  for i, way in ways:
    s.add label(names + (float(i) + 0.5) * w, 11, "middle", way.title, "col")
    s.add label(names + (float(i) + 0.5) * w, 24, "middle", way.under)
  proc row(y: float; title: string; ratio: proc (w: Way): float; tip: proc (w: Way): string; class = "lab") =
    s.add label(0, y + 15, "start", title, class)
    for i, way in ways:
      let r = ratio(way)
      let x = names + float(i) * w
      if r > 0:
        s.add &"""<g><title>{esc(tip(way))}</title><rect class="{tone(r)}" x="{x + 1:.1f}" y="{y:.1f}" width="{w - 2:.1f}" height="{rowHeight - 2}" rx="2"/>{label(x + w / 2, y + 15, "middle", cell(r), "num")}</g>"""
      else: s.add label(x + w / 2, y + 15, "middle", "–")
  var y = top
  for i in 0 ..< programs.len:
    let (p, title) = programs[i]
    row(y, title, proc (w: Way): float = (if b.hasWhole(w.name, w.dtype, p): b.wholeRatio(p, w) else: 0.0),
        proc (w: Way): string = &"{title}, {w.title} {w.under}: {short(b.ms(w.name, w.dtype, p))} ms, NumPy {short(b.ms(w.beside, w.dtype, p))} ms")
    y += rowHeight
  y += 6
  row(y, "The typical program", proc (w: Way): float = b.wholeTypical(w), proc (w: Way): string = &"the typical program, {w.title} {w.under}: {short(b.wholeTypical(w))} times NumPy's time", "name")
  let height = int(y + rowHeight + 1)
  &"""<svg class="arr bench board" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 350 {height}" width="350" height="{height}" role="img" aria-label="Whole programs on {ways.len} ways to run narry, beside NumPy">{s}</svg>"""

proc kinds*(runs: openArray[Bench]; program = "nim"): string =
  ## A row for each kind of operation of the benchmark, and for each machine a column for each of the three sizes: the typical time beside NumPy's.
  const (width, names, rowHeight, top) = (350.0, 118.0, 23.0, 34.0)
  const titles = [("elementwise", "Number by number"), ("comparisons", "Comparisons, bits"), ("reductions", "Sums, largest, means"), ("picking", "Masks and positions"),
    ("sorting", "Sorting and sets"), ("making", "Making arrays"), ("dtypes", "Other dtypes"), ("views", "Views"), ("formulas", "Formulas")]
  let w = (width - names) / float(runs.len * 3)
  var s = ""
  for m, b in runs:
    let left = names + float(m * 3) * w
    s.add label(left + 1.5 * w, 11, "middle", b.label, "col")
    for i, n in threeSizes: s.add label(left + (float(i) + 0.5) * w, 24, "middle", ["10", "1,000", "1M"][i])
  var y = top
  for (group, title) in titles:
    s.add label(0, y + 15, "start", title)
    for m, b in runs:
      for i, n in threeSizes:
        var logs, count = 0.0
        for name in b.cases(group): (logs += ln(b.ratio(group, name, n, program)); count += 1)
        let r = exp(logs / count)
        let x = names + float(m * 3 + i) * w
        s.add &"""<g><title>{title}, {b.label}, {items(n)} items: {short(r)} times NumPy's time</title><rect class="{tone(r)}" x="{x + 1:.1f}" y="{y:.1f}" width="{w - 2:.1f}" height="{rowHeight - 2}" rx="2"/>{label(x + w / 2, y + 15, "middle", cell(r), "num")}</g>"""
    y += rowHeight
  &"""<svg class="arr bench board" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 350 {int(y + 1)}" width="350" height="{int(y + 1)}" role="img" aria-label="Kinds of operations at three sizes, beside NumPy">{s}</svg>"""

proc moments*(h: Bench): seq[Moment] =
  for v in h.data["versions"]: result.add (v["commit"].getStr, v["name"].getStr)

proc then*(h: Bench; commit, way, program: string): float =
  ## Milliseconds of a program on a version of the library, 0 when it could not run it yet. The way is `c float64`, `c float32` or `js float64`.
  let passes = h.data["times"][commit][way]{program}
  if passes == nil: 0.0 else: bestOf(passes)

proc climb*(h: Bench; way: string; names: openArray[string] = []): seq[float] =
  ## For each version, how many times faster than the first one the typical program is, among those the first could run (or `names`).
  let all = h.moments
  for (commit, _) in all:
    var logs, n = 0.0
    for (p, _) in programs:
      if h.then(all[0].commit, way, p) > 0 and (names.len == 0 or p in names):
        logs += ln(h.then(all[0].commit, way, p) / h.then(commit, way, p))
        n += 1
    result.add exp(logs / n)

proc ladder*(h: Bench): string =
  ## A row for each version, with a bar for C and one for a browser: how many times faster than at the start.
  let (c, js) = (h.climb("c float64"), h.climb("js float64"))
  let most = max(max(c), max(js))
  const (left, right, rowHeight) = (152.0, 318.0, 30.0)
  func x(v: float): float = left + (right - left) * v / most
  var s = &"""<rect class="ours" x="{left}" y="3" width="9" height="9"/>{label(left + 13, 11, "start", "compiled to C")}<rect class="page" x="{left + 92}" y="3" width="9" height="9"/>{label(left + 105, 11, "start", "in a browser")}"""
  var y = 22.0
  for i, (_, name) in h.moments:
    let release = name[0] in Digits or name == "now"
    s.add label(left - 8, y + 16, "end", (if release and name != "now": "release " & name else: name), (if release: "name" else: "lab"))
    for k, (v, class) in [(c[i], "ours"), (js[i], "page")]:
      s.add &"""<g><title>{esc(name)}: {short(v)} times faster than at the start</title><rect class="{class}" x="{left}" y="{y + 1 + float(k) * 12:.1f}" width="{x(v) - left:.1f}" height="10" rx="1"/>{label(x(v) + 4, y + 9.5 + float(k) * 12, "start", "×" & short(v))}</g>"""
    y += rowHeight
  &"""<svg class="arr bench board" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 350 {int(y)}" width="350" height="{int(y)}" role="img" aria-label="How many times faster the typical program became, version by version">{s}</svg>"""

proc paths*(h: Bench; numpy: Bench): string =
  ## A small panel for each program: its time on every version, on C and in a browser, beside NumPy's time today, which is the line at 1. Logarithmic.
  const (panelWidth, panelHeight, plotLeft, plotRight, plotTop, plotBottom) = (168.0, 104.0, 26.0, 166.0, 20.0, 90.0)
  const (low, high) = (-1.0, 2.6)     # from ten times faster to four hundred times slower
  let all = h.moments
  var panels = ""
  func y(r: float): float = plotBottom - (clamp(log10(r), low, high) - low) / (high - low) * (plotBottom - plotTop)
  func x(i: int): float = plotLeft + float(i) / float(all.len - 1) * (plotRight - plotLeft - 4)
  for i, (p, title) in programs:
    var one = label(0, 10, "start", title, "name")
    for (r, s) in [(0.1, "0.1"), (1.0, "1"), (10.0, "10"), (100.0, "100")]:
      one.add &"""<line class="{(if r == 1.0: "axis" else: "grid")}" x1="{plotLeft}" y1="{y(r):.1f}" x2="{plotRight}" y2="{y(r):.1f}"/>{label(plotLeft - 4, y(r) + 3.5, "end", s)}"""
    for (way, class) in [("js float64", "page"), ("c float64", "ours")]:
      var path, dots = ""
      for k, (commit, name) in all:
        let t = h.then(commit, way, p)
        if t == 0: continue
        let r = t / numpy.ms("numpy", "float64", p)
        path.add &"""{(if path.len == 0: "M" else: "L")}{x(k):.1f} {y(r):.1f}"""
        dots.add &"""<rect class="{class}" x="{x(k) - 2:.1f}" y="{y(r) - 2:.1f}" width="4" height="4"><title>{esc(title)}, {esc(name)}, {(if class == "page": "browser" else: "C")}: {short(t)} ms, {short(r)} times NumPy's</title></rect>"""
      one.add &"""<path class="line {class}" d="{path}"/>{dots}"""
    panels.add &"""<g transform="translate({i mod 2 * int(panelWidth + 14)} {22 + i div 2 * int(panelHeight)})">{one}</g>"""
  let legend = """<rect class="ours" x="0" y="4" width="9" height="9"/>""" & label(13, 12, "start", "compiled to C") & """<rect class="page" x="92" y="4" width="9" height="9"/>""" & label(105, 12, "start", "in a browser") & label(350, 12, "end", "1 is NumPy today")
  let height = 22 + (programs.len + 1) div 2 * int(panelHeight)
  &"""<svg class="arr bench board" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 350 {height}" width="350" height="{height}" role="img" aria-label="Every program on every version of the library, beside NumPy">{legend}{panels}</svg>"""
