<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Whole numbers in a browser

```yaml
did:
  - {kind: faster, part: solvers, what: "In JavaScript eigh takes 29 ms in place of 48, and svd 51 in place of 78, on tables of side 200"}
```

## Point

In JavaScript, `eigh` and `svd` lost much of their time because the engine had taken the places in a table for floats. Telling it once, before a loop starts, that they are whole fixes it, with the same bits in every answer. On C two classic ways to go faster were tried and left out.

## Facts

Times are milliseconds, the best of many calls, tables of 200 by 200, one thread. JavaScript is Node (V8). Lower is faster.

- JavaScript, before and after: `eigh` 48 to 29, `svd` 78 to 51, `eig` 251 to 201, `eigvals` 102 to 82, `eigvalsh` 9.9 to 8.0, `svdvals` 18 to 14.
- The cause: V8 writes code for small whole numbers, which it calls Smi. A place kept in an object field that once held a number that is not a small whole one may be kept as a float. Then the loop converts it for each number it reads. `node --trace-deopt` prints *not a Smi*.
- The fix: `asPlace(x)`, which is `x | 0` in JavaScript and nothing on C. A `Grid` calls it on its sizes when it is made, and the three main loops call it as they start.
- In the first trial, by hand in the JavaScript, the turns of `eigh` went from 36 ms to 14.
- The gain depends on what the program ran before. In our benchmark `eigh` gained only about a tenth, so the problem went unseen.
- The matrix product, `solve`, `cholesky` and the Fourier transforms never make V8 print *not a Smi*. `asPlace` in the walk of the elementwise loops changed nothing, and was taken out.
- C, 32 mirrors at once (LAPACK's way): `qr` 1.24 times as fast at 200 rows and 1.67 at 800; `eigh` and `svd` hardly change at 200 and 800; a table of 1000 by 20 gets slower, and so does JavaScript. Left out, and kept as `mirrors_in_blocks.patch`.
- C, two turns at once: 0.35 ns a number instead of 0.44 with gcc, 0.65 instead of 0.44 with clang. Strips of 8 kept in registers: the opposite, 0.58 and 0.34. Left out (decision 0088).
- Borrowing fast code was already decided against (decision 0093): three to five times slower than NumPy is accepted.

## Terms

- **Mirror**: a reflection of the table that puts zeros in a column.
- **Turn**: a rotation of two rows by an angle that makes one number zero.
- **Place**: the index of a number in the row that holds a table.

## Not known

- Firefox and Safari were not timed.
- A method for `eigh` that cuts the problem in halves (LAPACK's `dsyevd`) was not tried.

## Links

- V8 on small whole numbers and floats: https://v8.dev/blog/react-cliff
- Decisions: https://pietroppeter.github.io/narry/decisions/
