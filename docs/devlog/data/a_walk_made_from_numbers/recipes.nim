## The recipes of recipe.json and first_recipe.json as Nim values, read when the program is compiled: the page and the browser's program
## both use them.
import std/json
import walk
from first_walk as first import nil

const text = staticRead("recipe.json")
const firstText = staticRead("first_recipe.json")

proc many(node: JsonNode): seq[float] =
  for v in node: result.add v.getFloat

proc theRecipe*(): Recipe =
  let r = parseJson(text)["recipe"]
  proc one(name: string): float = r[name].getFloat
  result = Recipe(gap: one("gap"), gapSpread: one("gapSpread"), loud: one("loud"), loudSpread: one("loudSpread"), shape: many(r["shape"]),
                  grain: one("grain"), air: one("air"), cracks: many(r["cracks"]), crackLoud: many(r["crackLoud"]), crackSpread: one("crackSpread"),
                  knock: one("knock"), rise: one("rise"), fall: one("fall"), snaps: one("snaps"))
  for i in 0 .. 2: result.colours[i] = many(r["colours"][i])

proc theFirstRecipe*(): first.Recipe =
  let r = parseJson(firstText)["recipe"]
  proc one(name: string): float = r[name].getFloat
  result = first.Recipe(gap: one("gap"), gapSpread: one("gapSpread"), loud: one("loud"), loudSpread: one("loudSpread"), shape: many(r["shape"]),
                        grain: one("grain"), air: one("air"), cracks: many(r["cracks"]), crack: one("crack"), crackSpread: one("crackSpread"), fade: one("fade"))
  for i in 0 .. 2: result.colours[i] = many(r["colours"][i])
