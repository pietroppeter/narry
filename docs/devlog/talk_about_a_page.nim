## devlog: 29 Dec 2026 20:55 tool.21 | Talk about a page | Press Talk, then read, speak and tap. The page writes down what you said and what you pointed at. The review mode around it is lighter, and it can be moved.
## kind: tooling
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("docs/assets/talk.js", "The part that listens and notes the taps.")

nbText: """
Every page of this site has a review mode: press **✎ Review**, select some words, write a comment, and copy all the comments as one text for the coding agent that works on the page. Pietro, the author of narry, the array library this site is about, reviews on his phone, where selecting and typing are slow.
He asked for a way to look at a post, say what he thinks and tap what he means, so that the agent gets his words together with the things they are about.

The review mode now has a button for that, **Talk**. This post says what it writes, how it works, and what else changed in the review mode on the same day. Talk is one file of JavaScript, [`talk.js`](https://github.com/pietroppeter/narry/blob/main/docs/assets/talk.js), about 470 lines long.

## What Talk writes

This is a talk of eight seconds about another post of this site. The voice was a program that stands in for one, and the taps were real. In which browser it was made was not written down; the program described in [What was checked](#what-was-checked) makes such talks in Chromium. The copied text is Markdown, and `#one-square-each` is the address of the section on its page. Under the text, each tap is listed with a few words of the page: the one that was under the finger is between ⟦ and ⟧, and the others are around it.

```text
## Talk 1, 2026-12-29 20:41 UTC, 0:08 long

### 1. At the top, at 0:00

I like the top,

### 2. In “One square each” (#one-square-each), section 2, at 0:02

On the screen: “The side quests about history or about speed have drawings and no figure to press: a…”

but this title [tap 1] is long.

- tap 1, at 0:03: the words “…⟦One⟧ square each…”
```

A new part begins when another section or figure comes to the middle of the screen, and *On the screen* quotes the start of the paragraph that was there. (The side quests it speaks of are posts beside the work on the library.) In a drawing, a tap is written down with the text nearest to the finger, such as the number in a tile, and with how far it is from the left and the top, in percent.
A slider is written down with the value it was moved to. Every tap leaves a purple square with its number, which one can see through. A tap on the square takes it back, and a drag moves it to what was meant. While Talk listens, a tap on a link does not open it.

## How the words and the taps meet

The words come from the browser. Safari and Chrome have [speech recognition](https://developer.mozilla.org/en-US/docs/Web/API/SpeechRecognition) that a page can use after the reader allows the microphone. In a browser that has none, Talk says so and names Safari and Chrome.
It gives guesses while the person speaks, and corrects them: first *I like*, then *I like the top*, then *I like the top, but this title*. Talk keeps every guess with the time it came.

A tap has a time too. To place it in the sentence, Talk counts the words that had arrived around that time, and puts the mark after as many words of the final text.

Words arrive a little after they are spoken, so Talk counts up to a moment after the tap, and not up to the tap itself. In the first trial on an iPhone that moment was half a second, and several marks stood a few words too early.
It is now 1.2 seconds. That is a guess from one trial, so a mark may still be off by a few words, and the instructions for agents say so.

These are the two lines that find the place of a tap, `m`, in a phrase, `p`. `p.shots` holds the guesses, each with its time `t`, `LAG` is the 1.2 seconds, `said` holds the words of the final text, and `from` is where the tap before stands:

```js
p.shots.forEach(function (s) { if (s.t <= m.t + LAG) n = words(s.text).length; });
n = Math.max(from, Math.min(n, said.length));
```
"""

nbNote("""
The browser may send the sound to its maker to recognise it: Apple for Safari, Google for Chrome. The page itself sends nothing. The text stays in the browser until the reader copies it.
""", nkWarning, "Where the voice goes")

