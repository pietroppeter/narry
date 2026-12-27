## Writes steps.nim: how loud each pitch of a step in real snow is, cold and warm, from the two recordings of *What is the sound of snow?*
import std/[os, strformat, strutils]
import narry
import ../what_is_the_sound_of_snow/panels
const there = currentSourcePath().parentDir.parentDir / "what_is_the_sound_of_snow"
proc row(a: Array): string =
  for x in toFloats(a): result.add (if result.len > 0: ", " else: "") & &"{x:.1f}"
let c = clipsOf(readFile(there / "cold.wav"), readFile(there / "warm.wav"))
writeFile(currentSourcePath().parentDir / "steps.nim",
  "## The loudness of a step in snow, in decibels under its loudest band, for the 34 bands of snow.nim. Written by curves.nim.\nconst\n" &
  "  coldSteps* = [" & row(c.db[0]) & "]   ## at -20 degrees\n  warmSteps* = [" & row(c.db[1]) & "]   ## at 0 degrees\n")
