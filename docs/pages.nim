## The living pages of the site: a line here gives a page its card on the home page and its line in `llms.txt`, so the two cannot disagree.
import blocks

type
  SitePage* = object
    ## A living page of the site: one entry here gives it its card on the home page and its
    ## line in `llms.txt`, so the two cannot disagree.
    group*: string      ## the question a reader brings: Get inspired to play, Use it, Follow the work, How it is made
    title*, href*, what*: string
    kind*: NoteKind     ## the colour of its card

const sitePages* = [
  SitePage(group: "Get inspired to play", title: "Side quests", href: "side-quests/", kind: nkWarning,
           what: "Things made with narry, to play with, to listen to or to read: snow globes, rainbows, old songs, the history of arrays."),
  SitePage(group: "Get inspired to play", title: "Playground", href: "playground/", kind: nkWarning,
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
           what: "Every step, explained: research, the library itself, tooling, performance and side quests."),
  SitePage(group: "Follow the work", title: "Roadmap", href: "roadmap/", kind: nkReference,
           what: "The phases, their steps, who is working on each and when each is done."),
  SitePage(group: "How it is made", title: "Decisions", href: "decisions/", kind: nkDone,
           what: "Every choice a later session could make another way, short and dated."),
  SitePage(group: "How it is made", title: "Human decisions", href: "human-decisions/", kind: nkDone,
           what: "What Pietro decided while agents built the library: each decision in two lines, with its kind and how much of it was his."),
  SitePage(group: "How it is made", title: "How side quests work", href: "about-side-quests/", kind: nkDone,
           what: "The guidelines for the playful and historical detours beside the roadmap, and the ones planned."),
  SitePage(group: "How it is made", title: "Nim 2 and Nimony", href: "two-compilers/", kind: nkDone,
           what: "What we found that differs between the two compilers, and what narry does about each."),
  SitePage(group: "How it is made", title: "Upstream debt", href: "upstream/", kind: nkDone,
           what: "What narry carries and another project could have: nimib, the two compilers, Arraymancer, SciPy. What each is, and where it stands."),
  SitePage(group: "How it is made", title: "Switches", href: "switches/", kind: nkDone,
           what: "The compile switches the library reads, and the combinations that are tested."),
  SitePage(group: "How it is made", title: "For agents building narry", href: "agents/", kind: nkDone,
           what: "The working rules of the repository, as the coding agents that build the library read them."),
]
  ## The living pages, in the order of the home page. A new living page adds its line here.
