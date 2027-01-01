<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Talk about a page

```yaml
did:
  - {kind: added, part: site, what: "A reader can review a page by speaking and tapping"}
```

## Point

The review mode of every page has a new button, Talk: the reader speaks, scrolls and taps, and the page writes down what was said beside what it was about. The review mode is also lighter.

## Facts

- Pietro reviews on his phone, where selecting and typing are slow. He asked to say what he thinks and tap what he means.
- The copied text has a part for each section or figure that came to the middle of the screen, with the words, a mark such as `[tap 1]` where a tap fell, and a list of what each tap was on.
- The words come from the browser's speech recognition (Safari, Chrome), which gives guesses while the person speaks. Talk keeps each guess with its time, and places a tap after the words that had arrived 1.2 seconds after it. Half a second was too short in one trial on an iPhone. 1.2 is a guess from it, so a mark may be off by a few words.
- The browser may send the sound to its maker. The page sends nothing.
- For phones: Talk reads the finger itself, because Safari gives no click on plain text; it listens again after a silence; it keeps every guessed part of three words or more that the browser's final text does not seem to hold; it lets go of the old recogniser before a new one, tries once more after four silent seconds, and then says so.
- The comment box stays in the part of the page that is in sight (the visual viewport), so the keyboard does not hide it.
- The bar has *Note* and *Talk*, and can be dragged; other buttons appear when needed. A small ✎ on every page is off, unless a reader ticks a box while a review is open.
- *Export* copies everything in one press. *Clear* then appears.
- Checked by a program in Chromium at an iPhone's size (`try.mjs`), with a stand-in for the voice.
- The format of the copied text is `nimib-review/6`. Talk works in English and Italian, and could move to nimib.

## Terms

- Review mode: select words, comment, copy all comments as one text for a coding agent.
- Recogniser: the browser's object that listens and gives the words.

## Not known

- Whether the loss repeated with the stand-in is what cut one of Pietro's talks.
- Why a later start of the microphone was silent on his iPhone (not repeated here).
- A real voice was tried only by Pietro, in Safari on his iPhone: on a first page made for it, then on a post and on a copy of the home page. The comment box above a real keyboard was not tried before the post.

## Links

- Code: `talk_that_day.js`, and `docs/assets/review.js` at commit 96a64b3; the check: `try.mjs`
- Page: `docs/upstream.nim`
