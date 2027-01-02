## devlog: 2 Jan 2027 13:50 tool.32 | A search for every page of this site | The bar at the top of every page has a magnifier now. It finds posts, pages, decisions and the functions and other names of the library by a few letters, also when a word is misspelled. How a site made only of files can answer a search.
## kind: tooling
import std/[base64, json, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("docs/search.nim")
nb.builtWith("docs/search_app.nim")

const data = currentSourcePath().rsplit('/', maxsplit = 1)[0] & "/data/a_search_for_every_page/"
let m = parseFile(data & "measured.json")
proc n(key: string): string = insertSep($m[key].getInt, ',')
proc kb(key: string): string = $(m[key].getInt div 1000) & " KB"

proc phone(name, label: string): string =
  """<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 390 760" role="img" aria-label="""" & label & """"><image width="390" height="760" href="data:image/webp;base64,""" &
    encode(readFile(data & name)) & """"/></svg>"""

nbText: &"""
## What you can find

On 2 January 2027 Pietro, who makes narry, an array library for Nim, wanted to send one of our posts to a discussion on a forum. The post tells how lengi, a program that checks how other programs use memory, found a leak in narry. This site had no search, so he could find it only by knowing where it was.

Now every page has a magnifier in the bar at the top. Press it, or the key `/`, and type a few letters. The search looks through {n"posts"} posts, {n"pages"} pages that are kept up to date, {n"decisions"} records of decisions, and {n"names"} entries of the Reference, the page that lists the names narry gives to a program, such as the function `svd`. This is what it shows for `langhi`, which is how the dictation of a phone wrote *lengi*:
"""

nbSvg(phone("langhi.webp", "The window of the search on a phone: langhi is typed, the window says that no page has it and that some have lengi, and the post on lengi is the first result"),
  "The search at the size of a phone. No other page has the word langhi, so the search takes the closest words that the site does have, and says so. This post has it, so we left that one word out of the search: otherwise it would find this post, and the example would stop working.")

nbHowMade """
The program `browser.mjs`, in the fold at the end of this page, opens the built site in Chromium at the size of a phone, presses the magnifier, types the word and takes the picture. It also tries about twenty other searches: for about half of them it checks exactly which result comes first, and for the others only its kind, or that there is one.
"""

nbText: """
A result is a title, with a sentence or two on what it is about or, for a decision, the first sentences of its reasons. For a post or a page there are up to two links under it, to the sections that say the most about the words typed. The buttons above the results keep only the posts, the pages, the decisions or the names.

## A list of words, each with its places

The site is made of files that GitHub sends to whoever asks for them. We have no program on a server that could receive a question and answer it. So the search has to run in the reader's browser, and the browser needs something smaller than all the pages to search in.

That is an **index**, like the one at the end of a book: for each word, the places where it stands. Here is a small one, for three sentences. `searchWords`, from the search itself, cuts a text into words, and the code notes the number of each sentence, counted from 0, beside the words it has. The code is in Nim, as the search is:
"""

nbCode:
  import std/tables
  import ../search_words

  let sections = ["lengi finds a leak", "the leak was 32 bytes", "svd of a table"]
  var index: OrderedTable[string, seq[int]]
  for place, text in sections:
    for word in searchWords(text):
      index.mgetOrPut(word, @[]).add place

  for word, places in index: echo word, " ", places

nbText: &"""
To search for *leak lengi*, the program takes the places of both words, 0 and 1 for *leak* and 0 for *lengi*, and keeps the sentence that has both: sentence 0. It does not read the sentences again.

The real index works the same way. When the site is built and all its pages are ready, a program reads them, cuts them into sections at their headings, and notes for each word the sections that have it. It finds {n"sections"} sections and {n"words"} different words. A new post is in the search because it is a page: nobody adds it by hand.

{n"common"} words, such as *the* and *array*, are in more than half of the posts and pages. They do not help to choose, so the index has them in a list without places. Searched together with other words, they exclude nothing: *array* and *leak* gives what *leak* gives, in an order that prefers a title with *array*. Searched alone, such a word finds only the pages that have it in a title, a description or a heading.

## What a reader downloads

The index is about {kb"index_sent"} when it is compressed for the download, and the program that searches is about {kb"program_sent"}. We compressed the two files here to know it, and did not measure what GitHub sends. That is too much to add to every page for a button that most readers may never press. So a page asks for both only when the search is opened for the first time. Until then it has the button and a few lines of script.

One detail is for iPhones. An iPhone shows its keyboard only when the page puts the cursor in a text field in direct answer to a press. If the field came with the program, a moment later, the keyboard would stay down. So those few lines make the window and its field at once, and the program fills in the results when it arrives.

The index is small because it says only which sections have a word, and not where in the section. So a result cannot show the sentence around the word. What a reader types is never sent anywhere, because the whole search happens in the browser.

## Which result comes first

A post, a page, a decision or a name is a result when it has all the words typed, or longer words that start with them: `uniq` finds the function `uniqueValues`. In a title the letters can also be in the middle of a word. The words typed can be in different sections of a page. Then each result gets points. Its best section counts whole, and the others a little:

- most for a title that is exactly what was typed, so `svd` gives the function `svd` first, and the posts about it after the functions;
- fewer for a word of the title, then of the sentence that says what a page is about, then of a section's heading;
- for a word in the text, more when few sections of the site have it. *lengi* is in few sections, so a section that has it is probably about it. *strides*, a word for how an array lies in memory, is in many more, and having it says less.

When no page has a word, the search counts how many letters must be added, removed or changed to turn it into each word of the site. Two neighbors that changed places count as one change. From *langhi* to *lengi* it takes two: *a* becomes *e*, and the *h* goes. It accepts one change in a word of three or four letters, and two in a longer one. Then it searches for the closest words in place of the one typed, three at most.

## What was checked, and what was not

- `browser.mjs`, the program that took the picture, makes its searches at 390 pixels of width, as on a phone. It also tries the keys (`/` opens the window, the arrows go through the results, Enter opens one, Escape closes it) and the buttons. For three searches, in the light and in the dark mode, it checks that no result is wider than the window. We run it by hand, after a change to the search.
- The bar has five icons now. They stand a little closer together on a phone, so that the longest name of a page, *Nim 2 and Nimony*, still fits beside them at that width. `browser.mjs` checks this too.
- The first version broke the figures of a page that move or answer a press, such as the band of squares on the home page, once the search was opened. The search and the figures are Nim programs compiled to JavaScript, and both put functions with the same names on the page. Now the search keeps its names to itself, and `browser.mjs` checks that it replaces none.
- Not tried: a real phone. The window is made so that the keyboard of an iPhone comes up by itself, and nobody has seen it do so yet.
- Not tried: [Pagefind](https://github.com/Pagefind/pagefind), a search made for sites like this one. We wrote our own because this site already has interactive figures written in Nim and compiled to JavaScript. A search written the same way needs no tool that the site does not use already. We cannot say which of the two finds better.
"""

nbNote("""
Is the magnifier in the right place, between the icon of the contents and the one of Bubble Star, with which a reader comments on a page? It makes the bar fuller on a phone. The other way is a page of its own for the search, linked from the home page. The choice, which waits for your yes, is written in [decision 0152](../../decisions/#0152-the-search-of-the-site-runs-in-the-reader-s-browser-from-an-index-made-with-the-pages).
""", nkQuestion, "For Pietro")

nbText: """
## What this changes for narry

- Every page has the search, so a post can be found without knowing where it is.
- A link can lead straight to one name of the [Reference](../../api/), such as [the one to `uniqueValues`](../../api/#narry-functions.uniqueValues). Before, a link could lead only to the section that the name is in.
- The program `tools/stage.nim` copies the framework of this site into a new repository, for the site of another library. It copies the search too.
- The page [The look](../../look/#the-bar-at-the-top), which shows the parts that the pages are made of, lists the new icon.

## Sources

- The post that started it: [A memory checker, and the bytes a failure kept](../a-memory-checker/).
- The post that proposed a search for this site: [Docs that agents can read](../docs-for-agents/), on documentation for AI agents. It compared this site with what Great Docs, a tool that makes documentation sites, gives a reader.
- [Pagefind's README](https://github.com/Pagefind/pagefind#readme).
"""

nbSave
