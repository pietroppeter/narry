<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Comments on a page, sent without copying

```yaml
did:
  - {kind: added, part: site, what: "Send opens a page where a reader signs in with GitHub, and the comments become an issue, with nothing copied by hand"}
  - {kind: added, part: site, what: "Comments in open issues are shown on the words they quote"}
  - {kind: fixed, part: site, what: "On an iPhone, a second talk after a pause is heard: the microphone stays on"}
  - {kind: open, part: site, what: "A review by voice through pan-pan, and the whole way on an iPhone, are not tried yet"}
```

## Point

A reader of narry's site can send comments from the page. *Send*, in Bubble Star, opens a page of pan-pan, a small server of Pietro's. The reader signs in there with GitHub, and the comments become a public issue. Comments in open issues appear on the page again.

## Facts

- Until 31 December 2026 the reader had to copy the comments and paste them into a new issue. Pietro asked for as little effort as possible, and chose sign-in with GitHub and a public issue.
- The first *Send* opened GitHub's own form, filled in by its address. For a reader who has to sign in, GitHub drops the text when the address, encoded once more, is longer than about 7,700 characters, so about 4,500 characters of comments fit. A longer review had to be pasted.
- pan-pan's page gets the text after a `#`, which a browser does not send to any server. A review may have 60,000 bytes. The server gets it when the reader presses *Send as a public issue*.
- pan-pan's page also offers GitHub's form. Pietro's rule: Bubble Star works without pan-pan too.
- The server needs an address, a sign-in with GitHub, a token that can only touch issues of narry's repository, and a setting that names the repository.
- GitHub shows Pietro as the author of the issue, because the token is his. The first line names the reader.
- Against spam: sign-in, ten reviews a day for each reader, a hundred for everybody, accounts can be blocked.
- The first review failed with error 401, because an example text stood in place of the token. The second became issue 536.
- When a reader opens Bubble Star, the browser asks GitHub for the open issues and underlines the quoted words. A closed issue leaves the page. A comment appears if a member of the repository wrote it, or if its issue has the label `on-page`. In an issue that pan-pan opened, the writer is the reader named in its first line.
- On Pietro's iPhone, *Talk* after *Stop* gave no words and no error. In Safari and in Arc, only a microphone that was never closed heard a second talk. On an iPhone or iPad it now stays on during a pause, until the review is closed or for five minutes, and what is said then is thrown away. The cost: the phone shows that the microphone is on.

## Terms

- Bubble Star: the button and bar for commenting on a page, by writing or by voice.
- Token: a secret word with which the server opens issues.

## Not known

- Pietro has not decided on the label `on-page`, nor on the microphone that stays on.

## Links

- [How to review a page](https://pietroppeter.github.io/narry/review-a-page/)
- [Bubble Star](https://github.com/pietroppeter/bubble-star) and [its decisions](https://pietroppeter.github.io/bubble-star/decisions/)
- [pan-pan](https://github.com/pietroppeter/panpan)
- [Issue 536](https://github.com/pietroppeter/narry/issues/536)
- [The microphone test](https://pietroppeter.github.io/bubble-star/mic-test.html) and [WebKit bug 321436](https://bugs.webkit.org/show_bug.cgi?id=321436)
