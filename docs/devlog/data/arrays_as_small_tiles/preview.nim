## Frames of the film as raw commands, and its labels, for preview.py: preview <widths file or -> <out> <moments, or from:to:fps>
import tiles, nimshot
import std/[os, strutils, streams]
if paramStr(1) == "-":
  for i in 0 ..< labelCount():
    let (s, z, f) = labelInfo(i)
    echo "L\t", z, "\t", f, "\t", s
  quit 0
var i = 0
for w in readFile(paramStr(1)).splitLines:
  if w != "": setLabelWidth(i, parseFloat(w)); inc i
var ts: seq[float]
for k in 3 .. paramCount():
  let p = paramStr(k).split(':')
  if p.len == 3:
    let (a, b, f) = (parseFloat(p[0]), parseFloat(p[1]), parseFloat(p[2]))
    for n in 0 ..< int((b - a) * f): ts.add a + n.float / f
  else: ts.add parseFloat(p[0])
let o = newFileStream(paramStr(2), fmWrite)
for t in ts:
  let (p, n) = runFrame(t)
  o.write int32(n)
  if n > 0: o.writeData(p, n * 40)
o.close
