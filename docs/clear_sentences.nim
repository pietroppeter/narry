## Are these sentences clear?, docs/clear-sentences/index.html: a page to read aloud, with the review open. Not part of the site.
import nimib
import blocks

nbInit
nb.doc.filename = docsDir / "clear-sentences" / "index.html"
nb.usePage(section = "Reading test", title = "Are these sentences clear? · narry", homeHref = "../",
           description = "Six sentences and three passages from the posts, to say which are clear.")

nbTitle "", "Are these sentences clear?", """
Some sentences in narry's posts sound good and do not tell you what happened. This page helps us find out which ones, so that we can write the next posts better.
"""

nbText: """
**What to do**

1. Press **Talk** in the bar at the bottom, and keep reading and speaking.
2. Sections 1 to 6 each show one sentence **in bold**, with the text around it. Say if it is clear. If it is not, say which words stop you, or what you would like to know.
3. Sections 7 to 9 are a second, longer part. Stop before them if you like.
4. At the end press **Stop**, then **Export**, and paste the text in the chat.

There are no right answers. If you have to guess what a sentence means, it is not clear.
"""

nbText: """
## The rainbow post, its first finding

The post *A rainbow from one drop* follows a hundred thousand rays of sunlight through a drop of water. Under its first picture it lists what came out. This is the first point of the list:

> **The rainbow is a crowd.** Light comes back from a drop at every angle up to 42.3 degrees. At the end of that range many rays go nearly the same way, and there the sky is bright.
"""

nbNote "Is the sentence in bold clear to you?", nkQuestion, "Question"

nbText: """
## The rainbow post, after a formula

The same post has just given a formula for the edge of the rainbow. The *tracer* is the post's program, which follows the rays. The next paragraph is:

> **The tracer was never told.** For all 36 colours and both bows, its angle and the formula's agree to a ten-thousandth of a degree.
"""

nbNote "Is the sentence in bold clear to you?", nkQuestion, "Question"

nbText: """
## The milestone post, a row of a table

The other four come from *Milestone M7*, the post that closes the last phase before the announcement. It has a table of the steps of that phase, with what came of each. The row for the step *Where each function lives* says only this:

> **One name, one home: what is the array's, what is SciPy's.**
"""

nbNote "Is the sentence in bold clear to you?", nkQuestion, "Question"

nbText: """
## The milestone post, under a diagram

A diagram shows which steps had to be done before others. Its first box is called *the last names*, and an arrow goes from it to *the Python package*. The caption is:

> Most of it stands on the Python package. **The last names came first because a package makes names public.**
"""

nbNote "Is the sentence in bold clear to you?", nkQuestion, "Question"

nbText: """
## The milestone post, the digit you draw

A table lists the side quests and what each one found. For *Guess the digit you draw* it says:

> Draw a digit and Python guesses it. **What was right at home was wrong abroad, until it learnt from digits written by others.**
"""

nbNote "Is the sentence in bold clear to you?", nkQuestion, "Question"

nbText: """
## The milestone post, two quests become one

Then the post tells how the list of waiting side quests was shortened:

> One joined another that asks for the same thing: *The lowest tones of a big drum* is now in *Sand on a plate*. **Both need the few lowest tones of something large.**
"""

nbNote "Is the sentence in bold clear to you?", nkQuestion, "Question"

nbNote """
The next three sections each have one passage in three versions that say the same things. One version is on the site now, and the other two were written for this page. The order changes from section to section.
""", nkInfo, "The second part"

nbText: """
## Is narry as fast as NumPy?

From *How fast is narry?* You have just seen a figure that compares narry with NumPy on arrays of 10, 1,000 and a million numbers. It has a row for each kind of operation, such as sorting, and a column for each size.

### Version 1

The time beside NumPy's depends more on the size of the arrays than on the kind of operation. On arrays of ten numbers, most of the time goes into calling the function, and a call in compiled Nim costs less than a call from Python. On arrays of a thousand numbers, most of the time goes into the loops that compute the numbers, and narry's loops are close to NumPy's in speed.

On arrays of a million numbers, the result depends on the machine. On the cloud machine, narry takes 1.4 times as long as NumPy for the typical operation, because NumPy uses the processor's wide registers and its loops have been improved over many years. When we stop NumPy from using the wide registers, narry takes only 1.1 times as long. On the Mac, whose registers are narrower, narry takes 0.81 times as long as NumPy for the typical operation, so there narry is the faster of the two.

### Version 2

The columns say more than the rows. At ten numbers what counts is the price of a call, and a call in compiled Nim is cheaper than one from Python. At a thousand the loops count, and ours are close. At a million, in the cloud, NumPy's wide registers and years of care show: the typical operation of ours takes 1.4 times as long, and only 1.1 times when NumPy may not use them. On the Mac, whose registers are narrower, the typical operation of ours takes 0.81 times NumPy's time.

### Version 3

How narry compares with NumPy depends more on the size of the array than on the kind of operation. On arrays of 10 numbers, narry is faster. With so few numbers, almost all the time is the cost of calling the function, and a call in compiled Nim costs less than a call from Python. On arrays of 1,000 numbers, narry is close to NumPy, because most of the time is now spent in the loops that do the arithmetic, and narry's loops are nearly as fast as NumPy's.

On arrays of 1,000,000 numbers, the result depends on the machine. On the cloud machine, the typical operation takes narry 1.4 times as long as NumPy. The difference comes mostly from the processor's wide registers: places inside the processor that hold several numbers, so that one instruction works on all of them. The cloud machine's registers hold eight numbers, and NumPy has loops for them that people have written by hand over many years. When we turned off NumPy's use of those wide registers, narry took 1.1 times as long as NumPy instead of 1.4.

On the Mac, the typical operation on 1,000,000 numbers takes narry 0.81 times as long as NumPy, so narry is faster there. The Mac's registers hold only two numbers, so NumPy gains less from them.
"""

