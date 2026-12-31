## devlog: 24 Dec 2026 M research.7 | How array formulas are written | What a user types for a product, a slice or the last item in three Nim libraries, NumPy, the standard, Julia, R and Rust; how scikit-learn and SciPy really write them, counted; and thirty-four real formulas, twenty-nine of which narry now computes with NumPy's values.
## kind: research
import std/[strutils, strformat, json, os, tables, sequtils, math]
import nimib
import ../blocks
import narry
import ../../tools/referee
import ../../reference/formulas as formulaValues
import data/how_array_formulas_are_written/formulas_that_day

nbInit
nb.usePost()
nb.builtWith("formulas/formulas.nim", "The formulas in narry as they are today: the file the user guide and the usage phase are meant to reuse.")
nb.builtWith("formulas/formulas.json", "The same formulas as NumPy writes them, with where each comes from.")
nb.builtWith("tools/formulas.py", "Holds the formulas in NumPy, asks NumPy for their values and writes the two files above and reference/formulas.nim.")
nb.builtWith("tests/test_formulas.nim", "Compares narry's formulas with NumPy's values on every backend; it runs on Nim, Nimony and JavaScript.")

# ------------------------------------------------------------------------------------- the data
# Three files beside this post, each with the script that wrote it:
#   surface.json      how each library spells each thing (surface.py; typed by hand from sources)
#   usage.json        what scikit-learn and SciPy write, counted with Python's parser (usage.py)
#   tolerances.txt    how far narry's formulas are from NumPy's values, on the three targets
# and two copied from the repository on the day of the post, which the page shows and runs:
#   formulas_that_day.json (formulas/formulas.json, NumPy's side) and formulas_that_day.nim (formulas/formulas.nim)
let dataDir = docsDir / "devlog" / "data" / "how_array_formulas_are_written"
let surface = parseFile(dataDir / "surface.json")
let usage = parseFile(dataDir / "usage.json")
let about = parseFile(dataDir / "formulas_that_day.json")
let nimSource = readFile(dataDir / "formulas_that_day.nim")

func pct(part, whole: int): string = $int(round(100 * part / whole)) & "%"
func thousands(n: int): string = ($n).insertSep(',')
func cell(code: string): string =
  ## Code for a cell of a Markdown table: each line its own code span, bars escaped.
  if code.len == 0: return "—"
  # a space inside a span is a no-break space, so a phone breaks the line between two spans
  code.split("\n").mapIt("`" & it.replace("|", "\\|").replace(" ", "\u00A0") & "`").join(" ")

proc count(lib, group, key: string): int = usage[lib][group]{key}.getInt
let sk = "scikit-learn"
let sp = "SciPy"
proc both(group, key: string): int = count(sk, group, key) + count(sp, group, key)

let beside = "beside another operator, no parentheses"
let chain = "in a chain of @ only"
let atAll = both("binary", "@")
let atBeside = both("matmul", beside)
let atChain = both("matmul", chain)
let subscripts = both("brackets", "subscripts")

# the formulas: NumPy's text from formulas.json, narry's from the source file
type Formula = object
  name, title, source, link, arguments, numpy, nim, detour, waits: string

proc nimText(name: string): (string, string) =
  ## The lines of a formula in formulas/formulas.nim, without its `proc` line, and its
  ## `# detour:` line if it has one.
  let lines = nimSource.splitLines
  var body: seq[string]
  var detour = ""
  var inside = false
  for line in lines:
    if line == "# formula: " & name: inside = true
    elif inside and line.startsWith("# detour: "): detour = line["# detour: ".len .. ^1]
    elif inside and line.startsWith("proc "): discard
    elif inside and line.strip.len == 0: break
    elif inside: body.add line.strip(leading = false).dedent
  (body.mapIt(it.strip(trailing = true)).join("\n").dedent, detour)

var all: seq[Formula]
for f in about["formulas"]:
  var x = Formula(name: f["name"].getStr, title: f["title"].getStr, source: f["source"].getStr,
                  link: f["link"].getStr, arguments: f["arguments"].getStr, numpy: f["numpy"].getStr)
  (x.nim, x.detour) = nimText(x.name)
  for entry in notYet:
    if entry[0] == x.name: x.waits = entry[1]
  doAssert x.nim.len > 0 or x.waits.len > 0, x.name & " is neither written nor listed in notYet"
  all.add x
