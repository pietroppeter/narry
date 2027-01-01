## narry: an array for Nim and Nimony, with the functions of the Array API standard and
## NumPy's values.
##
## Where to read more:
##
## - the user guide, https://pietroppeter.github.io/narry/guide/ (as Markdown: the same address with `index.md` at its end)
## - for a coding agent: what differs from NumPy and the map of the docs, https://pietroppeter.github.io/narry/llms.txt, and how to
##   work with narry, https://pietroppeter.github.io/narry/for-agents/index.md
## - the README, beside this file in the installed package.
##
## The entry point. An array is one type, `Array`; what it holds is its dtype and where its
## numbers live is its backend, both values (decisions 0011 and 0015). This file and everything
## it imports compile on Nim 2.4, on Nimony and with `nim js` (decisions 0002 and 0008).

import narry/[version, dtypes, complexnumbers, values, scalars, shapes, reshaping, ops, backend, functions, linalg, decompositions, fourier, limits, operators, withnumbers, brackets, everynumber, random]
import narry/compat/[failing, single, printing, inplace]
export version, dtypes, complexnumbers, values, scalars, shapes, reshaping, ops, backend, functions, linalg, decompositions, fourier, limits, operators, withnumbers, brackets, everynumber, random, failing, single, printing, inplace
