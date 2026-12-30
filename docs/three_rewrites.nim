## Three posts, before and after, docs/three-rewrites/index.html: a page to review, with the review open. Not part of the site.
import std/strutils
import nimib
import blocks

nbInit
nb.doc.filename = docsDir / "three-rewrites" / "index.html"
nb.usePage(section = "Review", title = "Three posts, before and after · narry", homeHref = "../",
           description = "The passages that changed most in three rewritten posts, with comments.")

const preview = "https://raw.githack.com/pietroppeter/narry/1a52fbef1c45dd8fef58cf958fc5252c2ce17813/docs/devlog/"
const live = "https://pietroppeter.github.io/narry/devlog/"

proc quoted(s: string): string =
  for line in s.strip.splitLines: result.add "> " & line & "\n"

template compare(title, old, now: string) =
  nbText: "### " & title & "\n\n**Before**\n\n" & quoted(old) & "\n**After**\n\n" & quoted(now)

template better(s: string) = nbNote s, nkDone, "Clearer now"
template same(s: string) = nbNote s, nkInfo, "Comment"
template worse(s: string) = nbNote s, nkWarning, "The old text is better here"
template unsure(s: string) = nbNote s, nkQuestion, "I am not sure"

nbTitle "", "Three posts, before and after", """
The passages that changed most in the three rewritten posts, the old text above the new, each with a comment by Claude. The new texts are not on the site yet.
"""

nbText: """
**How to use this page.** Press **Talk** in the bar at the bottom and say what you think while you scroll, or select a text and comment on it. At the end press **Export** and paste the text in the chat. You can name a passage by its number, such as *2.3*.

The colour of a comment says what I think of the change: *Clearer now*, *The old text is better here*, *I am not sure*, or a plain *Comment*.

This is a choice, not everything: 185 paragraphs, captions and table cells changed at least a little, and here are 19 passages. I looked for the largest changes, and for the ones that may be worse.
"""

nbText: "## Guess the digit you draw\n\n[The page now on the site](" & live & "guess-the-digit-you-draw/) · [the new page](" & preview & "guess-the-digit-you-draw/index.html?review)"

compare "Why the first version failed", """
scikit-learn comes with 1797 handwritten digits, in just this form. It is the obvious place to learn from, and a model does well there: it learns from 1200 of them and gets 96 of 100 of the others right.

Then we gave it digits drawn as you draw them, stroke by stroke. It got 58 of 100 right.
""", """
scikit-learn comes with 1797 handwritten digits. They are 8 by 8 pictures too, so they were the obvious choice. A model that learnt from 1200 of them got 96 of 100 of the others right.

Then the same kind of model learnt from all 1797, and we tested it on digits drawn stroke by stroke, like yours. They come from MNIST: Edwin de Jong turned its pictures back into pen strokes, each a list of points. We drew 8000 of these digits with the code that draws yours, and the model got 58 of 100 right.
"""
better """
"In just this form" pointed at an earlier section, and the old text did not say where the drawn digits came from. The new text says both. It also corrects a fact: the 96 and the 58 came from two models of the same kind, not from one. The price is a longer passage, and the drop from 96 to 58 is less sudden.
"""

compare "The two reasons that were left", """
One in five is still wrong. Those 1797 digits were written by only 13 people, in Istanbul, in the 1990s. Others write their 1 and their 7 in other ways. And our pen is not their scanner.
""", """
The other 20 were still wrong, and two differences were left. The 1797 digits were written by only 13 people, in Istanbul, in the 1990s, and other people may write their 1 and their 7 in other ways. Also, they were scanned from paper, while the page draws your strokes itself.
"""
better """
"Our pen is not their scanner" was an image that the reader had to work out. "May write" is weaker on purpose: nobody measured it.
"""

compare "What the model adds with products", """
**PolynomialFeatures** adds every product of two of them. Now the model can say *ink here and ink there*, not only *ink here*.
""", """
**PolynomialFeatures** adds every product of two of these numbers. So the model can use that two patterns appear together, and not only each one alone.
"""
worse """
The new text is more exact, because the products are of patterns and not of squares. But "can use that two patterns appear together" is clumsy, and the old picture was easy to remember. I would write: "So the model can react when two patterns appear together, and not only to each one alone."
"""

compare "How a drawing becomes numbers", """
There is no loop. The 1024 squares have shape `(1, 1024, 2)` and the lines `(n, 1, 2)`, so broadcasting compares every square with every line. `along` is how far along the line the nearest point is, from 0 to 1.
""", """
The 1024 squares have shape `(1, 1024, 2)` and the starts of the lines `(n, 1, 2)`, so broadcasting compares every square with every line. `way` goes from the start of a line to its end, and `along` says how far along it the nearest point is, from 0 to 1.
"""
worse """
The new text explains `way`, which the old one did not. But it lost "There is no loop", which was the point of the code for somebody who knows NumPy. I would put it back: "The code has no loop."
"""

