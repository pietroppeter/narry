## Python in a page, for a post that shows narry and a Python library side by side: `nbPython` runs its code when the page is built, in the page's
## own program, and shows it with what it printed. It is nimib's `nbPython`, in the colours of the site. Python runs through
## [nimpy](https://github.com/yglukhov/nimpy), so this module is imported only by a page that needs it; `tools/setup.sh` installs NumPy. A page whose Python
## imports narry calls `narryInPython()` first.
import std/[os, osproc, strutils]
import nimib
import nimpy, nimpy/py_lib
import blocks

const inPython = """
import contextlib, io
_names = {"__name__": "__main__"}
def run(code):
    printed = io.StringIO()
    with contextlib.redirect_stdout(printed):
        exec(code, _names)
    return printed.getvalue()
def value(code):
    return eval(code, _names)
"""

const whichPython = "import os, sys, sysconfig as s; print(os.path.join(s.get_config_var('LIBDIR'), s.get_config_var('INSTSONAME') or '')); print(os.pathsep.join(sys.path))"

var started: PyObject

proc python(): PyObject =
  ## The Python that `python3` starts, once, inside this program.
  if started.isNil:
    let (told, code) = execCmdEx("python3 -c " & quoteShell(whichPython))
    let lines = told.strip(leading = false).splitLines
    doAssert code == 0 and lines.len == 2, "a page runs Python, and python3 does not answer: " & told
    if fileExists(lines[0]): pyInitLibPath(lines[0])        # else nimpy looks for one
    putEnv("PYTHONPATH", lines[1])
    let builtins = pyBuiltinsModule()
    let names = pyDict()
    discard builtins.exec(inPython, names)
    started = names
  started

proc runPython*(code: string): string =
  ## What some Python prints. Its names stay for the next.
  let run = python()["run"]
  callObject(run, code).to(string)

proc narryInPython*() =
  ## Lets the page's Python `import narry`: this repository's, compiled when the page is built (about six seconds), not the one on PyPI.
  const repo = currentSourcePath().parentDir.parentDir
  let library = repo / "python/src/narry" / (when defined(macosx): "libnarry.dylib" else: "libnarry.so")
  let (told, code) = execCmdEx(quoteShellCommand(["nim", "c", "--app:lib", "--mm:arc", "--threads:on", "-d:useMalloc", "-d:noSignalHandler",
    "--hints:off", "--warnings:off", "--stackTrace:off", "--lineTrace:off", "--path:" & repo / "src",
    "--nimcache:" & repo / "build/pages-python", "-o:" & library, repo / "python/library/capi.nim"]))
  doAssert code == 0, "narry's library for Python does not compile:\n" & told
  discard runPython("import sys; sys.path.insert(0, " & escape(repo / "python/src") & ")")

proc pythonValue*(code: string): int =
  ## A whole number that Python computes.
  let value = python()["value"]
  callObject(value, code).to(int)

template nbPython*(tcode: string) =
  ## Python that runs when the page is built, and what it printed. The names of one block are there in the next.
  let printed = runPython(tcode)
  nbText "```python\n" & tcode.strip & "\n```"
  if printed.len > 0: nbShown("", printed)
