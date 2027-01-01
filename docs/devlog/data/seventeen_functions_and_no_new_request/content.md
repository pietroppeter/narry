<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Seventeen functions and no new request

```yaml
did:
  - {kind: added, part: functions, what: "Seventeen functions to make, rearrange and search arrays and to treat them as sets"}
  - {kind: fixed, part: cpu, what: "Joined arrays lie in memory in NumPy's order"}
```

## Point

narry has seventeen more functions of the Array API standard, for making, rearranging, searching arrays and treating them as sets. All are written with requests the backends already answered, so no backend changed its list. A mistake in the memory order of joined arrays was found and corrected. True of 25 December 2026.

## Facts

- New: `eye`, `tril`, `triu`, `meshgrid`, `broadcastShapes`, `broadcastArrays`, `moveaxis`, `unstack`, `roll`, `tile`, `uniqueAll`, `uniqueCounts`, `uniqueInverse`, `isin`, `takeAlongAxis`, `tensordot`, `vecdot`. `asarray`, `flip`, `diff` and `where` take more.
- 2,264 new cases from NumPy pass on Nim 2, Nimony and JavaScript, on the CPU backend and the tape. The bits are NumPy's, except in some cases of `tensordot` (at most 2 units in the last place away) and `vecdot` (1).
- `tile` stretches new axes of length 1 (stride 0, no copy), then writes once with a reshape.
- `takeAlongAxis` computes the place of each item in the array read as one row, then uses `take`. Indices first go through `take` on 0, 1, 2, ..., so one outside the axis fails and does not give a wrong number; a negative one counts from the end.
- `isin` sorts the second array and looks where each item would go. A NaN is in nothing, as in NumPy.
- The `unique` functions sort (with a stable sort, so the first place is right) and walk once, on numbers read out of the backend. All four answer sorted; NumPy's `unique_values` answers in the order of a hash table.
- `tensordot` and `vecdot` are matrix products after moving axes and reshaping.
- A joined array was always written row by row, where NumPy keeps the order of the parts in memory. That order can change the last digit of a later sum. 200 random joins and rolls, added to 500 other operations, showed it.
- `concat` in NumPy decides the order from the outermost axis, an elementwise operation from the innermost. `joinedOrder` in the CPU backend has the rule, and all 700 strides match.
- `roll` joins an empty third slice, because an axis of length 1 says nothing about the order in memory and one of length 0 does.
- Several arrays go in as a list, `meshgrid([x, y])`, and come back as a seq; answers of different kinds are a tuple with the standard's names (decision 0051). Pietro prefers the brackets.

## Terms

- Request: something the functions ask of a backend, the part that stores the arrays and computes.
- Tape: the backend that records requests and runs them when the numbers are read.

## Not known

- How fast any of it is: not measured.
- `from_dlpack` waits for the C interface.

## Links

- `referee.txt`, beside this file
- [Decision 0051](https://pietroppeter.github.io/narry/decisions/)
- [What the formulas waited for](https://pietroppeter.github.io/narry/devlog/what-the-formulas-waited-for/), the memory order of the other operations