nbText: """
Four things in this code are there because of phones:

- **Taps.** Safari on an iPhone does not report a click on plain text, only on things that can be pressed. So Talk reads the finger itself: down and up at the same place, within half a second.
- **Silence.** Speech recognition may stop by itself after a pause. Talk then starts it again. On the iPhone it listened for the whole 90 seconds of the trial without stopping.
- **Words that vanished.** In one of Pietro's talks the second half was missing. After a pause, Safari can drop its guesses for a phrase and begin new ones, and then the final text can be about the first part only. Talk put the final text in place of all the guesses, so the second part was lost: we could repeat this loss with a stand-in for the voice. Talk now compares the two, and adds to the final text every guessed part of three words or more that the final text does not seem to hold, which means that fewer than half of its words are there. We do not know if this is what happened on his phone, so the export also says when no words had come for ten seconds or more before *Stop*.
- **Talking again.** Pietro talked, stopped and talked again, and after a few times the microphone did not start. [Others report](https://github.com/Niekes/aicn/issues/34) that a later start in Safari on an iPhone can give nothing at all: no words, no error, no end. We could not make it happen here, so the cause is not confirmed.
  Each start asks the browser for a recogniser, the object that listens and gives the words. Talk now lets go of the old recogniser before it asks for a new one, tries once more when the new one is silent for four seconds, and says so on the page if that fails too. The numbers of the taps also began from 1 again with each talk. The talks of a page are now one talk with pauses, so the taps have one count.

## A lighter review mode

Pietro had three more remarks about the review mode, and they are in the same change.

- **The comment box was hidden.** On a phone, the box at the top of the page went out of sight when the keyboard opened. Safari moves the page up to make room, and what is fixed to the top of the page goes with it.
  The box is now placed inside the part of the page that is really in sight, which the browser reports as the [visual viewport](https://developer.mozilla.org/en-US/docs/Web/API/VisualViewport), and it follows when that part changes.
- **It was heavy.** A bar with six buttons covered the bottom of the screen. Now there is a small one with *Note* and *Talk*, and the other buttons appear when there is something to count or to copy. Previous, next and delete are on the comment's box.
  The bar and the box can be dragged to another place, and stay there on the next page.
- **The ✎ Review button was far away.** It is at the top of the page. We first let a small ✎ float over every page for whoever had opened a review before. Pietro liked it, but there was no way to remove it, and a reader who had pressed *Review* once would have it on every page. Now it is off for everybody. While a review is open, a box to tick at the top of the page, *✎ on every page*, turns it on in that browser, and turns it off again.

After he had tried the floating ✎, he asked for one thing more. *Export* used to open a window with the text, where it could be edited, and with a list of earlier revisions of the page. Now a press on *Export* copies every comment and every talk, and no window opens, unless the browser refuses to copy: then the text is shown, to be copied by hand. He edits the text where he pastes it.
After a copy a *Clear* button appears. It removes the comments and the talks from the page, so that the next review starts without them. A comment made on an older revision of the page, and never copied, comes along by itself.

He also suggested shaking the phone. We did not build that: an iPhone lets a page feel its motion only after asking for permission, and shaking already means *undo* while typing.

## What was checked

A program opens a built page at the size of an iPhone, in Chromium, and does what a reviewer does: it comments, drags the bar and the box, talks, changes language, refuses the microphone, copies everything, and clears the page.
A real voice was tried only by Pietro, in Safari on his iPhone: on a first page made for it, then on a post and on a copy of the home page. The comment box above a real keyboard was not tried before this post was written.

## What this changes for narry

- Every page of the site can be talked about, in English or in Italian: a button on the bar changes the language that the browser listens for.
- The format of the copied text is now `nimib-review/6`, and the skill, the written instructions that an agent follows when it gets such a text, says how to read a talk. A reviewer thinks aloud and changes his mind, so the last thing he says about a point counts.
- Talk is a file of its own that knows nothing of narry. It is on the page [Upstream debt](../../upstream/), the list of what could move from narry to other projects, next to the review mode, as something for nimib, the library that builds these pages.

## Sources

- [SpeechRecognition](https://developer.mozilla.org/en-US/docs/Web/API/SpeechRecognition) and [VisualViewport](https://developer.mozilla.org/en-US/docs/Web/API/VisualViewport), MDN.
- [iOS Safari keyboard shifts entire viewport and moves fixed header](https://developer.apple.com/forums/thread/824765), Apple's developer forum, read through a search engine.
- [Browser fallback can hang when the browser never fires onend](https://github.com/Niekes/aicn/issues/34), an issue of the project aicn.
"""

nbSave
