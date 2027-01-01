## devlog: 01 Jan 2027 13:00 prose.2 | Making 42 side quests say what they are about | Titles that did not say what an article shows, and openings where a detail or a story came before the point. What we changed before we announce narry, why an earlier check had not put this right, and how we look for it now.
## kind: prose
import std/[json, sequtils, strformat]
import nimib
import tabelline, tabelline/nimib
import ../blocks
from data/what_a_side_quest_is_about/plugin_before as before import nil
from data/what_a_side_quest_is_about/plugin_after as after import nil

let here = docsDir / "devlog" / "data" / "what_a_side_quest_is_about"
let titles = parseFile(here / "titles.json")["titles"].getElems.mapIt(it.getElems.mapIt(it.getStr))
let read = parseFile(here / "articles.json")
let articles = read["articles"].getElems
let others = read["others"]
let his = titles.countIt(it[3] == "pietro")
proc total(key: string): int =
  for a in articles: result += a[key].getInt

let test = parseFile(here / "opening_test.json")["answers"].getElems
proc isBack(a: JsonNode): bool = a["votes"].getElems.allIt(it.getInt < 2)
proc flagged(opening: string): int =
  ## How many articles have a reader whose answer both judges found wanting.
  test.filterIt(it["opening"].getStr == opening and it.isBack).mapIt(it["article"].getStr).deduplicate.len
proc said(article, opening: string, reader: int): string =
  test.filterIt(it["article"].getStr == article and it["opening"].getStr == opening)[reader]["shows"].getStr
let agreed = test.countIt(it["votes"][0] == it["votes"][1])

let answeredAll = if total("answered") == total("gaps"): "all of them" else: $total("answered") & " of them"

nbInit
nb.usePost()

nbText: &"""
narry is an array library for the programming language Nim. A [side quest](../../about-side-quests/) is an article beside the main work, which uses the library for something playful or tells a piece of history. There are 42, an easy way in for somebody who hears of narry for the first time. AI agents (Claude, the *we* of this post) wrote them. On 31 December 2026 and 1 January 2027 Pietro, whose project it is, went through their titles and pictures and some of the articles, before narry is announced on the forum of Nim.

## In short

- **{titles.len} of the 42 titles are new.** Some of the old ones were a play on words that only makes sense after the article.
- **The openings of {articles.len} articles were changed.** They began with something else than the point: a detail, a story, history, or a list of findings. In some, the line under the title gave the point, and the text after it turned to something else.
- **All {articles.len} had been through a check made for this**, one day before. An agent read the whole page and said whether it tells what it is for. Nobody asked what a reader knows after the first lines.
- **So we tried a new check: an agent reads the title and the opening alone.** On the old openings it sent back {flagged("old")} of {articles.len}, fewer than the 4 that we had asked of it, and none of the openings that were fine. So it gets no agent of its own: the one who reads the whole page now answers that question first.

## A title says what the article is about

Pietro read the titles in the list of the page [Side quests](../../side-quests/), as a visitor does. {his} of the {titles.len} new titles are his. Then he asked which others could be better. We offered ten new ones, and he took nine at once. The tenth, on a small town, needed more than a title, as the next section tells. Its new title is ours too, and he said yes to it.
"""

block:
  type Row = object
    before, now: string
  var rows: seq[Row]
  for t in titles: rows.add Row(before: t[1], now: t[2])
  let t = tabella(rows):
    tabHeader("The titles that changed")
    colsLabel {"before": "Before", "now": "Now"}
    optCssTheme()
  nbTable t