let written = all.filterIt(it.waits.len == 0)
let asIs = written.filterIt(it.detour.len == 0)
let detours = written.filterIt(it.detour.len > 0)
let waiting = all.filterIt(it.waits.len > 0)
proc byName(name: string): Formula =
  for f in all:
    if f.name == name: return f
  raiseAssert "no formula " & name

# the comparison with NumPy, run when the page is built: every backend, as the test does
var sameBits, within, compared = 0
block:
  let file = parseReference(formulaCases)
  for c in file.cases:
    if not written.anyIt(it.name == c.label): continue  # a formula added after this post
    var worst = 0.0
    var known = false
    for backend in Backend:
      if writes(c.label) and not has(backend, capIndexed): continue
      var ok = true
      var arguments: seq[Array]
      for a in c.args:
        var v = emptyValues(dtypeNamed(a.arr.dtype, ok), a.arr.shape)
        v.f = a.arr.f; v.i = a.arr.i; v.u = a.arr.u
        arguments.add asarray(v, backend)
      let got = compute(c.label, arguments, known)
      if known:
        let v = values(got)
        let verdict = compare(c, RefArray(dtype: name(v.dtype), shape: v.shape, f: v.f, i: v.i, u: v.u))
        doAssert verdict.ok, c.label
        worst = max(worst, verdict.maxUlp)
    if known:
      inc compared
      if worst == 0.0: inc sameBits else: inc within
doAssert compared == written.len

proc pair(f: Formula): string =
  ## A formula as Markdown: where it is from, NumPy's lines, then narry's or what it waits for.
  let origin = if f.link.len > 0: &"[{f.source}]({f.link})" else: f.source
  result = &"**{f.title}** ({origin})\n\nNumPy:\n\n```python\n{f.numpy}\n```\n\n"
  if f.waits.len > 0: result.add &"Not in narry yet: it waits for {f.waits}.\n"
  else:
    result.add &"narry:\n\n```nim\n{f.nim}\n```\n"
    if f.detour.len > 0: result.add &"\nA detour: {f.detour}.\n"

nbText: &"""
## What we found

narry is an array library for Nim, with the functions of the Array API standard, which array
libraries in Python agree on, and with NumPy's values. Pietro, its author, decides how it is spelled;
"we" in this post is the AI agents that build it with him, one step of work at a time. While one of them
was building the operators and the brackets, this step looked at how others write them. It has three parts: a
comparison of spellings, made by reading each library's source and documents; a count of what
scikit-learn and SciPy write, made by a Python script, `usage.py`; and {all.len} formulas, computed by NumPy and by narry and
compared. A numbered decision, such as 0029, is a [record](../../decisions/) of a choice about narry, with its reasons.

Before answering a question about how narry spells its operators, Pietro asked one of his
own: had we looked at how Arraymancer, the other Nim libraries, and libraries in Python and
other languages write the same things, and collected formulas to try them on? We had not. The
earlier research posts compare designs; this one compares what a user types, and then types it.

- **There are two traditions for `*`, and narry is not in the one Nim's libraries chose.**
  In MATLAB, Julia, Arraymancer, neo and manu, `*` between two matrices is the matrix product
  and item by item needs a mark (`.*`, `*.`, `|*|`). In NumPy, the Array API standard, R and
  Rust's ndarray, `*` is item by item and the matrix product has a spelling of its own (`@`,
  `%*%`, `.dot`). The standard is narry's reference, so `*` is item by item here. A Nim user
  who knows Arraymancer will have to learn that; a Python user will not.
- **A quarter of the real uses of `@` stand beside another operator.** scikit-learn and SciPy
  write `@` {atAll} times; {atBeside} of them have another operator next to them without
  parentheses, and {atChain} more are chains of `@` alone, `a @ b @ c`. In Nim, `@` between two values is
  weaker than `+`, so `x @ w + b` would mean `x @ (w + b)`. Decision 0029, on
  the operators, first proposed to keep `@` and to make the compiler refuse it beside another
  operator without parentheses: the {atBeside} uses beside a different operator
  ({pct(atBeside, atAll)}) would have needed parentheses added when typed in narry, and so would the chains at first.
- **Nim can give the matrix product Python's strength, under another character.** An operator
  is as strong as its first character: one that starts with `*` or `%` is as strong as `*`,
  and so are twenty Unicode operators that Nim's manual lists. With the survey and the counts
  in front of him, **Pietro chose `∙`**, the dot of a dot product: `x ∙ w + b` means
  `(x ∙ w) + b` on Nim 2, on Nimony (Nim's next compiler) and in JavaScript (which Nim 2 can also
  write), and `∙` is defined as a plain procedure. On a plain keyboard it
  is `x.matmul(w)`. `@` is gone from narry.
- **The transpose is written more often than `@`.** `.T` appears
  {both("names", ".T")} times in the two libraries, `@` {atAll}. narry had only the
  standard's long name, `matrixTranspose(x)`, when the formulas below were first typed, and
  that was the most common reason why a formula could not be typed as in NumPy. *Operators and brackets*, the step of the work that was
  building narry's operators at the time, added `x.T` on this finding.
- **The brackets agree with Nim's libraries.** Arraymancer, neo and manu all use `..` with its
  end included and `^1` for the last item; `_` for a whole axis and a bar for a step are
  Arraymancer's. Decisions 0026 and 0027 follow them. For a Python user that is a real
  change: of {thousands(subscripts)} subscripts in the two libraries,
  {thousands(both("between_brackets", "a slice with a bound"))} have a slice with a bound or a
  step, and a bound at the end shifts by one (`a[0:2]` is `a[0 .. 1]`), and
  {thousands(both("between_brackets", "an index counted from the end, `-1`") + both("between_brackets", "a slice bound counted from the end, `:-1`"))}
  count from the end with a negative number.
- **One element as an array with no axes is what the standard says.** "The result must be a
  zero-dimensional array". NumPy, which returns a number of its own, is the exception. The
  other libraries that return the number itself can, because they know the element type when compiling, so the compiler
  knows the type of `a[1, 2]`. narry learns the element type only when the program runs.
- **{written.len} of {all.len} real formulas run, with NumPy's values**: {sameBits} to the
  last bit and {within} within four units in the last place on Nim 2; on Nimony and in JavaScript two more are one unit away.
  They run on both of narry's backends (the CPU one, which computes at once, and the tape, which
  records the operations and runs them when the numbers are read), except the two that write into an array: the
  tape could not record a write yet. {asIs.len} are typed almost as in NumPy, {detours.len} take a detour
  (another way to compute the same thing), {waiting.len} wait for something narry lacks. They are a file in the repository, for the
  user guide to reuse, and for the later phase of the work that writes whole programs with narry.
"""

