<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Every post, rewritten to be clear

```yaml
did:
  - {kind: rule, part: rules, what: "A new post is rewritten by one agent, checked by a second and read by others before it is published"}
  - {kind: fixed, part: posts, what: "157 older posts rewritten to be clearer, with 1,076 statements corrected"}
```

## Point

Pietro found more and more unclear sentences in the devlog. An agent wrote each post after doing the work: it knew what a short sentence stood for, and did not see that the page never said it. A new agent now rewrites each draft with the code and the data at hand. All the old posts but the one for the Nim forum have been rewritten. They are clearer, but not in every sentence.

## Facts

- The most common reasons in 732 examples: a word that could point to two things (193), an unexplained word (192), too short to follow (160). Images and sayings are fourth.
- Pietro ranked three versions of three passages, not knowing which was which, and put the published one last each time. New agents agreed with him in 23 of 27 comparisons, so agents judged further tries.
- A post goes this way: draft, rewrite, check against the sources, a reading of the page as a whole, a reading for single sentences, repair, `content.md`.
- In 157 posts: 501,155 words became 591,599, 18% more. 1,076 statements were corrected, nearly all in the old texts, nearly half because they were too general.
- The check is needed because a rewriter makes statements stronger. It found 596 places to correct, and 763 sentences changed for nothing.
- 146 posts did not say, or too late, what they were for, what made their main picture, what narry did, or whose work it was. 276 of 281 such gaps are filled.
- 30 passages, three judges each: the new text is clearer in 27, the old one in 1. They would rather read the old one in 2, where the new text had added too much.
- Pietro judged five of these pairs without knowing which text was old, and chose the new one in all five. On those, the three judges had agreed too.
- Ten whole posts, two readers for each text: about 14 sentences in 1,000 words still stop a reader, 17 in the old texts. With the strictness of each reader taken out (least squares, narry's `pinv`), a new text has 0.72 times as many. In a whole post the number fell by only 4%, because the posts grew.
- 511 statements checked in 20 other posts: 16 were wrong or too strong, 4 of them because of the rewriting. The rewriting had put 11 right.

## Terms

- New agent: one that starts with an empty conversation, and knows only the files it is given.

## Not known

- Whether the judges, who are Claude agents as the writers are, like what a Claude agent writes.
- How many of the sentences that stop a reader are real gaps.

## Links

- `evaluation.md`, `sample.json`, `posts.json`, `results.json`
- The skill [clear-post](https://github.com/pietroppeter/narry/blob/main/.claude/skills/clear-post/SKILL.md)
- Decisions 0134 and 0136, on the page [Decisions](https://pietroppeter.github.io/narry/decisions/)