nbText: """
*Roots that fly* and *Name that tune* are nice once you know the article. In a list they do not tell a reader whether to open it. Most of the new titles name the thing that is made or found, and some also name what makes it special: *on a Playdate*, *without a loop*. The addresses of the articles are the old ones, so no link broke.

## The town: the story hid the point

[A 3D town made only with arrays](../a-town-of-arrays/) shows a small town in the snow that you turn with a finger. Pietro wrote about it:

> The article is all about this number that is just the seed but I do not think that is the point of the article. I like a lot the artifact but it is less clear to me the relevance to narry

The *number* is the seed of the random numbers: another seed gives another town. Any program that draws random numbers can have a seed, so it says nothing about narry. This is the line under the title, before and now:

> **Before:** A small town in the snow, built in your browser from one number. Seven trades make it, and each is a few lines of narry that somebody, somewhere, does for a living.
>
> **Now:** Hills, houses, paths, lamps and snow, and a finger that turns them all. There is no 3D engine behind this town: each thing you see is made by an operation that an array library has, and the article shows which one.

We had seen that the title was weak, and had offered *Building a snowy town from one number*. That one number is the seed again, which is not the point. The article dwelt on it, and on a story in which a surveyor, a builder, a lamplighter and others make the town. We had made the new title from that text.

Three things changed in the article:

- A table near the top says, for each thing you see, what narry does for it: the hills are a Fourier transform, the houses are turned by a matrix product, the lamps are a sum.
- A figure builds the town in seven steps, and under the picture of each step now stand the lines of narry that make what is new in it. When the page is built, these lines are compared with the program of the town, and the build fails if they are not in it.
- Most titles of the sections now name the operation. *The builder: one house, many times* is now *Houses: one matrix product turns them all*.

## Seven more with the same mistake

Pietro asked us to look for other articles with this mistake. We read the openings of the other 41 and found it in seven. In three, on the Game of Life, the Mandelbrot set and the snow globe, the opening is written again. *Why so many dimensions?* has a new paragraph before the old list of findings. The other three, on the sound of snow, the walk in the snow and snow crystals, keep their beginning, with what narry does added to it. So *How snow crystals grow* still opens with Kepler and his question, because he asked in 1611 why they have six corners, and the article promises four hundred years of answers. The rest of each article is nearly as it was. This is how *Game of Life on an array* began before, after the line under its title:

> **Before:** A side quest is a small piece of work beside the plan of the project, which is the roadmap. The roadmap calls this one playful: Conway's Game of Life in a few lines of narry, an array library for Nim, drawn on the page, on both compilers: Nim 2, and Nimony, the new one.
>
> **Now:** To play Conway's Game of Life, a program has to know how many of the eight cells around each cell are alive. The usual way is a loop over the cells. With an array library one sum does it for the whole board:

After *Now* comes the sum itself, in Nim. The table has the town and the seven:
"""

block:
  type Row = object
    article, stood, says: string
  var rows: seq[Row]
  for a in articles: rows.add Row(article: a["title"].getStr, stood: a["stood"].getStr, says: a["says"].getStr)
  let t = tabella(rows):
    tabHeader("What stood at the start, and what the opening says now")
    colsLabel {"article": "Article", "stood": "Before", "says": "Now"}
    optCssTheme()
  nbTable t

nbText: """
Later on 1 January Pietro found one more gap, in an article we had just corrected. [How snow crystals grow](../how-snow-crystals-grow/) explains four models, and the home page has a program that grows a crystal from any text you type. He could not tell whether that program uses one of the four models, nor how the text changes the crystal. It uses Reiter's model, with one change of ours: the weather changes while the crystal grows. The text becomes the seed of the random numbers that decide this weather. The article had not said so. It now has [a section about it](../how-snow-crystals-grow/#from-a-text-to-a-crystal), with a figure in which you can type a text.

## A picture can say the wrong thing too

[A Nimony plugin that knows arrays](../a-plugin-that-knows-arrays/) is about a program that works while the code is compiled by Nimony, the new compiler of Nim, and turns `a + b * c` on arrays from two loops into one. A drawing shows in which order the operations are done. This is how it was:
"""

nbSvg(before.walks(), "**The drawing before.** The number in a square says when that operation is done. In the drawings of arrays on this site, a number in a square is an item of the array.")

nbText: """
Pietro sent a picture of it and asked what it was meant to explain. On this site a square with a number in it is how an array is drawn, so the order looked like data. Now each square has the sign of its operation, and arrows show the order:
"""

nbSvg(after.walks(), "**The drawing now.** × multiplies two items, + adds the third. Follow the arrows: above, all the products and then all the sums; below, each product and then its sum.")