nbNote(&"""
Checked: every cell of the comparison against the library's own source or documents, at the
commits in the table below; the counts with Python's parser on the two libraries' source; the
formulas against NumPy {about["numpy"].getStr} when this page was built. Not read: MATLAB's own
documents (what is said of it comes from Arraymancer's and PEP 465's comparisons) and PyTorch
beyond one page.
""", nkDone, "What was checked")

# ------------------------------------------------------------------------------- the libraries
nbText: """
## The libraries read

Three from Nim, because a Nim user comes with their habits; NumPy and the standard, because
they are the reference; and three where the choice differs in a way that teaches something:
Julia, where arrays and their operators are part of the language; R, older than all of them;
and Rust's ndarray, the closest relative of a library in a compiled language.
"""

block:
  var table = "| library | what it is | read at |\n|---|---|---|\n"
  for l in surface["libraries"]:
    table.add &"""| [{l["name"].getStr}]({l["link"].getStr}) | {l["what"].getStr} | `{l["at"].getStr}` |""" & "\n"
  nbText: table

nbText: """
A fourth Nim library, [numericalnim](https://github.com/SciNim/numericalnim), has a `Vector`
for its integrators with the same habits as the others: `*` between two vectors is their dot
product, `*.` multiplies item by item, and `@` turns a vector into a `seq`, as it turns an
array into a `seq` everywhere in Nim.
"""

proc thing(key: string) =
  ## The table of one thing: a row per library.
  for t in surface["things"]:
    if t["key"].getStr != key: continue
    var table = &"""**{t["title"].getStr}.** {t["question"].getStr}""" & "\n\n| library | written | |\n|---|---|---|\n"
    for c in t["cells"]:
      let lib = c["library"].getStr
      let name = if lib == "narry": "**narry**" else: lib
      table.add &"""| {name} | {cell(c["code"].getStr)} | {c["note"].getStr} |""" & "\n"
    nbText: table

# ----------------------------------------------------------------------------------- operators
nbText: """
## Operators, side by side

### The product: two traditions
"""
thing "product"

