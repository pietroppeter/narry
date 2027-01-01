## Internal: writing a file, where there are files: on C, with Nim 2 and with Nimony. A web page has none.
import failing
include canfail

const canWriteFiles* = not defined(js)
  ## Whether a program can write a file.

when canWriteFiles:
  when defined(nimony):
    import std/syncio

  proc writeWhole*(path, bytes: string) {.canFail.} =
    ## Writes the bytes in the file, in place of what it held.
    var written = false
    try:
      writeFile(path, bytes)
      written = true
    except: discard
    if not written: fail("the file " & path & " could not be written")
