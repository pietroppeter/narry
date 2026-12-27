## Internal: a program that builds narry's CPU backend as a static library with a C interface (decision 0003). It is in the package, so
## that a program that installed narry with nimble can have the library too:
##
##   nim r "$(nimble path narry)/narry/buildlibrary.nim"                  # libnarry.a and narry.h, in this folder
##   nim r "$(nimble path narry)/narry/buildlibrary.nim" --out:some/folder
##   nim r "$(nimble path narry)/narry/buildlibrary.nim" --debug          # quick to build, slow to run
##
## Then a program links it, on Nim or on Nimony, and compiles without the loops of the backend:
##
##   nim c -d:narryLibrary=$PWD/libnarry.a program.nim
##
## The library has a Nim runtime inside, and so has the program. So that the two never meet, the objects are
## joined into one, and every name in it is made private, apart from those that start with `narry_`. On Linux
## `ld -r` and `objcopy` do it, on macOS Apple's `ld` alone.
import std/[os, osproc, strutils, times]

const here = currentSourcePath.parentDir

# On Windows gcc reads a variable of another file through a pointer in a piece of its own, `.refptr.<name>`, and the linker keeps one piece for each name. The
# program's Nim has the same names, so the library's pieces were thrown away, and it read an address where none was. In the small model there are none.
const onWindows = (if defined(windows): "--passC:-mcmodel=small " else: "")

proc run(command: string) =
  let (output, code) = execCmdEx(command)
  if code != 0: quit("ERROR " & command & "\n" & output)

proc q(path: string): string = quoteShell(path)

proc buildLibrary*(folder: string; debug = false) =
  ## Writes `libnarry.a` and `narry.h` into a folder.
  let began = epochTime()
  let cache = folder / "libnarry-objects"
  createDir folder
  removeDir cache
  # useMalloc: memory may be given back on another thread than asked for it, one that Nim did not start
  # noSignalHandler: what happens at a crash is the program's business, not the library's
  # U_FORTIFY_SOURCE: with it, some systems replace memcpy with a function that only their C library has
  run("nim c --hints:off --warnings:off --skipParentCfg:on --skipProjCfg:on --app:staticlib --noMain:on --nimMainPrefix:inside_narry_ " &
    "-d:useMalloc -d:noSignalHandler --mm:orc --threads:on --passC:-fPIC --passC:-U_FORTIFY_SOURCE " & (if debug: "" else: "-d:release ") & onWindows &
    "--nimcache:" & q(cache) & " --path:" & q(here.parentDir) & " -o:" & q(cache / "whole.a") & " " & q(here / "capi.nim"))
  let whole = cache / "narry.o"
  var objects = ""
  for file in walkFiles(cache / "*.o"): objects.add " " & q(file)
  let library = folder / "libnarry.a"
  when defined(macosx):
    writeFile(cache / "names", "_narry_*\n")
    run("ld -r -exported_symbols_list " & q(cache / "names") & " -o " & q(whole) & objects)
  else:
    run("ld -r -o " & q(whole) & objects)
    run("objcopy --wildcard --keep-global-symbol=" & q("narry_*") & " " & q(whole))
  removeFile library
  run("ar rcs " & q(library) & " " & q(whole))
  copyFile(here / "narry.h", folder / "narry.h")
  removeDir cache
  echo library, ": ", formatFloat(getFileSize(library).float / 1e6, ffDecimal, 1), " MB in ", formatFloat(epochTime() - began, ffDecimal, 0), " s"

when isMainModule:
  import std/parseopt
  var folder = getCurrentDir()
  var debug = false
  for kind, key, val in getopt():
    if kind == cmdLongOption and key == "out": folder = absolutePath(val)
    elif kind == cmdLongOption and key == "debug": debug = true
    else: quit("usage: buildlibrary [--out:folder] [--debug]")
  buildLibrary(folder, debug)