nbText: """
Arraymancer says where it stands in a table of its own, *Linear algebra notation comparison*:
its row and Julia's and MATLAB's are the same. It is the tradition of linear algebra, where a
matrix is the thing and `A * B` is what a mathematician writes. The other tradition is that
of arrays of any number of axes, where most of the work is item by item: there, `*` between a
picture and a mask must multiply them, and the matrix product is one operation among many.

Python lived for twenty years with `dot(a, b)` before it got `@` in 2015. The proposal that
added it, PEP 465, is the best single source on the question: it counted how often each
operator was used in scikit-learn, as this post does below, and it made `@` exactly as strong
as `*`, grouped from the left. One of its reasons is that the operator for the matrix product
groups from the left in R, MATLAB, Julia, IDL and Gauss; the only exceptions it found are
Mathematica and APL.

### How strong an operator is

`x @ w + b` is a matrix product and then an addition, because `@` is stronger than `+`: it
takes its neighbours first. Python decides the strength of each operator one by one. Nim
decides it from the operator's **first character**, for every operator a library defines
(except one that ends as an assignment, `+=`, or as an arrow, `->`), and
`@` is in one of the weakest groups, below `+`, below `==`, below `and`. This runs on the
page: the operators are given to strings, so that each writes its own parentheses and we can
see how Nim grouped them.
"""

nbCode:
  proc show(a, op, b: string): string =
    "(" & a & " " & op & " " & b & ")"
  proc `@`(a, b: string): string = show(a, "@", b)
  proc `+`(a, b: string): string = show(a, "+", b)
  proc `*@`(a, b: string): string = show(a, "*@", b)
  proc `%*%`(a, b: string): string = show(a, "%*%", b)
  proc `∙`(a, b: string): string = show(a, "∙", b)
  # Nim adds first: not what the formula means
  echo "x" @ "w" + "b"
  # an operator that starts with `*` is as strong as `*`
  echo "x" *@ "w" + "b"
  # one that starts with `%` too, and this is R's spelling
  echo "x" %*% "w" + "b"
  # a Unicode operator from the manual's list of those as strong as `*`
  echo "x" ∙ "w" + "b"
  echo "b" + "x" ∙ "w"
  # a chain groups from the left, as in Python
  echo "a" ∙ "b" ∙ "c"

nbText: """
### What Nim offers instead of `@`

Three ways to get Python's strength, all tried on Nim 2.4, on Nimony (at the commit narry is
tested with) and on JavaScript, with operators that print their own grouping as above:

| spelling | what it is | what speaks against it |
|---|---|---|
| `*@`, `%*%` | ASCII, as strong as `*` because of the first character | `*@` is nobody's; `%*%` is R's alone |
| `**`, `*.` | the same | taken: Python's power, Arraymancer's item by item product |
| `∙` | the dot of a dot product, `A·B` | not on a keyboard; `·`, `⋅` (Julia's) and `•` look like it and do not compile |
| `∘` | composition | right for matrices, odd between two vectors |
| `×` | "times", or the cross product | reads as the letter x, and as a cross product to a physicist |
| `⊗` | the tensor product | another operation: see below |
| `⊙` | often the item by item product | the opposite of what is wanted |
| `x.matmul(w)` | a call | longer; needs no rule at all |

The Unicode ones come from Nim's manual, section *Unicode Operators*: twenty characters are
"parsed as operators" with "the same priority as `*`" (`∙ ∘ × ★ ☆ ⊗ ⊘ ⊙ ⊛ ⊠ ⊡ ∩ ∧ ⊓ ⟑ ⟇ ⩓ ⩔ ■ □`)
and eight with that of `+` (`± ⊕ ⊖ ⊞ ⊟ ∪ ∨ ⊔`). They combine with ASCII symbols, and "no Unicode
normalization step is performed": only these exact characters count.

### How special the matrix product is

Pietro asked whether it is only for matrices, or a product of any two arrays whose axes fit,
which a tensor product sign would suit. The standard's `matmul` is for matrices, read
generously. Two vectors give their inner product. A matrix with a vector, or with a matrix,
gives the usual product. With more axes, the last two are the matrix and all the others are a
stack: they broadcast, they are not multiplied together. The general operation is another
function of the standard, `tensordot(a, b, axes)`, where the caller says which axes to sum
over. And `⊗` in mathematics is neither: it sums over nothing, so two vectors of 3 and 4
items give a matrix of 3 by 4. A matrix product is that, followed by a sum over one pair of
axes. So `⊗` stays free, for a Kronecker product one day.
"""

