## Visitors, docs/visitors/index.html: how many people read the site, by Plausible, and what is counted. Kept up to date: a change to what the script in the
## head of every page sends (`visitScript` in docs/blocks.nim) changes this page too.
import std/[strformat, strutils]
import nimib
import blocks, library

const dashboard = "https://plausible.io/" & plausibleSite.replace("/", "%2F")

nbInit
nb.doc.filename = docsDir / "visitors" / "index.html"
nb.usePage(section = "Visitors", title = "Visitors · " & libraryName, homeHref = "../",
           description = "How many people read this site, which pages, and where they come from. What is counted, and how to be left out.")

nbTitle "", "Visitors", &"""
How many people read this site, which pages, and where they come from. Everybody can see the count, here or
[on Plausible]({dashboard}), the service that keeps it.
"""

nbToc

nbText: """
The count starts with this page, at the end of December 2026. There is nothing from before.

## The dashboard
"""

when plausibleShared.len > 0:
  nbText &"If there is nothing here, your browser stops Plausible, as ad blockers and some browsers do. The dashboard is also [on Plausible]({dashboard})."
  nbVisitors
  nbText "Press a page, a country or a source to see only its visits. The menu at the top changes the days. The dashboard is made by [Plausible Analytics](https://plausible.io)."
else:
  nbText &"The dashboard is [on Plausible]({dashboard})."

nbText: """
## What is counted

- **A visit to a page**: its address, the page you came from, the kind of browser and device, the country and the city, how far you scrolled and for how long the page was open.
- **A film that you start**: its name, and the page it is on. The short films that play by themselves are not counted.
- **A link to another site, or a file that you download**: its address, when you press it.

[Plausible](https://plausible.io/data-policy) works out the city and the browser from what every request to a website carries, and says that it then throws the request's
IP address away. It uses no cookies, and it cannot tell that somebody who comes back the next day is the same person. The data stays in the European Union.

What you type on this site is never sent: not your comments, and not your programs. A link to a program of the [playground](../playground/) has the program after the `#`
in its address, so the page cuts the address there before it sends it.

The count is lower than the real number, because many ad blockers, and some browsers, stop Plausible's script: who reads with one of them is not counted. Copies of these pages elsewhere are not counted. A film opened by a direct link, outside a page, is not
counted either.

## Leave yourself out
"""

nbInteractive "visitors", "This switch needs JavaScript.", "Whether your visits are counted, from the next page you open. The choice is kept in this browser, and holds for every site at `pietroppeter.github.io`."
nbAppScript "visitors_app.nim"

nbText: &"""
It is there for us too: we open these pages often while we work on them, and would fill the count.

## How it is done

Every page of the site has the same few lines in its head, which `usePage` gives to nimib as the partial `head_other` in
[docs/blocks.nim]({repoUrl}/blob/main/docs/blocks.nim). They run only on the site itself. Why we count, and what we decided about it, is in
[decision 0140](../decisions/#0140-every-page-counts-its-visits-and-the-count-is-public).

Pietro keeps the count of his other sites public too, and some sites of the Nim community:
[public-analytics](https://github.com/pietroppeter/public-analytics) lists them.
"""

nbSave
