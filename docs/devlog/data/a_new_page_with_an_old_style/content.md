<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A new page with an old style

```yaml
did:
  - {kind: fixed, part: site, what: "A page just downloaded never gets an older style file: the address of a shared file changes with its content"}
```

## Point

Minutes after the site of narry changed, a phone showed the new page with the style file of the old one, because a browser keeps files for a while. The address of the style file now ends with a mark made from its content, so a new page never gets an old style file.

## Facts

- On 31 December 2026 a speech bubble, Bubble Star, replaced the pencil in the header, the button to comment on a page. Pietro's phone showed both icons.
- All the pages share one style file, `site.css`. GitHub Pages lets a browser use a file for ten minutes without asking again (`cache-control: max-age=600`), and the site cannot change that.
- The old style file puts a pencil on every button of the class `review`, and the new button still has that class. Bubble Star's script draws the bubble. So there were two icons.
- Chromium on a computer, given the new page and the old style file, showed the same two icons.
- The remedy: `assets/site.css?v=47212ddf`. The mark is the last eight hexadecimal digits of a hash of the file's text. Another content gives another address, so the browser downloads the file. With the same content it uses the copy it has. The server ignores what follows the question mark.
- Tried in Chromium with a small server that gives every file ten minutes: with one address, the page opened after the update got the old style; with a mark, it asked for the new one and got it.
- Bubble Star's script and the program of the snowflake on the home page get a mark in the same way, and so do the style file and the script of Bubble Star's own site.
- Still possible, for ten minutes at most: an old page that the browser kept, with the new style file.
- The fonts, the pictures and KaTeX have no mark, because they seldom change. When one does, a browser can show the old one for up to ten minutes.
- The checks had opened each version in a browser with no old files, so they could not find this mistake. They have not changed.
- The choice is decision 0141, proposed until Pietro has read it.

## Terms

- Style file: the CSS file that says how the pages look.
- Cache busting: changing the address of a file when its content changes, so that a browser does not use an old copy.

## Not known

- What the phone had in its store of files was not looked at. There is only Pietro's picture of the two icons.

## Links

- [The code that writes the address, that day](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/a_new_page_with_an_old_style/address_that_day.nim), and [the program that made the picture](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/a_new_page_with_an_old_style/mixed.js)
- [Bubble Star](https://github.com/pietroppeter/bubble-star), and [how narry moved to it](https://pietroppeter.github.io/bubble-star/devlog/narry-uses-it/)
- [Decisions](https://pietroppeter.github.io/narry/decisions/)
- [MDN, HTTP caching](https://developer.mozilla.org/en-US/docs/Web/HTTP/Guides/Caching)