nbNote("""
The step *Operators and brackets* (pull request 61) first kept `@` and made the trap
impossible: `x @ w + b` did not compile, with a message that showed the parentheses. After
Pietro's choice the product is `∙`, a plain procedure over `matmul` with no macro and no
plugin (the code that read the program's text to refuse `x @ w + b`: a macro on Nim 2, a plugin of the compiler on Nimony),
`x.matmul(w)` is the ASCII way, and `@` is not defined on arrays. The name is
`matmul`, the standard's, and not `dot`: NumPy's `dot` does something else from three axes up.
""", nkNim, "What narry does today")

nbText: """
### Division, powers, comparisons, in place
"""
thing "division"
nbText: """
There is a rule in this table: **each library that has a remainder keeps its own language's** (narry is the exception, as the end of this paragraph says). NumPy's
`%` rounds down because Python's does; Julia's `%`, Rust's `%` and Arraymancer's `mod` go
towards zero because their languages' do. narry's values are NumPy's, so its remainder
rounds down, and decision 0029 obeys the rule from the other side: Nim's words `div` and `mod`
are not given a meaning they do not have on Nim's own numbers, and the Python meaning comes
with the Python spelling, `//` and `%`. One thing a Nim user may trip on: in `std/rationals`, `1 // 2` makes
the fraction one half.
"""
nbText: """
Comparisons mostly follow the two traditions of the product. In Arraymancer, Julia and neo, where `*` is the
matrix product, `==` gives one answer for the two arrays, and the item-by-item comparison is dotted (`==.` in
Arraymancer, `.==` in Julia; neo has none). In NumPy, the standard and R, where `*` is item by
item, so is `==`. Rust's ndarray is the exception: its `*` is item by item, and its `==` gives one
answer. narry's `==` answers with an array of bools, as NumPy's.
"""
nbFold "The tables for a power, a comparison and an operator in place":
  thing "power"
  thing "compare"
  thing "inplace"

# ------------------------------------------------------------------------------ what code does
proc usageTable(group: string; keys: openArray[string]; head: string): string =
  result = &"| {head} | scikit-learn | SciPy |\n|---|---:|---:|\n"
  for k in keys:
    result.add &"| {k} | {thousands(count(sk, group, k))} | {thousands(count(sp, group, k))} |\n"

nbText: &"""
## What real code writes

A comparison of spellings says what is possible; it does not say what is common. So a script
read the source of scikit-learn and of SciPy with Python's own parser: every file outside the
tests that imports NumPy, {usage[sk]["files"].getInt} and {usage[sp]["files"].getInt} files.
It knows no types, so an operator between two plain numbers is counted like one between
arrays; what it counts is how numerical code is written.

### Operators
"""

nbText: usageTable("binary", ["*", "-", "+", "/", "**", "@", "//", "%"], "operator")

nbText: &"""
The matrix product is rare beside `*`, `-`, `+` and `/`. Floor division and the remainder are
rare too: in scikit-learn they are rarer than `@`, in SciPy a little more common. So whatever
narry decides for `//` and `%` will be typed seldom. The product is also
written in older ways. In the two libraries together, the transpose is written more often than any one of
them (in SciPy alone, `dot` is the more common):
"""

nbText: usageTable("names", [".T", "dot(...)", "safe_sparse_dot(...)", "vecdot(...)", "einsum(...)", "matmul(...)"], "spelling")

nbText: &"""
### `@` and its neighbours

For each `@`, the script looked at what stands next to it in the text.
"""

nbText: usageTable("matmul", ["alone, or already in parentheses", beside, "... of which beside -", "... of which beside +",
                              "... of which beside /", "... of which beside *", chain], "the product is")

block:
  var lines = "A few of them, as they are written:\n\n```python\n"
  for lib in [sk, sp]:
    for e in usage[lib]["examples"]["@ " & beside].getElems[0 .. 3]: lines.add e["code"].getStr & "\n"
  for e in usage[sk]["examples"]["@ " & chain].getElems[0 .. 1]: lines.add e["code"].getStr & "\n"
  lines.add "```\n"
  nbText: lines

nbText: &"""
Two things to read in them. `X @ coef_.T + intercept_` is the trap itself: with Nim's own
strength it would add first. And `U / xp.sqrt(S) @ V` shows why a rule is needed at all:
few people could say from memory how Python groups it (the division first, because `/` and
`@` are equally strong and group from the left).

### Changing in place
"""

nbText: usageTable("in_place", ["+=", "-=", "*=", "/=", "... onto a subscript"], "operator")

nbText: &"""
The last line counts `a[i] += x` and `a[rows, 0] -= m`: an in-place operator on what the
brackets give. It is common, and it matters for what `a[i]` should be: in narry the addition is
written into what the brackets give, so if that were a copy, the addition would be lost.

### Between the brackets
"""