nbText: &"""
The page Side quests shows a second corrected picture, of [Healing a picture](../heal-a-picture/): the damaged picture is now above the healed one, so that you see what was healed. And each side quest on that page now shows its number, so that one can speak of it by number, as Pietro wanted.

## Why the earlier check did not put this right

By 31 December every article of this site but one had been rewritten to be clear (the post [Every post, rewritten to be clear](../every-post-clear-to-read/)). One part of that work was made for this kind of mistake. An agent who knew nothing of the work read each whole page and answered seven questions, the first of them *what is the page for?* and the third *what does the library do here?*

We had kept a count for the first four questions. The second asks what made the main picture, and the fourth what was made by this project and what comes from others. In these {articles.len} articles {total("gaps")} of the {4 * articles.len} answers were not on the page, or came later than the reader needed them. That is {total("gaps") / articles.len:.1f} for each article, and it was {others["gaps"].getInt / others["articles"].getInt:.1f} in the {others["articles"].getInt} other side quests that we have the count of. So these eight had a few more, but not so many that they stood out. The repair that followed gave {answeredAll}. The next day the point still did not come first. We see two reasons:

- **The agent had read the whole page before it answered.** It could say that an answer came too late, but not what the first lines alone tell. Somebody who has read four thousand words, and is asked for the point, finds it. A visitor decides after the first lines.
- **The repair added sentences, and did not take the wrong beginning away.** It added, for example, which machine, which language and where things are computed. These are answers to the questions, and in most of the articles they made the beginning longer. In the town, the seed and the seven trades stayed in front. The openings of 1 January are longer too, and nothing says that longer is better.

## A check that reads the title and the opening alone

In the check that we tried, a new agent gets only the title, the line under it, and the text before the first section that explains something. It answers four questions:

1. From the title alone: what do you expect to read?
2. From the opening: what is the one thing the article shows?
3. What does the library do in it? Name an operation.
4. Which sentence of the opening could go, and nothing would be lost?

Whoever wrote the article compares the answers with what they meant. If the second answer is a detail, the opening is written again, and the detail moves down or goes. Nothing is added to the opening before something is taken out.
"""

nbText: &"""
## Would it have found these eight?

We tried it on the same day. Four new agents read openings, two for each: the {articles.len} old ones, the {articles.len} new ones, and those of 8 other side quests, drawn by chance, that we had not changed. Nobody read two openings of one article, and nobody was told that some were old. Two more agents then judged the answers to the second question. They knew what each article is about, and not which opening an answer came from. An opening is *sent back* when both judges say, for at least one of its readers, that the answer is not the point, or only a part of it.

| openings | read | sent back |
|---|---|---|
| old | {articles.len} | {flagged("old")} |
| new | {articles.len} | {flagged("new")} |
| unchanged | 8 | {flagged("unchanged")} |

Before anybody read, we had written down that the check is worth an agent for each post if it sends back at least 4 of the 8 old openings. **It sent back {flagged("old")}, so by our own rule it is not.**

- **It found the town**, the article that Pietro had stopped at. A reader of the old opening said: "{said("a_town_of_arrays", "old", 0)}" That is the seed again. A reader of the new one said: "{said("a_town_of_arrays", "new", 0)}"
- **It found the snow globe**, where one of the two readers took the experiment with a full globe for the point, and not how the water is computed.
- **In the other six a reader found the point all the same**, behind the detail or the story. So their openings were less wrong than we had thought. A reader who has to look for the point still has more to do, but this test does not measure that.

The judges gave the same vote to {agreed} of the {test.len} answers. Each opening had only two readers, and an agent reads every line it gets, where a visitor may leave after the second. The check may therefore find less than a person would.

So we keep the question and save the agent: whoever reads the whole page answers first from the title and the opening alone, and only then reads on. Pietro said yes to this on the same day ([decision 0146](../../decisions/#0146-the-reader-of-the-whole-page-answers-first-from-the-opening)). We have not tried the question in this form.
"""

nbNote("""
- **Nobody from outside has judged the new titles and openings.** Pietro chose the titles. He had not yet said what he thinks of the seven other openings when this post was written.
- **The new check found few of the old openings**, and a person may find more or others. Only agents were asked.
- **We chose the seven articles ourselves**, and the agents who looked for the mistake are of the same kind as those who made it.
""", nkWarning, "What we do not know")

nbText: """
## What this changes for narry

- The skill [`fresh-reader`](https://github.com/pietroppeter/narry/blob/main/.claude/skills/fresh-reader/SKILL.md), the instructions for agents who read a new article, has the questions on the title and the opening. The agent who reads the whole page answers them first, before it opens the page, and then the seven questions on the whole. Another agent lists the sentences a reader cannot follow, as before.
- The [guidelines for side quests](../../about-side-quests/) have one more: the point comes before the story, and the line of narry stands beside what it makes.
- No function of the library changed.

## Sources

- The pull requests, with pictures before and after: [487](https://github.com/pietroppeter/narry/pull/487), [489](https://github.com/pietroppeter/narry/pull/489) and [494](https://github.com/pietroppeter/narry/pull/494) for titles, [490](https://github.com/pietroppeter/narry/pull/490) for pictures, [496](https://github.com/pietroppeter/narry/pull/496) for the town, [500](https://github.com/pietroppeter/narry/pull/500) for the seven openings, [505](https://github.com/pietroppeter/narry/pull/505) for the snow crystals.
- What Pietro decided, one entry each, is on the page [Human decisions](../../human-decisions/).
- `titles.json` and `articles.json`, and for the test `opening_test_rules.md` and `opening_test.json`, in the fold at the end of this page.
"""

nbSave
