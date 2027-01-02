<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Tensors and arrays in Nim: the state of things, and the people

```yaml
did:
  - {kind: found, part: entry, what: "Nim has a good array, Arraymancer, and no interface that lets one function work on several arrays"}
```

## Point

Before writing narry, we read 23 repositories of Nim's array world, their git history and the forum threads where their authors explained themselves. Nim has a good array, Arraymancer. It has no interface that lets one function work on several arrays, and that is what narry is for.

## Facts

- Counted on 23 December 2026 from git history: 7,894 commits, 67% by three people. The first library, linear-algebra by Andrea Ferretti, is of 2015. Most repositories started from 2018 to 2021.
- Arraymancer, by Mamy Ratsimbazafy, 2017: 51,264 lines of Nim, 1,009 commits, 46 people. 486 commits in the first year, 12 in the last two. Datamancer, numericalnim, impulse and scinim use its `Tensor[T]`.
- neo has a vector and a matrix, shaped for BLAS. Arraymancer has one tensor of any rank, with shape, strides and offset, as NumPy. flambeau and nimtorch wrap PyTorch's library.
- Tensorcery (Mamy, 2026) has no element type in its type, because a program that reads a file knows it only when it runs. It is lazy: it computes when a value is read.
- Sizes in the type: tried by both. Ferretti keeps them only as an optional layer of neo; Ratsimbazafy gave them up as friction. A model read from a file has sizes unknown when compiling.
- `b = a`: Arraymancer copied at first, and shares since v0.3.0, because copies of large tensors were too dear.
- Broadcasting: Arraymancer has `+.`; the Array API standard uses `+`.
- Tried with Nim 2.4.4 and Nimony 0.6.5: Arraymancer and manu work on Nim 2; neither compiles to JavaScript (functions that allocate or free memory by hand are missing) nor on Nimony.
- Arraymancer's matrix product compiles and then fails where BLAS is missing.
- Platonic (Jaremy Creechley, May 2023) tried a common interface: 540 lines, 46 commits in a week, no implementation, no user.
- For narry: an interface with an implementation and a user from the first day; a bridge to Arraymancer; sizes stay values; `+` broadcasts; plain Nim first, BLAS by choice; numbers in a `seq`, for JavaScript.
- Pietro's answers, 24 December 2026: the element type is a `dtype` value, so a type outside the list has no place (decision 0011); assignment shares (decision 0014).

## Terms

- SciNim: the organization where many of these packages live (11 of the 23).
- Backend: an array behind narry's interface, its own or another library's.
- Nimony: the new Nim compiler. The pin: the version we test with.
- Concept: in Nim, a list of what a type must be able to do.

## Not known

- Not tried: flambeau, neo, GPUs, Tensorcery.
- Not read: tattletale issue 111, Mamy's 2017 article.

## Links

- Data: `repos.json`, `experiments.json`, with `collect.py` and `experiments.sh`
- Decisions 0002, 0004, 0006, 0008, 0011, 0014
- Forum threads 3214, 10223, 13676, 13917, 14222