nbText: usageTable("between_brackets", ["a whole axis, `:`", "a slice with a bound", "an index counted from the end, `-1`",
    "a slice bound counted from the end, `:-1`", "a step", "a negative step, `::-1`", "a new axis, `None`", "a new axis, `np.newaxis`",
    "an ellipsis, `...`", "a comparison (a mask), `a[a > 0]`"], &"of {thousands(subscripts)} subscripts, those with")

nbText: """
*A slice with a bound* counts every slice that is not a bare `:`, so one with only a step, `a[::2]`,
is in it. A subscript of a list or of a dict is counted too, so the totals are too large; but a whole
axis, a new axis, an ellipsis and a mask are things only an array takes, and each is written
hundreds of times. Masks are undercounted: only a comparison written between the brackets is
seen, not a mask kept in a variable.
"""

# ------------------------------------------------------------------------------------ brackets
nbText: """
## Brackets, side by side
"""
thing "element"
nbText: """
Apart from NumPy, every library that gives back the number itself has an array whose element type is known when
the program is compiled: `Tensor[float]`, `Matrix[A]`, `Array2<f64>`. narry's dtype is a
value read when the program runs (decision 0011), so `a[1, 2]` cannot have the type `float`;
it can be an array with no axes, or a `Scalar`, narry's type for one number together with its dtype,
which narry's function `item` gives. The standard, written for libraries in the
same position, chose the array for the brackets, and so did PyTorch, whose documents show `t[0][0]` printing
as `tensor(3.14)` and list basic indexing among the operations that return a view.
"""
thing "range"
thing "end"
nbText: """
R is the warning in this table: there, `a[-1]` is everything *but* the first item. A negative
index is a convention of Python's, not a fact about arrays, and each language has its own way
to say "from the end": a word in Julia, `^` in Nim.
"""
nbText: """
The rest of what goes between brackets differs in spelling, and some libraries lack a step or a mask. narry's spellings are Arraymancer's: `_` for a whole axis, a bar for a step. The tables also show one thing that narry
does not have yet: a mask between the brackets.
"""
nbFold "The tables for a whole axis, a step, a mask, a new axis and a transpose":
  thing "whole"
  thing "step"
  thing "mask"
  thing "newaxis"
  thing "transpose"

# ------------------------------------------------------------------------------------ formulas
nbText: &"""
## The formulas

Spellings are judged in use. So here are {all.len} formulas a user of SciPy or scikit-learn
types sooner or later: the lines of scikit-learn and SciPy they come from, or the textbook
form. We picked them, so {written.len} of {all.len} says what narry lacks, and not how large a part of real code it can run. Each is a Python function in `tools/formulas.py`, which runs it on small inputs and
keeps NumPy's answer. The ones narry can compute are then written in narry, as it is on the branch of pull
request 61, in `formulas/formulas.nim`; and a test compares the two on both backends (on the CPU
one alone for the two that write into an array, which the tape could not do yet) and on Nim 2, Nimony and JavaScript. The comparison also ran on Nim 2 when this page was built: **{compared} formulas,
{sameBits} with NumPy's bits, {within} within four units in the last place** (those have a
matrix product, an `exp` or a `log`, whose last digits the referee, narry's comparison with NumPy's
values, already allows to differ).
"""

block:
  var table = "| formula | in narry |\n|---|---|\n"
  for f in all:
    let state = if f.waits.len > 0: "waits for " & f.waits elif f.detour.len > 0: "runs, with a detour" else: "runs"
    table.add &"| {f.title} | {state} |\n"
  nbText: table

nbText: """
As an example of an input: `linear-predictor`, the first formula below, gets an `X` of 6 by 3, a `w` of 3 numbers and a `b` of 0.25, all in `float64`,
and gives 6 numbers. The inputs and answers of every formula are in `reference/formulas.nim`.

### Typed almost as in NumPy

In each pair the first block is Python with NumPy and the second is Nim with narry.
The first line of a logistic regression, its loss, a softmax, and four with brackets. The
differences are the ones the tables above announce: `∙` for `@`, `^1` and
`_`, a range that includes its end.
"""
for name in ["linear-predictor", "log-loss", "softmax", "normalize-rows", "trapezoid", "moving-average", "reverse-and-last"]:
  nbText: pair(byName(name))

