## The version is the package's. Nimony reads no file while it compiles, so the comparison is made on Nim.
import @NAME@
import std/assertions

assert @NAME@Version.len > 0
when not defined(nimony):
  import std/strutils
  const package = staticRead("../@NAME@.nimble")
  assert ("\"" & @NAME@Version & "\"") in package, "@NAME@.nimble and version.nim disagree"