compare "Can its doubts be trusted?", """
Its doubts can be trusted. When it says 9 in 10, it is right about 9 times in 10.
""", """
You can trust how sure it says it is. When it gives its guess a chance of about 9 in 10, the guess is right about 9 times in 10.
"""
same """
The old first sentence is shorter and easy to remember. The new one says what is meant literally. "It" is still the model, named two lines above.
"""

compare "A lesson at the end", """
**Test on data from somewhere else.** 96 of 100 at home was 58 abroad. This is now a guideline for side quests.
""", """
**Test a model on data from another source.** Two fits of the same kind of model got 96 of 100 right on digits from their own collection, and 58 on drawn ones. The guidelines for our side quests, playful projects such as this one, now ask for such a test.
"""
better """
You marked a sentence with the same "at home" and "abroad" as not clear in the milestone post.
"""

compare "Why not a logistic regression", """
**Nothing was missing.** The model, the correction and the drawing use only what narry has, and scikit-learn needed no change. A logistic regression would have been the first choice, but in scikit-learn 1.8, the one Pyodide has, it does not take other libraries' arrays yet.
""", """
**narry had every function that this needed**, for the model, the correction and the drawing, and scikit-learn needed no change. The idea for this page came from our logistic regression, a model that gives each square a weight for each digit, so it would have been the first choice. But Pyodide, the page's Python, has scikit-learn 1.8, where it does not take other libraries' arrays yet.
"""
unsure """
The old text gave no reason for "the first choice". The new one gives one, from the roadmap: this page was proposed by the post on logistic regression. That this was *the* reason is a guess of the agent that rewrote the post, and the text does not say so. I would take the reason out and keep what a logistic regression is.
"""

nbText: "## How fast is narry?\n\n[The page now on the site](" & live & "how-fast-is-narry/) · [the new page](" & preview & "how-fast-is-narry/index.html?review)"

compare "The first lines", """
**It was not born fast.** The same programs, on the library as it was on its second day, take 5.2 times as long as now on C, and 4.9 times in a browser.
""", """
**narry was slow at first.** Of the 10 programs that the library of its second day could run, the typical one took 5.2 times as long as now when compiled to C, and 4.9 times as long in a browser.
"""
same """
The new text is literal, and corrects a fact: only ten of the fourteen programs ran on the library of the second day. It is also heavier to read than the old one.
"""

compare "Kinds of operations", """
The columns say more than the rows. At ten numbers what counts is the price of a call, and a call in compiled Nim is cheaper than one from Python. At a thousand the loops count, and ours are close. At a million, in the cloud, NumPy's wide registers and years of care show: the typical operation of ours takes 1.4 times as long, and only 1.1 times when NumPy may not use them.
""", """
How narry compares with NumPy depends on the size of the array and on the kind of operation. On arrays of 10 numbers, the typical operation is faster in narry. Almost all the time is then the cost of calling the function, and a call in compiled Nim costs less than one from Python. On arrays of 1,000 numbers, most of the time is spent in the loops that do the arithmetic. There the typical operation takes narry 0.99 times as long as NumPy in the cloud, and 0.79 times on the Mac.

On arrays of 1,000,000 numbers, the result depends on the machine. In the cloud, the typical operation takes narry 1.4 times as long as NumPy. The difference comes mostly from the processor's wide registers, which hold eight numbers there, and NumPy has loops made for them. With those turned off, narry took 1.1 times as long as NumPy.
"""
better """
This is the passage that you ranked, and the version you liked best (A3) is the base of the new text. It is not word for word that version any more. Its first sentence said that the size matters more than the kind of operation, as the old text does, and the data of the post says otherwise. "Loops written by hand over many years" is gone too, because we have no source for it.
"""

compare "Two of the six steps", """
**Every loop over plain rows.** Check the whole walk once, before it starts, and then let the loop run over plain numbers with no question inside.

**A table times a vector.** A sum waits for itself. Take several rows together, each with its own sum.
""", """
**Every loop over plain rows.** This step rewrote the loops of the library. narry now checks once, before a loop starts, that every place it will visit is inside the array. Nothing is checked inside it.

**A table times a vector.** This product makes one sum for each row of the table. In a sum, each addition needs the result of the one before, so the processor waits. narry now computes the sums of several rows together, and works on one while another waits.
"""
better """
"The walk", "no question inside" and "a sum waits for itself" were clear only to whoever wrote those loops. The bold names stay, because they are the titles of other posts.
"""

