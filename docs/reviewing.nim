## How to review a page, docs/review-a-page/index.html: what a reader can do with Bubble Star, which every page has, and where to send what
## comes out of it. Kept up to date: a change in Bubble Star that makes it work another way
## changes this page too.
import std/strformat
import nimib
import blocks

nbInit
nb.doc.filename = docsDir / "review-a-page" / "index.html"
nb.usePage(section = "Bubble Star", title = "How to review a page · narry", homeHref = "../",
           description = "Every page of narry's site can be commented on, in writing or by voice. How it works, and how to send your comments.")

nbTitle "Bubble Star", "How to review a page", """
Every page of this site has a speech bubble with a star at its top, which stays in sight while you scroll. It opens [Bubble Star](https://pietroppeter.github.io/bubble-star/), which lets you comment on the page while you read it, in writing or by voice.
Then you send us your comments as an issue on GitHub.
"""

nbToc

nbText: """
You don't need to know the library well to help. It is useful to hear that a sentence is hard to follow, that a figure does not work on your phone, or that a step is missing.
It is just as useful to hear what you like: that an article is clear, or that you would have made the same choice. Then we know what to keep.
When something in narry itself does not work, you can say it here too: write what you typed, what you expected and what you got.
You can try everything on this page: it has the bubble too.

## The window and the bar

Press the **bubble with a star**, `icon:bubble-star`, at the top of the page. The first time, a window opens and says what Bubble Star is for. This is its text, word for word:
"""

nbNote """
This is how you comment on a page. With the small bar you can tell the author what you think while you read. Nothing on the page changes for other readers, and nobody sees your comments until you send them.

- **Note**: write a comment. Select some words first to comment on them.
- **Talk**: say what you think, and tap what you are talking about.
- **Export**: copy all your comments, to send them. It appears after your first one.
- **Send**: open your comments in a new tab. You read them there, sign in with GitHub, and send them: they become a public issue on GitHub.

You can drag the bar out of the way.
""", nkPlain, "Bubble Star"

nbText: """
Press *Got it*, and the bar stays at the bottom of the screen. From left to right it has:

- **?** opens the window again.
- **Note** starts a comment on the whole page. When you have selected some words its name is **Comment ✓**, and the comment is about them.
- **Talk** listens to you, until you press **Stop**.
- **A number** says how many comments you have. Press it to read them again, change them or delete them.
- **3 comments in open issues**, on a line of its own, counts what others said about this page. The line is there only when somebody did.
- **Export** and **Send** appear when there is something to send.
- **Clear** appears after one of those two. It deletes your comments from the page.

Another press on the bubble closes the review. Your comments are kept.

## Comment in writing

1. Press the **bubble with a star** at the top of the page.
2. Select the words you want to comment on, and press **Comment ✓** in the bar.
3. Write what should change, and why, and press **Done**.

Without a selection the button in the bar says **Note**, and the comment is about the whole page. You can paste a screenshot into a comment.
A press on the number in the bar, or on words you have marked, opens a comment again, to change it or delete it.

## Comment by voice

Press **Talk** in the bar, allow the microphone, and say what you think while you scroll. When you say *this figure* or *this number*, tap it. The page writes down your words, which section was on the screen, and what you tapped.

- Each tap leaves a square with a number. Tap the square to remove it, or drag it to the right place.
- It listens for English. What you say in another language comes out as wrong words.
- Press **Stop** for a pause, and **Talk** to go on, as often as you like. The squares stay on the page and the numbers go on, until you press *Clear*.
- **On an iPhone or iPad the microphone stays on during a pause.** If the page closed it, the phone would hear nothing at your next *Talk*. What you say in a pause is not kept. Closing the review turns the microphone off, and so does a pause of five minutes.
- **Look at the bar when you begin: it shows your words as you say them.** When the microphone hears nothing, the bar gets a thick yellow border and says so, with what to try. On an iPhone that happens after the microphone was turned off: close the browser and open the page again. What you said and tapped is kept.

*Talk* needs a browser with speech recognition, such as Safari or Chrome. In any other the page tells you so when you press the button.

## Read what others said

When words have a dashed line under them, somebody commented on them, and the comment is in an issue that is still open on GitHub. Tap the words, or the line in the bar that counts these comments, to read it. The box says who wrote it and links to the issue, where anybody can answer. When the issue is closed, its comments leave the page.

Anybody can open an issue. So a comment by a reader appears here after Pietro has given its issue the label `on-page`.

## Send it to us

"""

nbText: &"""
1. Press **Send**. It appears in the bar after your first comment. It opens another tab, a page of [pan-pan](https://github.com/pietroppeter/panpan), with everything you wrote and said on the page already in it. pan-pan is a small server of Pietro's that carries comments from a page to its author.
2. Read the text there and change what you like. Then sign in with GitHub and send it. Nothing is sent before that. pan-pan opens an issue in narry's repository, which says that it comes from you, and gives you its link. If you would rather not sign in there, press *open it on GitHub* on the same page: GitHub's own form opens with your text in it, and you submit it yourself.
3. If you added screenshots, add them to the issue in a comment: the text only has their names. A press on a screenshot in your comment opens it, with a button to copy it.

The text says which page and which revision you read, and quotes the words each comment is about. A coding agent can find the place in the source from that, and Pietro decides what to change.

With **Export** you copy the text yourself, to send it another way or to paste it into [a new issue]({repoUrl}/issues/new?title=Review%20of%20a%20page).

After *Send* or *Export* a button **Clear** appears in the bar. It deletes your comments from the page, so you can start again.
"""

nbNote """
- **Your comments stay in your browser** until you press *Send* or paste them somewhere. The page itself sends them to nobody, and they are still there when you come back in the same browser. [What this browser keeps](https://pietroppeter.github.io/bubble-star/kept/) lists those of every page, to read, copy or delete.
- **Your voice may leave your device.** The browser turns it into words, and to do that it may send the sound to its maker: Apple for Safari, Google for Chrome.
- **Your browser asks GitHub for the open issues** when you open a review, so GitHub sees your network address. What you write is not part of that request.
- **An issue on GitHub is public**, with the name of your account in it. Read the text before you send it.
""", nkWarning, "Who can see what you write"

nbText: """
## If you review often

The bar and the comment's box can be dragged to another place, and they stay there on the next page.

A link that ends in `?review` opens the page with the review already open, such as [this page](?review).

Bubble Star began as the review mode of the pages of [tabelline](https://github.com/pietroppeter/tabelline), a library for tables, and its post [Review mode](https://pietroppeter.github.io/tabelline/devlog/review-mode/) tells how. Talk was added to it here: see the post [Talk about a page](../devlog/talk-about-a-page/). It now has [a repository of its own](https://github.com/pietroppeter/bubble-star), and you can put it on [any web page](https://pietroppeter.github.io/bubble-star/).
"""

nbSave
