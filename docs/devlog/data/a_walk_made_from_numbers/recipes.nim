## The recipe of recipe.json as a Nim value, read when the program is compiled: the page and the browser's program both use it.
import std/json
import walk

const text = staticRead("recipe.json")

proc theRecipe*(): Recipe =
  let r = parseJson(text)["recipe"]
  proc one(name: string): float = r[name].getFloat
  proc many(node: JsonNode): seq[float] =
    for v in node: result.add v.getFloat
  result = Recipe(gap: one("gap"), gapSpread: one("gapSpread"), loud: one("loud"), loudSpread: one("loudSpread"), shape: many(r["shape"]),
                  grain: one("grain"), air: one("air"), cracks: many(r["cracks"]), crack: one("crack"), crackSpread: one("crackSpread"), fade: one("fade"))
  for i in 0 .. 2: result.colours[i] = many(r["colours"][i])