nbNote("""
`a[1:] - a[:-1]` becomes `a[1 .. ^1] - a[0 .. ^2]`. "All but the last" is where a Python
user must think: the last item is `^1`, the range includes its end, so the range stops at
`^2`. Here, writing `^1` by mistake is caught: the two sides then have
different lengths, and the subtraction fails. But in a formula where the shapes happen to
fit, it would be one item too many, silently. Arraymancer also lets a range start or end with
`_` (`a[_..^2]`); narry does not.
""", nkWarning, "The place to watch")

nbText: """
### With a detour

Here the formula can be computed, but not written as it is in NumPy. Each detour is something
small that narry lacks.
"""
for name in ["standardize", "distances-broadcast"]:
  nbText: pair(byName(name))

nbText: """
When these formulas were first typed there were more detours: the transpose had only its long
name, and `maximum(z, 0)` did not compile, because a function of two arrays did not take a
number. The step *Operators and brackets* added both when it heard, so `x.T` and
`maximum(z, 0)` are in the formulas now, and the test says they still compute NumPy's values.

### Where the strength of the product shows
"""
for name in ["logistic-gradient", "least-squares-step"]:
  nbText: pair(byName(name))

nbText: """
The second one is worth a second look. NumPy's line is `w - rate * 2 / len(y) * X.T @ (X @ w - y)`:
a row of `*` and `/` and then `@`. Python groups it from the left, so everything before the
`@` is one side of the product. When narry still had `@` and asked for parentheses around it, this line was
refused, rightly, and the parentheses that fixed it had to be found by thinking about how
Python groups, which is the thinking the formula's author did not have to do. With `∙` it is
NumPy's line with two changes, `∙` for `@` and `shape(y)[0]` for `len(y)`, and the test says it has NumPy's values.

### Not yet
"""
for f in waiting:
  nbText: pair(f)

nbFold &"The other {written.len - 7 - 4} formulas":
  for f in written:
    if f.name notin ["linear-predictor", "log-loss", "softmax", "normalize-rows", "trapezoid", "moving-average",
                     "reverse-and-last", "logistic-gradient", "least-squares-step", "standardize", "distances-broadcast"]:
      nbText: pair(f)

block:
  var needs: CountTable[string]
  for f in detours: needs.inc f.detour
  needs.sort()
  var table = "| a detour | formulas |\n|---|---:|\n"
  for k, n in needs: table.add &"| {k} | {n} |\n"
  nbText: "What the detours are, counted over the formulas that take one:\n\n" & table

# ----------------------------------------------------------------------------------- decisions
nbText: &"""
## What this says about the decisions

### Brackets as Nim writes them (0026) and `_` for a whole axis (0027)

Both are confirmed by the survey. Every Nim library read uses `..` with its end included and
`^1`; `_` and the bar for a step are Arraymancer's own, so a Nim user finds what they know.
Pietro decided 0026 knowing that a Python user must relearn the range, and the counts say how
often: a slice with a bound or a step is in about one subscript in seven. Nothing to change in the
decisions. What follows for the work: the user guide needs the table of translations early,
and the formulas above are its examples.

### The operators (0029)

**`//` and `%` as Python, no `div` and no `mod`.** Confirmed: every other library here that has a
remainder gives its language's remainder under its language's spelling, and the operators are rare.

**One element through the brackets is a view with no axes.** Confirmed. The standard asks for an
array with no axes, and leaves open whether it shares the numbers; PyTorch gives a view. The libraries
that return the number itself, apart from NumPy, can because they know the element
type when compiling. And the alternative, a copy, would break `a[i] += x`, which the two libraries
write {both("in_place", "... onto a subscript")} times.

**The matrix product.** The record first proposed `@`, refused beside another operator. The
facts cut both ways. For it: `@` is what a Python user types, the standard's own spelling,
and the refusal made a wrong formula impossible rather than unlikely. Against it:
{pct(atBeside, atAll)} of real uses would have changed when typed, sometimes with thought (the
least squares step above); no Nim library spells the product this way; and in Nim `@` is the
mark that turns an array into a `seq`.
"""

