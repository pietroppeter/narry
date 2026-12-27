## Builds narry's CPU backend as a static library with a C interface (decision 0003):
##
##   nim r tools/library.nim                    # build/libnarry.a and build/narry.h
##   nim r tools/library.nim --out:some/folder
##   nim r tools/library.nim --debug            # quick to build, slow to run
##   nim r tools/library.nim --header           # writes the codes of src/narry/narry.h again, and builds nothing
##
## Then a program links it, on Nim or on Nimony, and compiles without the loops of the backend:
##
##   nim c -d:narryLibrary=$PWD/build/libnarry.a program.nim
##
## How it is built is in `src/narry/buildlibrary.nim`, which an installed narry has too. Here are the checks that only a checkout needs:
## that `narry.h` has the codes and the functions of the library.
import std/[algorithm, os, parseopt, sequtils, strutils]
import ../src/narry/[buildlibrary, dtypes, ops, shapes, version]

const root = currentSourcePath.parentDir.parentDir

var folder = root / "build"
var fast, rewrite = false
for kind, key, val in getopt():
  if kind == cmdLongOption and key == "out": folder = absolutePath(val)
  elif kind == cmdLongOption and key == "debug": fast = true
  elif kind == cmdLongOption and key == "header": rewrite = true
  else: quit("usage: nim r tools/library.nim [--out:folder] [--debug] [--header]")

# ---- The header agrees with the library

const header = root / "src/narry/narry.h"
const codesFrom = "/* ---- codes: written by tools/library.nim --header, from the enums of narry */\n"
const codesTo = "/* ---- end of the codes */"

proc snake(s: string): string =
  ## `bLessEqual` without its first letter, as C writes it: `LESS_EQUAL`.
  for i, c in s:
    if i > 0 and c.isUpperAscii: result.add '_'
    result.add c.toUpperAscii

proc codes[T: enum](what, prefix: string; drop: int): string =
  ## An enum of narry as an enum of C.
  var line = "typedef enum {\n "
  for x in T:
    let item = " NARRY_" & prefix & snake(($x)[drop .. ^1]) & " = " & $ord(x) & (if x == high(T): "" else: ",")
    if line.len - line.rfind('\n') + item.len > 110: line.add "\n "
    line.add item
  result = line & "\n} narry_" & what & ";\n"

let written = codes[DType]("dtype_code", "", 2) & codes[UnaryOp]("unary_op", "", 1) & codes[BinaryOp]("binary_op", "", 1) &
  codes[ReduceOp]("reduce_op", "REDUCE_", 1) & codes[CopyMode]("copy_mode", "", 0) & codes[Place]("place", "", 0)
var text = readFile(header).replace("\r\n", "\n")      # git gives Windows other line ends
let first = text.find(codesFrom) + codesFrom.len
let last = text.find(codesTo)
if rewrite:
  writeFile(header, text[0 ..< first] & written & text[last .. ^1])
  quit(0)
if text[first ..< last] != written: quit("ERROR narry.h has other codes than narry: nim r tools/library.nim --header")
if "#define NARRY_ABI " & $narryAbi & "\n" notin text: quit("ERROR NARRY_ABI in narry.h is not narryAbi")

proc signature(declaration: string): string =
  ## A function's name and how many arguments it takes: `narry_copy 1`.
  let open = declaration.find('(')
  var depth = 0
  var inside = ""
  for c in declaration[open .. ^1]:
    if c == ')': dec depth
    if depth == 0: break
    if c != '(' and depth == 1: inside.add c
    if c == '(': inc depth
  # Nim's `a, b: Handle; c: cint`, C's `narry a, narry b, int c`: an argument for each mark, and one
  let n = (if inside.strip in ["", "void"]: 0 else: inside.count({',', ';'}) + 1)
  result = declaration[0 ..< open].splitWhitespace[^1].strip(chars = {'*'}) & " " & $n

proc withoutComments(c: string): string =
  var rest = c
  while (let a = rest.find("/*"); a >= 0):
    result.add rest[0 ..< a]
    rest = rest[rest.find("*/") + 2 .. ^1]
  result.add rest

let inHeader = sorted(withoutComments(text[last .. ^1].replace(codesTo)).split(';').filterIt("narry_" in it and '(' in it).mapIt(signature(it)))
let inLibrary = sorted(readFile(root / "src/narry/capi.nim").replace("\r\n", "\n").split("\nproc narry_")[1 .. ^1].mapIt(signature("narry_" & it)))
if inHeader != inLibrary:
  quit("ERROR narry.h and capi.nim have other functions:\n  only in narry.h: " &
    inHeader.filterIt(it notin inLibrary).join(", ") & "\n  only in capi.nim: " & inLibrary.filterIt(it notin inHeader).join(", "))

# ---- The library

buildLibrary(folder, fast)
