## Times narry's benchmark (tools/bench/bench.nim) built in three ways that take turns, and writes the fastest
## pass of each case, in nanoseconds an item, to speed.json. How the three were built, with the compiler of the old
## pin and the one of the new:
##
##   old/bin/nimony c -d:release --path:src -o:build/six/before tools/bench/bench.nim
##   new/bin/nimony c -d:release --path:src -o:build/six/after  tools/bench/bench.nim
##   new/bin/nimony n -d:release --path:src -o:build/six/native tools/bench/bench.nim
##
##   nim r docs/devlog/data/narry_on_nimony_6/speed.nim PASSES
import std/[json, os, osproc, strutils, tables]
const programs = ["before", "after", "native"]
var best: OrderedTable[string, array[3, float]]
var turns: seq[(int, string)]
for n in [10, 1000, 1_000_000]:
  for group in ["elementwise", "comparisons", "reductions", "picking", "sorting", "making", "dtypes", "views", "formulas"]:
    turns.add (n, group)
for side in [10, 100, 400]: turns.add (side, "product")
for side in [10, 50, 200]: turns.add (side, "decompositions")
for n in [10, 1000, 1_000_000]: turns.add (n, "transforms")
for pass in 1 .. parseInt(paramStr(1)):
  for (n, group) in turns:
    for i, program in programs:
      let (text, code) = execCmdEx("build/six/" & program & " " & $n & " " & group & " 2")
      doAssert code == 0, program & " " & $n & " " & group & "\n" & text
      for line in text.splitLines:
        let part = line.split(" | ")
        if part.len != 5: continue
        let key = $n & " | " & group & " | " & part[1]
        let time = parseFloat(part[3])
        var row = best.mgetOrPut(key, [Inf, Inf, Inf])
        row[i] = min(row[i], time)
        best[key] = row
  stderr.writeLine "pass ", pass
var rows = newJArray()
for key, row in best:
  let part = key.split(" | ")
  rows.add %*[parseInt(part[0]), part[1], part[2], row[0], row[1], row[2]]
writeFile(currentSourcePath().parentDir / "speed.json", $(%*{
  "about": "Written by speed.nim: size, group, case, and nanoseconds an item with narry built by the old pin (fe50052), by Nimony 6.0.0 through C, and by Nimony 6.0.0 without a C compiler. The fastest pass of each.",
  "machine": execProcess("grep -m1 'model name' /proc/cpuinfo").split(": ")[1].strip & ", 4 cores of a virtual machine, gcc " & execProcess("gcc -dumpfullversion").strip,
  "rows": rows}))