nbNote(&"""
The research put three things in front of you: the matrix product (keep `@` with its
parentheses, allow chains such as `a @ b @ c` without them, add a spelling as strong as `*`, or
follow Nim's libraries and give it `*` itself), a short transpose `x.T`, and a number where a function takes two arrays. The step
*Operators and brackets* built `x.T`, and let such a function take a number, without waiting for an answer.

**Pietro's answer** (24 December 2026). On the product: "The product operator is the crux",
"I am tempted to keep * for the elementwise operation but neither @ nor *@ convince me (the @
has special meaning in Nim for sequences)", and he asked what Nim's Unicode operators offer,
with an ASCII fallback "or just fall back to method calling". Given the table above, he chose
**`∙` with `matmul` as ASCII**: `x ∙ w + b` groups as in Python, `a.matmul(b)` is the ASCII
way, `@` is removed. It is carried out in
[pull request 61](https://github.com/pietroppeter/narry/pull/61) and recorded in decision
0029; the formulas of this post are typed with it.
""", nkQuestion, "For Pietro: what the research would change in 0029")

nbText: &"""
## What this changes for narry

- **A collection of formulas that runs.** `formulas/formulas.nim` (narry),
  `tools/formulas.py` and `formulas/formulas.json` (NumPy), `reference/formulas.nim` (the
  values), `tests/test_formulas.nim` (the comparison, on Nim 2, Nimony and JavaScript). The user guide
  can show them and the later phase of whole programs can start from them; a formula that changes its spelling
  because of a decision changes there, and the test says whether it still computes NumPy's
  values.
- **A list of what formulas wait for**, now a step on the roadmap (`formula-gaps`): a
  power, a standard deviation, `argmax` and `argmin`, writing through a mask, a range that
  starts or ends with `_`. Three more that we found missing are not on the list, because the step *Operators and brackets* built them the same day: the
  short transpose, a number as an argument of `maximum` and `minimum`, and `asarray` of one
  number.
  A linear solve and a median wait for later phases.
- **The matrix product is `∙`**, decided by Pietro on these findings, with `matmul` as a call
  for a plain keyboard. We also told the agent that was building the operators, and writing decision 0029, that the standard's own text supports one
  element as an array.
- **A habit.** Before a record about the public interface is proposed, read how the libraries
  a user comes from spell the same thing, and type real formulas with the proposal. This post was
  written while the operators were being built, and its findings changed them; it should have come before that step.

## Sources

- Arraymancer, by Mamy Ratsimbazafy and contributors: its operators and its bracket macro
  ([source](https://github.com/mratsim/Arraymancer/tree/544515d/src/arraymancer/tensor)), and
  its own [notation comparison](https://github.com/mratsim/Arraymancer/blob/544515d/docs/Linear%20algebra%20notation%20comparison.md).
- [neo](https://github.com/andreaferretti/neo/blob/6c6a81c/neo/dense.nim), by Andrea Ferretti;
  [manu](https://github.com/planetis-m/manu/blob/7da3cb3/manu/matrix.nim), by Antonis
  Geralis; [numericalnim](https://github.com/SciNim/numericalnim/blob/5156285/src/numericalnim/utils.nim), by Hugo Granström and SciNim.
- Nim's manual, on [operator precedence](https://nim-lang.org/docs/manual.html#syntax-precedence).
- [PEP 465](https://github.com/python/peps/blob/d4e9da7/peps/pep-0465.rst), *A dedicated infix operator for matrix
  multiplication*, by Nathaniel J. Smith.
- The Array API standard 2025.12: [indexing](https://data-apis.org/array-api/2025.12/API_specification/indexing.html),
  the [array object](https://data-apis.org/array-api/2025.12/API_specification/array_object.html),
  [copies, views and mutation](https://data-apis.org/array-api/2025.12/design_topics/copies_views_and_mutation.html).
- NumPy's guide to [indexing](https://numpy.org/doc/stable/user/basics.indexing.html).
- PyTorch's page on [tensor views](https://docs.pytorch.org/docs/2.16/tensor_view.html).
- Julia's manual: [arrays](https://docs.julialang.org/en/v1/manual/arrays/) and
  [mathematical operations](https://docs.julialang.org/en/v1/manual/mathematical-operations/).
- The [R language definition](https://github.com/wch/r-source/blob/f9af50d/doc/manual/R-lang.texi), on operators and indexing.
- ndarray's [guide for NumPy users](https://github.com/rust-ndarray/ndarray/blob/53df84a/src/doc/ndarray_for_numpy_users/mod.rs), and its [operators](https://github.com/rust-ndarray/ndarray/blob/53df84a/src/impl_ops.rs).
- [scikit-learn](https://github.com/scikit-learn/scikit-learn/tree/{about["scikit_learn_commit"].getStr}) and
  [SciPy](https://github.com/scipy/scipy/tree/{about["scipy_commit"].getStr}), at the commits the formulas link to.
"""

nbSave
