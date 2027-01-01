---
name: fresh-reader
description: Use when a devlog post is written and before its pull request is merged or its preview is shown to Pietro, to have an agent who knows nothing of the work read the page and to rewrite the sentences it could not follow.
---

# A fresh reader for a new post

Whoever did the work knows what a short sentence stands for, and does not see that the page never says it. Pietro kept finding such sentences in the posts, and on 29 December 2026 he decided that a fresh reader checks every new post.

## Steps

1. Build the post and write its words to a file outside the repository:

   ```sh
   nim r docs/devlog/<name>.nim
   nim r tools/pagetext.nim docs/devlog/<name>/index.html > /tmp/page.txt
   ```

2. Copy the title, the lede and the text before the first section that explains something into a second file, `/tmp/opening.txt`. Start a new agent with the request of *The whole page*, below, and the paths of both files: it answers from the opening before it opens the page. Repair the opening first, then the rest, and build again. Then start **one** more agent, a new one and not a copy of yourself, with the request below and the path of the file. Tell it nothing else: not what the post is about, not what you are unsure of.
3. For each sentence it returns, look up in your work what the sentence was meant to say, and write that. Do not polish the sentence that is there. If the reader understood something else than you meant, the sentence is wrong even if it can be
   read your way.
4. A finding may be left as it is only when the page explains it where a reader has already been. Say in the pull request how many sentences the reader returned, how many you rewrote, and why the others stay.
5. Read your new sentences once more by the list below. Another reader is not needed, unless you rewrote a whole section.

The reader finds only a part of what is unclear, so it does not replace your own reading.

## The request

> Read the file PATH: it is the text of a web page, and `[a drawing]` stands where a picture is. Read only that file: open no other file and search for nothing. You are a programmer who has never heard of this project and has not
> followed its work.
>
> List the sentences that you cannot fully understand from what the page has said up to there. Look above all for: a sentence that sounds good and does not say what happened; an image or a saying in place of the literal words; a "this", "it",
> "one" or "ours" that could mean two things; a word of the project that is used before it is explained; a fact without the reason that a reader needs to believe it.
>
> For each: quote it exactly, say in one sentence what is unclear, and say what you guess it means, or that you cannot tell. Put the ones that stopped you most first, at most 15. If there are fewer, give fewer. Do not comment on style,
> length or spelling, and do not suggest a new wording.

## The opening

Eight side quests had been through the reading of the whole page, and still opened with a detail or a story (the post *Making 42 side quests say what they are about*). A reader who has the whole page finds the point somewhere. A visitor reads the title and a few lines, so the reader of the whole page first gets only those, in a file of their own, and answers A to D before it goes on (decision 0146). An agent for this alone found 2 of the 8 openings, too few to be worth it.

Compare the answers with what the page is for. If A is something else, the title is wrong: a good title names the thing that is made or found, and is clear to somebody who has not read the page. If B is a detail (a seed, a machine, the history of the project, a story), write the opening again with the point first.
Take something out before you add anything. If C is NOT SAID, name the operation there, and put the line of code beside what it makes.

## The whole page

The request above finds sentences. It does not find what no sentence says: Pietro read *Drawing with distances* after its rewrite and could not tell what the page was for, whether a GPU or narry drew the picture, or what the arrays did. So another new agent gets the request below.
On the old text of that post it found all of these gaps. It comes first, because its repairs move sections and add some.

> You are a programmer who has never heard of this project and has not followed its work. You get two files, OPENING and PAGE. Read only these two, in this order, and search for nothing.
>
> First read OPENING: the title and the opening of a web page. Write down your answers to A to D before you open PAGE, and do not change them afterwards.
>
> - A. From the title alone, its first line: what do you expect the page to be about?
> - B. From the rest: what is the one thing that the page shows? One sentence, in your own words.
> - C. What does the library that the site is about do in it? Name an operation, or write NOT SAID.
> - D. Which sentences could go, and you would still know what the page is about and why to read on? Quote them.
>
> Then read PAGE, the text of the whole page, where `[a drawing]` stands for a picture. Read it once from the start to the end, as on a phone. Then answer from the page alone, a sentence or two for each. For each answer quote the sentence of the page that told you, or write NOT SAID, or SAID TOO LATE with the place where you needed it.
>
> 1. What is the page for: what does it want to show or find out, and what should you know at the end that you did not know before?
> 2. For the main picture, program or number of the page: what made it, on what (a processor, a GPU, a browser, a machine of a test), when (while you read, or before), and with which code?
> 3. What does the library that the site is about do here, and what is done without it? Why is it used where it is used?
> 4. What is the authors' own work, and what comes from others? Who are they?
> 5. Follow the way from the first simple example to the main result. Which step is missing, or only named and not explained?
> 6. In each piece of code: which language is it, and which name or type would you have to look up, because the page does not say what it is?
> 7. What would you ask the authors first? At most five questions, the one that matters most first.
>
> Do not comment on style and do not suggest a wording.

What to do with the answers:

- A to D: see *The opening*, above.
- 1 to 4 must be answerable near the top of the page. If one is NOT SAID or SAID TOO LATE, write it there: what the page wants to find out, a small table of what is computed where and with what when there are several pictures, what is ours and what is not.
- 5: add the missing step, with its code when it is short, or say that it is left out and link where it is.
- 6: say the language of each piece of code, and explain each type and name once, before the code.
- 7: answer on the page a question that the sources answer. Say that another is open, when it matters.

## How to rewrite

- Name the thing: "the matrix product" or "GitHub's test machine", not "the line" or "a computer with nothing of ours".
- Say who does what, in a whole sentence. Length is fine when it makes the meaning clear.
- Take the literal words when there are some: no image, no saying, no last line that only sounds good.
- Give the reason together with the fact it explains.

| Before | After |
| --- | --- |
| One name, one home. | Which library each function of NumPy, SciPy and scikit-learn goes in, so that none is written twice. |
| The tracer was never told. | The tracer does not use this formula: it only follows the rays. |
| What was right at home was wrong abroad. | The first model did well on its own test but often failed on digits drawn in the page. |