compare "The ideas under the steps", """
**Do not make what nobody will keep.** Memory that is new costs more than the arithmetic done in it.

**Ask before the loop, not in it.** A check, a guess or a call for every number keeps the processor from taking several at once.

**Do not wait.** A sum that needs the sum before it leaves most of the processor idle.

**Use what is near.** Numbers in the first cache come many times sooner than numbers in memory.
""", """
**Make no array that will not be kept.** New memory costs more than the arithmetic done in it.

**Check before the loop, not inside it.** A check, a choice or a call for every number keeps the processor from computing several numbers at once.

**Give the processor something to do while it waits.** One long sum leaves most of it idle.

**Work on numbers that are already in the cache.** Reading them from the main memory takes many times longer.
"""
unsure """
The old lines in bold are slogans, and here they may do their work: they are rules to remember, and each has its explanation beside it. The new ones say more by themselves and are harder to remember. I would keep the new ones, but this one is a matter of taste.
"""

compare "On a GPU", """
The last column of the Mac's picture has all there is to know. A GPU likes one large piece of work, and dislikes being asked often:
""", """
A GPU is fast with one large piece of work. On the Mac:
"""
better """
A GPU does not like or dislike anything. The second half of the old sentence is now beside the example that shows it: "Asking the GPU many times takes longer than computing ten numbers each time."
"""

compare "Why the fastest run counts", """
**The passes differ.** For the typical program the slowest pass took 29% longer than the fastest, and for one in ten more than 74%. That is why a cell takes the fastest run of each side, and why a difference under a quarter is written *=*.
""", """
**Times vary.** In the cloud, over all the timings, the slowest of the 5 passes took 29% longer than the fastest in the middle case, and over 74% longer in one case of ten. A cell compares only the fastest runs, because the slower ones may have been held up by other people's work on the machine. Differences under a quarter may still be chance, so we write them *=*.
"""
unsure """
The numbers are right now: the 29% was over all the timings, not for the typical program. But no source says why the limit is a quarter. "May still be chance" is the rewriter's reading of the old "that is why".
"""

nbText: "## A memory checker, and the bytes a failure kept\n\n[The page now on the site](" & live & "a-memory-checker/) · [the new page](" & preview & "a-memory-checker/index.html?review)"

compare "How the post begins", """
Pietro found lengi, a new tool by Jan Mojzisek that looks for errors of memory in Nimony programs, and asked whether narry should be checked with it. It should.

**It found a leak in narry.** On Nim 2, an operation that a backend refuses kept 32 bytes, every time. It is fixed.
""", """
narry, our array library for Nim, had a memory leak on Nim 2: when an operation was refused, 32 bytes of memory were never given back. We found the leak with lengi, a new tool by Jan Mojzisek. It checks programs in Nim 2 and in Nimony, the new Nim compiler, and narry compiles with both. Pietro, narry's author, asked whether we should use it.

The leak is fixed. Its cause was one line, repeated in 19 procedures, and a test now checks that failures keep no memory.
"""
unsure """
The new text tells a stranger what narry, lengi and Nimony are, and begins with what happened. The old one is a better story: you found a tool, asked a question, and got a short answer. "It should." is lost.
"""

compare "Why the memory was lost", """
In one line, Nim 2 first asks for the memory of `Outer`, then calls `made` to fill it. When `made` raises, the procedure is left at once, and the new `Outer` has no name yet: nothing is there to give it back. In two lines, `made` comes first, and when it fails there is no `Outer` to lose.
""", """
In `inOneLine`, Nim 2 first reserves the memory for the new `Outer`, and then calls `made` to get the value of its field. When `made` raises the error, the program leaves `inOneLine` at once. The new `Outer` has not been assigned to any variable yet, so Nim 2 does not give its memory back.

In `inTwoLines`, `made` is called first. When it fails, no `Outer` has been made yet, so there is nothing to lose.
"""
better """
"Has no name yet: nothing is there to give it back" was a puzzle. The new text says which step comes first, and names the two procedures of the example.
"""

compare "Nineteen procedures", """
narry writes one procedure for each request to a backend, and 19 of them had the one line. This is one of them, before and after:
""", """
For each kind of request to a backend, such as an operation on two arrays, narry has one procedure. In 19 of these procedures, the call to the backend was inside a constructor. This is one of them, before the change. `Array`, the type of narry's arrays, is a `ref object`, as `Outer` is. Its field `bk` says which backend the array uses, here the CPU's, and `cpu` holds that backend's own array. `binaryOn` computes the operation `op` on the arrays `a` and `b`, and it is the call that can fail:
"""
unsure """
Every name in the code is explained now. It is also seven sentences in a row before two lines of code, the heaviest place of the three posts. A reader who has understood the small example may not need all of it.
"""

compare "What a leak does", """
A leak never gives a wrong number. The program grows, until the computer has no more to give.
""", """
A leak gives no wrong number, but the program uses more and more memory.
"""
worse """
Nothing was unclear in the old text, and it said how the story ends. The new one is flatter. I would write: "A leak gives no wrong number, but the program uses more and more memory, until there is none left."
"""

