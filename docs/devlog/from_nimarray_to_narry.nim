## devlog: 26 Dec 2026 08:30 tool.9 | From nimarray to narry | The library has a new name. Where it comes from, how many things had to change, and the snowflake that was not itself afterwards.
## kind: tooling
import std/[json, strformat, strutils]
import nimib
import ../blocks
import data/what_does_a_plus_b_times_c_cost/chart
import data/a_snowflake_with_a_crank/still

nbInit
nb.usePost()
let counts = parseFile(docsDir / "devlog" / "data" / "from_nimarray_to_narry" / "counts.json")
func n(j: JsonNode): string = insertSep($j.getInt, ',')
proc areas(names: varargs[string]): float =
  for name in names: result += counts["areas"][name].getInt.float
proc kept(name: string): string = $counts["kept"][name].getInt
var keptAll = 0
for _, k in counts["kept"]: keptAll += k.getInt

nbText: &"""
**nimarray is now called narry.** Same library, same numbers, three letters fewer.
It is an array library for Nim that follows NumPy, and Pietro, whose project it is, chose the new name on 26 December 2026. This post says where the name comes from, what had to change with it, and how a program made the change. The program, `rename.py`, needs only Python and Git. The library has no part in the rename. It runs in two places on this page, the short example below and the two snow crystals further down, and both are computed when the page is built.

This is narry in Nim, under its new name: an array of three numbers, with 10 added to each.
"""

nbCode:
  import narry
  echo asarray([1, 2, 3]) + 10

nbText: &"""
- The old name was written **{n(counts["times"])} times**, in {n(counts["files"])} of the {n(counts["allFiles"])} files of the repository. A program changed them all, in seconds.
- The old name stays in {keptAll} places, on purpose. From the next release on, Nim's list of packages will not have it any more.
- One thing took the new name and was not itself afterwards: a snowflake, which a program of ours grows from the letters of a name. Other letters, another snowflake.

## Why narry

It is *n* and *array*, with one *a* lost on the way. The *n* is for Nim, or for as many dimensions as you like.

*Nary* is also an old word of English dialect, and it means [not one](https://www.merriam-webster.com/dictionary/nary). It comes from *ne'er a*, and people mostly say *nary a*: they came home with nary a scratch.
So the name is a motto too. With narry you write **nary a loop**, and the library brings **nary a dependency**.

And then there is the other Narry. Fans of the band **One Direction** join the names of its members in pairs, and [Narry](https://fanlore.org/wiki/Narry) is Niall and Harry. It fits better than it seems. An array may have as many
dimensions as you like, but in memory its numbers stand in a single row, one after the other. Every array has one direction. The secret is out.

Whoever searches the web for narry will meet the band first, and we wish them a good time. Add *nim* to the search to find us.

It had rivals, all free among Nim's packages on 26 December 2026:

| Name | For it | Against it |
| --- | --- | --- |
| **narry** | the motto | the band |
| nary | the real word, and *n-ary* in mathematics | a common word is hard to search for |
| nray | an X-ray in n dimensions | says little about arrays |
| snarray | snow and array, for our ❄️ | sounds like a sneeze |
| inarray | what a telephone hears when you say nimarray | that is the only reason |

## How many things changed

"""

nbSvg(barChart(@[
  Bar(name: "posts of this devlog", value: areas("docs/devlog"), colour: 1),
  Bar(name: "the library, src/", value: areas("src"), colour: 2),
  Bar(name: "data of the living pages", value: areas("docs/data"), colour: 1),
  Bar(name: "tests", value: areas("tests"), colour: 2),
  Bar(name: "NumPy's values", value: areas("reference/values"), colour: 2),
  Bar(name: "tools", value: areas("tools"), colour: 2)],
  "times", "Bar chart: how many times the old name was written, in six parts of the repository"),
  "How many times the old name was written, in the six parts that had most of it. We wrote about the library far more often than the library wrote about itself. The living pages are the ones we keep up to date, such as the roadmap. NumPy's values are the answers of NumPy that our tests compare with.")

nbText: &"""
| What | How many |
| --- | --- |
| times the name was written | {n(counts["times"])} |
| lines changed | {n(counts["lines"])} |
| files changed | {n(counts["files"])} |
| files that got a new name themselves, or whose folder did | {n(counts["moved"])} |
| links to the repository or the site | {n(counts["links"])} |
| different words with the name inside | {n(counts["words"])} |

The last row is the surprise. A name does not stay a name: it becomes `import narry/draw`, `-d:narryStop`, `narry_backends`, `libnarry.a`, `NARRY_ABI`, and a function in C, such as `narry_copy`, for each thing a backend can do (a backend is the part of narry that holds the numbers and computes).
One file even got shorter. `narry.h`, the header for programs in C, has a numbered code for each dtype and each operation. A program writes them, as many on a line as fit, and three letters fewer in each code save two lines.

For a program that uses the library the change is one word, wherever it stands. There is no module with the old name that hands on to the new one: version 0.1 has not been announced and few people have installed it, and a second name would be with us for years.
**An old switch is the one to watch**: `-d:nimarrayStop` is not an error, it is simply no longer read. (A switch is an option given to the compiler. With this one, now `-d:narryStop`, a call that fails stops the program instead of raising an error.)

## What happens to nimarray

**It leaves Nim's list of packages**, where Nim's package manager, nimble, looks up a name. At the next release, the first one called narry, the entry *nimarray* becomes *narry*, and `nimble install narry` works. Until then narry is installed from its repository, as the [user guide](../../guide/) says.
We leave no alias behind. The name nimarray had a short life, nobody depends on it, and whoever has a use for it can take it. Version 0.1 stays in the repository, at its tag.

In our own pages nothing is called nimarray any more, whatever its date: not the decision records, not the posts, not the titles of the threads that built it (a thread is a conversation with Claude that has a goal, such as a step of the roadmap). The old name stays only here:

| What | Times | Why |
| --- | --- | --- |
| patches | {kept("patches for an old commit")} | they fit a commit that says nimarray |
| the changelog up to 0.1.2 | {kept("releases")} | those releases are nimarray's |
| words about the rename, links to an old commit | {kept("words about the rename, and links to an old commit")} | they would be wrong with the new name |

And on this page, of course, which cannot tell the story without it.

## The snowflake that changed with its name

In [Growing a snowflake on a Playdate](../a-snowflake-with-a-crank/) every name grows a crystal of its own, because the letters of the name choose the weather around it: how much water the air holds, and how much more the ice gets in each step. The program computes each step of the growth with narry's arrays. The first name it offers is the library's.
A name becomes weather in two steps: its letters are turned into one number, and that number is the seed of the random numbers that draw the weather.
We renamed it like everything else, and another flake fell. Here is the one that post had until today, and the one it has now:
"""

