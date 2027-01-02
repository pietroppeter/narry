## What the two halves of the search share: how a text is cut in words. `docs/search.nim` cuts the pages with it when the site is built, and
## `docs/search_app.nim` cuts what a reader types, in the page.
import std/strutils

func searchWords*(text: string): seq[string] =
  ## The words of a text, in small letters: `uniqueValues(x), 0.3.3` is `uniquevalues`, `x`, `0.3.3`. Letters that are not ASCII belong to words.
  var word = ""
  var skip = 0
  for i in 0 .. text.len:
    var c = if i < text.len: text[i] else: ' '
    if c == '\xE2': skip = 3        # the letter of three bytes that starts so is a dash, a quote, an arrow or a sign of mathematics
    elif c == '\xC2' or (c == '\xC3' and i + 1 < text.len and text[i + 1] == '\x97'): skip = 2        # a middle dot, a hard space, a ×
    if skip > 0: (dec skip; c = ' ')
    if c in {'a'..'z', 'A'..'Z', '0'..'9'} or c >= '\x80': word.add c.toLowerAscii
    elif c == '.' and word.len > 0 and i + 1 < text.len and text[i + 1].isDigit: word.add c   # 0.3.3, side.19
    elif word.len > 0:
      result.add word
      word = ""
