## The living pages of the site: a line here gives a page its card on the home page and its line in `llms.txt`, so the two cannot disagree.
import blocks

type
  SitePage* = object
    ## A living page of the site: one entry here gives it its card on the home page and its
    ## line in `llms.txt`, so the two cannot disagree.
    group*: string      ## the question a reader brings: Play with it, Use it, Follow the work, How it is made
    title*, href*, what*: string
    kind*: NoteKind     ## the colour of its card

const sitePages* = [
  SitePage(group: "Play with it", title: "Side quests", href: "side-quests/", kind: nkWarning,
           what: "Things made with narry, to play with, to listen to or to read: snow globes, rainbows, old songs, the history of arrays."),
  SitePage(group: "Play with it", title: "Playground", href: "playground/", kind: nkWarning,
           what: "Change a few lines of Python and run them in the page: a snow crystal, the game of life, a drum. Nothing to install, and what you make can be sent as a link."),
  SitePage(group: "Use it", title: "User guide", href: "guide/", kind: nkNim,
           what: "Where to start: make an array, read and change it with brackets, compute with operators and functions, and why the syntax is what it is. Its examples run on Nim 2, on JavaScript and on Nimony."),
  SitePage(group: "Use it", title: "For agents using narry", href: "for-agents/", kind: nkNim,
           what: "What a coding agent reads before it writes a program with narry: how to work, what stops a program, and how to port one from NumPy."),
  SitePage(group: "Use it", title: "Reference", href: "api/", kind: nkNim,
           what: "Every name narry exports, with its signature and a small example, read from the source."),
  SitePage(group: "Use it", title: "narry in Python", href: "in-python/", kind: nkNim,
           what: "The Python package: the names of the standard, arrays shared with NumPy, and scikit-learn on top of it."),
  SitePage(group: "Use it", title: "Coverage map", href: "coverage/", kind: nkNim,
           what: "Every function of the Array API standard, where narry stands on it, and the cases NumPy answered."),
  SitePage(group: "Use it", title: "Backends", href: "backends/", kind: nkNim,
           what: "Where an array's numbers live: the backends there are, what each can do, and how a program adds its own."),
  SitePage(group: "Use it", title: "Benchmark", href: "benchmark/", kind: nkNim,
           what: "How long every operation takes beside NumPy, on Nim 2, on Nimony and in JavaScript, and how that is measured."),
  SitePage(group: "Follow the work", title: "Devlog", href: "devlog/", kind: nkReference,
           what: "Every step, explained: research, the library itself, tooling, performance, prose, the look and side quests."),
  SitePage(group: "Follow the work", title: "Changelog", href: "changelog/", kind: nkReference,
           what: "Every change to narry, release by release: what is new for a program, and every pull request, with a search."),
  SitePage(group: "Follow the work", title: "Roadmap", href: "roadmap/", kind: nkReference,
           what: "The phases, their steps, who is working on each and when each is done."),
  SitePage(group: "Follow the work", title: "Ideas", href: "ideas/", kind: nkReference,
           what: "What we could do and have not started, for the library, for fun and for this site: where each idea comes from, and what speaks for it and against it."),
  SitePage(group: "Follow the work", title: "Visitors", href: "visitors/", kind: nkReference,
           what: "How many people read this site, which pages, and where they come from: the count is public. What is counted, and how to be left out."),
  SitePage(group: "Follow the work", title: "How to review a page", href: "review-a-page/", kind: nkReference,
           what: "Every page of this site can be commented on with Bubble Star, in writing or by voice. How to do it, and where to send your comments."),
  SitePage(group: "How it is made", title: "How agents build narry", href: "how-agents-build-narry/", kind: nkDone,
           what: "For people: who does what, one change followed from a question to the site, the mistakes behind the rules, and who decides."),
  SitePage(group: "How it is made", title: "Architecture", href: "architecture/", kind: nkDone,
           what: "How narry is built up: its goals in order, its parts and what each may use, a few calls followed through them, and our own words explained."),
  SitePage(group: "How it is made", title: "AGENTS.md, the rules for agents", href: "agents/", kind: nkDone,
           what: "The file AGENTS.md, word for word: the instructions that a coding agent reads before it works on narry itself. Long, and written for agents."),
  SitePage(group: "How it is made", title: "Decisions", href: "decisions/", kind: nkDone,
           what: "The design choices behind narry: for each one, what we chose, why, and what follows from it."),
  SitePage(group: "How it is made", title: "Human decisions", href: "human-decisions/", kind: nkDone,
           what: "Coding agents write narry and Pietro directs them. This is the list of what Pietro decided, and of what was left to the agents."),
  SitePage(group: "How it is made", title: "Effort", href: "effort/", kind: nkDone,
           what: "What each release of narry took: the tokens the coding agents used, and the hours of attention Pietro gave. Counted again after each release."),
  SitePage(group: "How it is made", title: "Weight", href: "weight/", kind: nkDone,
           what: "What you download to use narry or to read this site: the installs, the repository and the home page, weighed again after each release."),
  SitePage(group: "How it is made", title: "How side quests work", href: "about-side-quests/", kind: nkDone,
           what: "A side quest is a post that plays with narry, or tells a piece of the history of arrays. How we choose them, and what we learned from the ones that are done."),
  SitePage(group: "How it is made", title: "Nim 2 and Nimony", href: "two-compilers/", kind: nkDone,
           what: "narry compiles with Nim 2 and with Nimony, the new Nim compiler. Where the two behave differently, and what narry does there."),
  SitePage(group: "How it is made", title: "Upstream debt", href: "upstream/", kind: nkDone,
           what: "Fixes and small pieces of code written for narry that would be more useful inside another project, such as Nim, nimib or Arraymancer."),
  SitePage(group: "How it is made", title: "Switches", href: "switches/", kind: nkDone,
           what: "The options you can give the compiler to change how narry is built, and which combinations we test."),
  SitePage(group: "How it is made", title: "The look", href: "look/", kind: nkDone,
           what: "The colours, the typefaces and every piece the pages are made of, each at work: notes, tables, pictures, and the sliders and buttons of the figures."),
  SitePage(group: "How it is made", title: "How the home page is made", href: "home-page/", kind: nkDone,
           what: "The band of moving squares at the top of the home page: what was decided about it, and how a square or a film is made."),
]
  ## The living pages, in the order of the home page. A new living page adds its line here.
