## The two functions of tools/stage.nim that clean what is copied, as they were on 27 December 2026.
import std/strutils

proc withoutNarry*(text: string): string =
  ## The text without the lines between the marks, marks included.
  var inside = false
  for line in text.splitLines(keepEol = true):
    if ">>> only narry" in line:
      doAssert not inside, "a mark inside another: " & line
      inside = true
    elif "<<< only narry" in line:
      doAssert inside, "a mark that ends nothing: " & line
      inside = false
    elif not inside: result.add line
  doAssert not inside, "a mark `>>> only narry` without its end"

proc withoutPosts*(css: string): string =
  ## The rules without the groups made for one post: a group goes from its comment at the start of a line to the next one, or to the end of the text.
  var skipping = false
  for line in css.splitLines(keepEol = true):
    if line.startsWith("/* "): skipping = "the post " in line or "the posts " in line or "(the same post)" in line
    elif line.startsWith("\"\"\""): skipping = false
    if not skipping: result.add line

