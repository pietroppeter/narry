<!-- The final evaluation of the rewritten posts, fixed on 30 December 2026 before the rewriting: what is asked, of whom, and what counts as a bad result. -->
# The final evaluation, fixed in advance

The old text is the one of commit `920cfca`. `sample.py` picked the passages at random (`sample.json`), from all the posts but the three that Pietro had already compared.

## 1. Which text is clearer

30 posts, one section of each. Three new agents judge each pair. They get the two texts as A and B, in an order drawn at random, and are not told that one is a rewrite. The questions:

> You are a programmer who knows NumPy and has never heard of this project. Two texts, A and B, tell the same thing. 1. Which one is clearer to you at one reading: A, B or equal? 2. Which one would you rather read: A, B or equal? 3. Quote the sentence of each text that is hardest to follow, or say that there is none.

Counted: how often the new text wins, loses or is equal, for each question, by majority of the three. **Every pair that the old text wins is looked at, and the post is repaired.**

## 2. How many sentences stop a reader

10 of those posts, whole, old and new. One new agent reads each text with the request of the skill `fresh-reader`, with no upper limit on the number of sentences. Counted: the findings for every 1,000 words of the old and of the new text.

## 3. Are the facts right

20 other posts, one section of each. One new agent checks every statement of the new section against the code, the data and the links. Counted: how many statements are wrong, and how many of those were wrong in the old text too.

## 4. Pietro

Five of the 30 pairs, as A and B in an order drawn at random: which is clearer, and which one he would rather read.

## What would be a bad result

- The old text is clearer in more than 5 of the 30 pairs, or is the one that judges would rather read in more than 10.
- The new texts have as many findings for every 1,000 words as the old ones.
- The rewriting brought in more wrong statements than it took out.
- Pietro prefers the old text in 2 of 5 or more.
