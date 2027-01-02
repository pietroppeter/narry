## devlog: 2 Jan 2027 10:30 tool.31 | Sending a review from the page | A reader of this site can now send comments on a page without copying anything. What the button opens, what the server behind it needs, and how comments come back to the page.
## kind: tooling
import std/[base64, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()

const data = currentSourcePath().rsplit('/', maxsplit = 1)[0] & "/data/sending_a_review_from_the_page/"

proc phone(name, label: string): string =
  """<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 390 664" role="img" aria-label="""" & label & """"><image width="390" height="664" href="data:image/webp;base64,""" &
    encode(readFile(data & name)) & """"/></svg>"""

nbText: """
## Copying was the step where comments got lost

Every page of this site, the site of the array library narry, has a button that opens [Bubble Star](https://github.com/pietroppeter/bubble-star). With it a reader comments on the page, in writing or by voice. Until 31 December 2026 the comments could leave the page in one way only: the reader copied them, opened GitHub, started a new issue and pasted the text. On a phone that is many steps, and a reader who stops at any of them has written for nobody.

Pietro, who makes narry, asked for as little effort as possible for the reader, and chose two things: the reader signs in with GitHub, and the comments become a public issue in narry's repository, where anybody can read them and answer.

The bar of Bubble Star now has a button **Send**. It opens a new tab, with the comments already in it:
"""

nbSvg(phone("send.webp", "A page with the title Send your review, the text of a review in a box, and a button Sign in with GitHub"),
  "The page that Send opens, at the size of a phone. The reader can still change the text, then signs in and sends it.")

nbText: """
That page belongs to [pan-pan](https://github.com/pietroppeter/panpan), a small server, also Pietro's, that carries messages from a page to its author. Its name is the radio call for an urgent message that is not yet an emergency.

## Why a server, when GitHub has a form

GitHub's own form for a new issue can be filled in through its address: whatever follows `?title=` and `&body=` is already in the form when it opens. Our first *Send*, online since 31 December, did only that, and it needs no server. It has two limits:

- **The length.** An address can only be so long. For a reader who still has to sign in, GitHub drops the text when the address is longer than about 7,700 characters. Spaces, quotation marks and line ends take three characters or more in an address, so about 4,500 characters of comments fit. A longer review is copied, and the reader pastes it. A review by voice is soon longer than that.
- **The form itself.** It is GitHub's page for people who develop software, with labels and assignees around the text.

pan-pan's page has neither. Its text comes after a `#` in the address, and a browser does not send that part to any server: a script on the page reads it there. A review may have 60,000 bytes. The server gets the text only when the reader presses *Send as a public issue*.

GitHub's form is still one press away. On pan-pan's page, *open it on GitHub* leads there, for a reader who does not want to sign in on a server they don't know. That was Pietro's idea, on the day he tried the page. He also made it a rule: Bubble Star works without pan-pan, and pan-pan makes things easier.

## What the server needs

This diagram shows who talks to whom:
"""

nbMermaid("""flowchart TD
  page[A page of narry] -->|"Send: the text, after the #"| send[pan-pan's page, in the reader's browser]
  send -->|"sign in"| github[GitHub]
  send -->|"the text"| server[pan-pan's server]
  server -->|"a new issue"| github
  github -->|"open issues"| page""", "The way of a review, from a page to an issue and back. The last arrow is the section after the next.")

nbText: """
Pietro did the set-up himself, because every step of it uses one of his accounts. It took these pieces:

| Piece | What it is for |
| --- | --- |
| A server with an address | `panpan.pietroppeter.xyz`, on a computer that Pietro rents. [Disco](https://github.com/letsdiscodev/disco-daemon), a program that runs on that computer, builds and starts pan-pan again at each change of its code |
| A sign-in with GitHub | GitHub tells pan-pan the reader's account name, and nothing else. pan-pan can do nothing in the reader's account |
| A token | a secret word with which the server opens issues. It is valid for narry's repository alone, can only touch issues, and expires after a year |
| A setting, `narry=pietroppeter/narry` | says where reviews of this site go. The server decides it, so no page can send issues to a repository that nobody chose |

Because the server opens the issue with Pietro's token, GitHub shows Pietro as its author. So the first line of the issue names the reader who sent it.

A public form attracts spam. A reader has to sign in, can send ten reviews in a day, and everybody together a hundred. An account can be blocked. An `@name` in a review does not notify the person with that name.

The first review was refused: one setting still had an example text in place of the token, and GitHub answered with error 401, which means that it did not recognize the token. The page said *Not sent* and kept the text. With the right token, the second try became [issue 536](https://github.com/pietroppeter/narry/issues/536).

## Comments come back to the page

An issue that quotes the words it is about can be shown on those words. That was Pietro's next idea, on 2 January. When a reader opens Bubble Star, the browser asks GitHub for the open issues of narry, picks the comments about this page, and puts a dashed line under the words they quote:
"""

nbSvg(phone("open_comment.webp", "A page with some words underlined with dashes, and a box that shows the comment on them, its author and a link to its issue"),
  "A comment from an open issue, on the words it is about. The reader, the issue and the comment are made up for this picture.")

nbHowMade """
The program `pages.mjs` opens both pages in Chromium, driven by Playwright, at the size of an iPhone. The first is pan-pan's page as the server gives it, with a small review. For the second, the program answers in GitHub's place with one made-up issue. The program is in the fold at the end of this page.
"""

nbText: """
The box says who wrote the comment and links to the issue, where people answer. When the issue is closed, the comment leaves the page. pan-pan has no part in this: anybody may read the issues of a public repository.

Anybody can also open an issue, and its words would then stand on our page. So a comment appears by itself only when a member of the repository wrote it. A reader's comment appears after its issue gets the label `on-page`. This rule is a proposal that Pietro has not decided on yet.

## The second talk that an iPhone did not hear

While *Send* was being built, *Talk* had a fault on Pietro's iPhone. *Talk* turns what a reader says into text. The first talk worked. After *Stop*, a second one showed that the microphone was on, and wrote no words and no error.

Our first repair, which took out a setting of the sound that we suspected, did not help. Other projects had reported the same fault [to WebKit](https://bugs.webkit.org/show_bug.cgi?id=321436), the part of Safari that shows web pages, and the remedies they gave did not agree. We cannot hear a phone from where we work, so we made a small page that tries the possible remedies one after the other and writes down which ones heard a word. Pietro ran it in two browsers on his iPhone, Safari and Arc, with the same result:

| Before the second talk | Was it heard? |
| --- | --- |
| A pause, with the microphone never closed | yes |
| *Stop*, then start again | no |
| *Stop*, then the phone says a word first | no |
| *Stop*, a reload of the page, and a start by itself | no |
| *Stop*, a reload of the page, and a start with a tap | no |

So on an iPhone or iPad the microphone now stays on between two talks. The button says *Pause* there and not *Stop*, and what is said during a pause is thrown away. Closing the review turns the microphone off, and so does a pause of five minutes. The next day Pietro's second talk was heard.

It is a workaround with a cost: the phone shows that the microphone is on while the reader thinks that it rests. Whether that is acceptable is still Pietro's to say.

## What this changes for narry

- *Send* on every page opens pan-pan, and [How to review a page](../../review-a-page/) says how it goes.
- Every page shows the comments on it that are in open issues.
- `tools/bubble.mjs`, the check of Bubble Star on the built pages, tries both.
- Not tried yet: a review by voice sent through pan-pan, and the whole way on an iPhone.

## Sources

- Bubble Star's decisions [on Send, on the microphone, on working without pan-pan and on whose comments a page shows](https://pietroppeter.github.io/bubble-star/decisions/).
- [pan-pan's README](https://github.com/pietroppeter/panpan#readme): the settings and the limits.
- [The page that tests the microphone](https://pietroppeter.github.io/bubble-star/mic-test.html), to be opened on an iPhone.
- [WebKit bug 321436](https://bugs.webkit.org/show_bug.cgi?id=321436).
- GitHub's documentation on [a new issue filled in by its address](https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/creating-an-issue#creating-an-issue-from-a-url-query).
"""

nbSave