nbSvg(still(grownTo("nimarray", 4000)), "The crystal of *nimarray*, in its last appearance.")
nbSvg(still(grownTo("narry", 4000)), "The crystal of *narry*. Same rules, other weather.")

nbText: """
It is the only place where the rename changed a result that narry computes. For the old crystal we had two sets of numbers. We had written the same model with NumPy, to check that both grow the same crystal. And in [How small can narry get?](../how-small-can-narry-get/) we had counted its cost on the processor of a small device, emulated by a program. Both were now for the wrong crystal, so we ran both again with the new name.
The flake of narry reaches the edge in 510 steps, where nimarray's took 650. A shorter name is not the reason, but we like to think so.
"""

nbHowMade """
Both are grown when this page is built, by the code of [Growing a snowflake on a Playdate](../a-snowflake-with-a-crank/): the letters of the name choose the weather, and `grow` is repeated until the crystal reaches the edge.
The model is Clifford A. Reiter's, *A Local Cellular Model for Snow Crystal Growth*, 2005.
""" & codeOf("../a_snowflake_with_a_crank/crystal.nim", "weatherOf", "grow") & codeOf("../a_snowflake_with_a_crank/still.nim", "grownTo")

nbText: """
## A rename that can be run twice

Several threads work on this library at once, and a change to nine hundred files collides with all of them. So the rename is not an edit but a program, `rename.py`, in the fold at the end of this page.
It goes through every text file of the repository and writes the new name in place of the old one, in the text and in the names of files and folders, whether it is spelled `nimarray`, `Nimarray` or `NIMARRAY`. Two short lists say what it leaves alone: files that it does not open, such as patches, and phrases that need the old name, such as *narry was nimarray*.
When others move `main` forward, it runs again on the newer one.

It did run twice for good. The first time it left history alone: decision records, titles of threads, the addresses of three posts. Then we read the result. An old record that says nimarray, beside a page that says narry, is only
harder to read for somebody who knows only the new name. So the program lost most of its exceptions, all but the ones in the table above, and ran again. The counts on this page are of the whole change.

A branch that began before the rename has the opposite problem: to git, about half of the files changed under it. Git merges two versions by comparing each with the commit where they parted. So `rename.py --sync main` first renames that commit and the branch, and leaves `main`, which says narry already, as it is.
Only then does it let git compare the three:

"""
nbMermaid("""flowchart TD
  A[where the branch began] -->|rename| A2[the same, says narry]
  B[the branch] -->|rename| B2[the same, says narry]
  C[main, after the rename] --> M
  A2 --> M{merge}
  B2 --> M
  M --> D[the branch, on the new main]
""", "How a branch crosses the rename. After the first step the name is equal on every side, so git sees only what people really wrote.")

nbText: """
We tried it on the pull request that was open while this post was written: 18 files, 344 new lines. A plain merge stopped at conflicts in 6 files. This way there were none, and the same 344 lines arrived.
"""

nbText: """
## Old addresses

- **The repository** leads from its old address to the new one by itself: [GitHub redirects](https://docs.github.com/en/repositories/creating-and-managing-repositories/renaming-a-repository) links, clones and pushes,
  until somebody makes a new repository with the old name. We will not.
- **The site does not.** The same page of GitHub says that the address of a project's site is the exception, so a link to a page of the old site no longer works. Every page is at the new address,
  under the same path, except three posts that had the old name in their address. We could have put a page at each old address to lead readers on, and did not: the site had been there for three days, and nobody had announced it.

## What this changes for narry

- The name, in every place where it is typed ([decision 0113](../../decisions/#0113-nimarray-is-renamed-narry)).
- One name in everything we wrote, whatever its date. The few places that keep the old one are listed in the working rules for agents, `AGENTS.md`.
- At the next release, the entry *nimarray* in Nim's list of packages becomes *narry*.
- Some measurements take an older version of the library out of git, to time it beside the new one. Their programs now say `import narry`, which an older version does not have, so they have to be run from a checkout of their time.

## Sources

- [nary](https://www.merriam-webster.com/dictionary/nary), Merriam-Webster, for the word; and [Narry](https://fanlore.org/wiki/Narry), Fanlore, for the pair. Both were read through a search engine, not on their own pages.
- [Renaming a repository](https://docs.github.com/en/repositories/creating-and-managing-repositories/renaming-a-repository), GitHub's documentation.
- [Nim's list of packages](https://github.com/nim-lang/packages), for the names that are free.
"""

nbSave
