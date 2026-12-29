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

2. Start **one** agent, a new one and not a copy of yourself, with the request below and the path of the file. Tell it nothing else: not what the post is about, not what you are unsure of.
3. For each sentence it returns, look up in your work what the sentence was meant to say, and write that. Do not polish the sentence that is there. If the reader understood something else than you meant, the sentence is wrong even if it can be
   read your way.
4. A finding may be left as it is only when the page explains it where a reader has already been. Say in the pull request how many sentences the reader returned, how many you rewrote, and why the others stay.
5. Read your new sentences once more by the list below. A second reader is not needed, unless you rewrote a whole section.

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