compare "Bugs on purpose", """
A tool that finds nothing may be a good sign, or a blind tool. So we changed one line of narry at a time, on Nim 2, and ran the same tests under each.
""", """
A tool that finds nothing may miss errors. So we put bugs into copies of narry, one small change at a time, on Nim 2, and ran three of narry's test files without a tool and under each one. For the fourth bug we ran a short program instead.
"""
same """
The second sentence is better, and is now correct: they were three test files, and for one bug a short program. The first lost something. I would write: "When a tool finds nothing, either there is nothing to find, or the tool misses errors."
"""

compare "The two older tools on Nimony", """
**On Nimony only lengi sees anything.** Nimony has an allocator of its own, and the other two cannot look inside it.
""", """
On Nimony, only lengi saw a write past the end of a piece of memory, an error that we put in to try the tools. The other two learn about pieces of memory only from calls to `malloc`, C's function to ask for memory, and a Nimony program does not call it for each piece. Nim 2 has a switch that makes it do so.
"""
better """
"Only lengi sees anything" said more than we tried, which was one error. "Cannot look inside it" is now a reason that can be checked. This is a lot of detail for the first lines of a post, though.
"""

nbText: """
## The corrected facts

In the chat I said about fifteen. Counted one by one they are more. Here are 20, and some of them were only imprecise words. The agents that rewrote and checked the posts found them, by comparing the texts with the data. The files are in the folder of each post, `docs/devlog/data/<post>/`, unless the table says otherwise.

### In Guess the digit you draw

| The old text said | The new text says | Source |
|---|---|---|
| One model got 96 of 100 on its own digits, then 58 on drawn ones | Two models of the same kind: the first learnt from 1200 digits, the second from all 1797 | `draw_them.py` |
| The digit is stretched "to one size" | A very narrow digit, such as a 1, stays narrow | `guess.py` |
| "It needs 338 MB of memory" | Python was using 338 MB after learning twice, from narry's arrays and from NumPy's | `speed.mjs` |
| "The lines" have shape `(n, 1, 2)` | The starts of the lines do | the code on the page |

### In How fast is narry?

| The old text said | The new text says | Source |
|---|---|---|
| The size of the array matters more than the kind of operation | Both matter | `cloud.json` |
| At a thousand numbers narry is close to NumPy | 0.99 times NumPy's time in the cloud, 0.79 on the Mac | `cloud.json`, `mac.json` |
| Large arrays in Python cost what they cost in Nim | For some programs: *Matrix product* 6.0 and 5.9 ms, but *Standardise a table* 35 and 14 | `whole_cloud.json` |
| With all of NumPy's threads, only two programs change | *500 equations* and *Scores to chances* become faster too, *Regression by hand* slower | `whole_cloud.json` |
| The programs give the same answers on all twelve versions | Within rounding, on the versions that could run them, and *Fit ten classes* was not compared | `history.py` |
| The history has "each release" | It has four: 0.1.1 is missing | `history.py`, `CHANGELOG.md` |
| Nimony takes "sometimes nearly twice" Nim 2's time | Sometimes about twice, and on the Mac 3.4 times for *Game of life* | `whole_cloud.json`, `whole_mac.json` |
| 29% between passes is for the typical program | It is the middle case over all the timings | `whole_cloud.json` |
| 5.2 times as long on the second day, for "the same programs" | For the ten programs that could run then | `history.json` |
| 0.92 times NumPy's time on the GPU, for "the typical program" | For the thirteen that a GPU can run, in `float32` | `whole_mac.json` |
| "The other ways cost more, for a reason each" | Nimony, Python and a browser are slower. For Nimony nobody has looked into the reason | the post itself |

### In A memory checker

| The old text said | The new text says | Source |
|---|---|---|
| lengi's guide says 20 to 90 times slower | lengi's README says it | lengi at commit `f9f19b7` |
| We changed one line at a time and ran the same tests | One small change at a time, three test files, and for one bug a short program | `planted.py` |
| The comparison with NumPy finds the wrong diagonal | One of narry's own tests, on where a diagonal lies in memory | `planted.json` |
| The program fails a thousand times | Once, and then a thousand times more | `leak.nim` |
| "One of them is faster" | AddressSanitizer is faster on the whole suite: 3 minutes and 6 | `suite.txt`, `every_test.txt` |

## Three questions

1. **Are the new pages clearer to you?** Say also where they are not.
2. **Is 25 to 29% longer fine?** I recommend yes. The other way is a limit of about 10%, which leaves some explanations out.
3. **Shall I do the other 157 posts in this way?** I recommend yes, in groups, with one more rule that comes from this page: a sentence that is already clear stays as it is, also when it is playful.
"""

nbSave