nbNote "Which version did you understand best the first time you read it: 1, 2 or 3? If none is good, say so.", nkQuestion, "Question"

nbText: """
## Why is a plain loop faster here?

From *Rays through a glass ball*. You have just seen the time it takes to draw one picture of 240 by 320 pixels. A plain loop, which follows one ray at a time, takes 8.7 ms. A program that keeps all the rays in arrays, and computes with narry, takes 35 ms.

### Version 1

The loop is faster because it goes to memory less and because it can skip work, not because narry computes slowly. For one picture of 240 by 320 pixels, the array program makes 1,337 calls to narry's backend, the part of narry that does the computing. Those calls compute 73,386,075 numbers, about 956 for each ray, and each number takes well under a nanosecond.

The first reason is memory. Each call to the backend writes its whole result to memory as a new array, and the next call reads that array back. The loop follows one ray at a time, so it can keep the numbers of that ray in the processor's registers, the few places inside the processor where numbers are read and written fastest, until the ray's colour is known.

The second reason is that the loop can stop early. For example, once the loop finds that one ball puts a point in shadow, it does not test the other balls for that point. The array program tests every ball for every point.

### Version 2

To see why the plain loop is faster, we counted what the program with whole tables asks of narry's backend, the part of the library that stores the arrays and computes with them. For one picture of 240 by 320, the program makes 1,337 requests, and the backend computes 73,386,075 numbers, about 956 for each ray. The backend computes each number in well under a nanosecond, which is quick. But for each request the backend writes a whole new table to memory, and for the next request it reads that table back. The plain loop avoids this traffic, because it keeps a ray in the processor's registers, the small storage inside the processor itself, until the ray's colour is known.

The plain loop can also skip work. When it finds that a point is in the shadow of one ball, it does not check the other balls for that point. The program with whole tables checks every ball for every point, because each request computes a whole table.

### Version 3

Why the loop wins. We counted what one picture of 240 by 320 asks of its backend: 1,337 requests, and 73,386,075 numbers computed, about 956 for each ray. The library does each of those numbers in well under a nanosecond, which is quick. But each request writes a whole new table to memory and the next one reads it again, while the loop keeps a ray in the processor's registers until its colour is known. The loop can also stop early: a point in the shadow of one ball does not ask about the others. A table asks for everybody.
"""

nbNote "Which version did you understand best the first time you read it: 1, 2 or 3? If none is good, say so.", nkQuestion, "Question"

nbText: """
## What if a compiler assumes there is no NaN?

From *Not a number, a biography*. You have just seen a table of 15 statements, such as "x is equal to x", tried on seven unusual numbers. NaN is one of them. ✓ means that the statement holds, and ✗ that it does not.

### Version 1

C compilers have a switch, `-ffast-math`, that lets them rearrange arithmetic. Part of the deal is a promise that there are no NaNs. Then `x == x` needs no computing: it is true. So is "not NaN", of anything. We built the table above again, with narry compiled that way. 11 of its answers change, all of them from ✗ to ✓. According to that program NaN is equal to itself, `isnan` finds none, and 0 times infinity is 0. It is a cure that removes the thermometer. Kahan complained of such compilers in 1997: "Over-optimizing compilers that substitute 1 for x == x violate IEEE 754".

### Version 2

C compilers have an option called `-ffast-math`, which lets them reorder arithmetic to make it faster. A programmer who uses `-ffast-math` also promises the compiler that no number is NaN. The compiler may then replace the test `x == x` with "true" without computing it, because only a NaN is different from itself. It may do the same with the test "x is not NaN". So a program compiled with `-ffast-math` can no longer detect a NaN.

We compiled narry with `-ffast-math` and made the table of 15 statements and seven numbers again. 11 answers changed, all from a cross to a tick. In that program NaN is equal to itself, `isnan` never finds a NaN, and 0 times infinity is 0. The new ticks do not mean that the problems are gone: the program has only lost the means to notice them.

William Kahan, the main author of IEEE 754, complained of such compilers in 1997: "Over-optimizing compilers that substitute 1 for x == x violate IEEE 754".

### Version 3

C compilers have an option, `-ffast-math`, that lets the compiler rearrange arithmetic. By using this option, the programmer also promises the compiler that no number in the program is NaN. The compiler can then replace `x == x` with "true" without computing it, because NaN is the only number that is not equal to itself. For the same reason, the compiler can answer "this is not NaN" for any number without looking at it.

We compiled narry with `-ffast-math` and built the table above again. 11 of its answers change, all of them from ✗ to ✓. In the program compiled this way, NaN is equal to itself, `isnan` finds no NaN, and 0 times infinity is 0. The option does not remove NaN from the numbers: it removes the program's ability to detect NaN. Kahan complained about such compilers in 1997: "Over-optimizing compilers that substitute 1 for x == x violate IEEE 754", the standard that defines how computers do arithmetic with floating-point numbers.
"""

nbNote "Which version did you understand best the first time you read it: 1, 2 or 3? If none is good, say so.", nkQuestion, "Question"

nbText: """
**That is all. Thank you.** Press **Stop**, then **Export**, and paste the text in the chat.
"""

nbSave
