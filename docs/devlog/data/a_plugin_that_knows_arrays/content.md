<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A Nimony plugin that knows arrays

```yaml
did:
  - {kind: found, part: tools, what: "On Nimony a plugin can turn a long formula on arrays into one loop: twelve operations on a million floats become 8.3 times faster"}
```

## Point

Nimony, the new Nim compiler, can hand a module to a plugin, a program that rewrites its code. We wrote one that turns a long formula on narry's arrays into a single loop: twelve operations on a million floats become 8.3 times faster, and no bit of an answer changes.

## Facts

- A first plugin wrote the answer of an operation over an operand that has no name. It works, on a toy vector, but it came too late: since the step *No temporaries* the library counts who holds an array and already does this, on Nimony also for an operand with a name at its last use.
- The second plugin joins operations. An array's dtype, shape and backend are known only when the program runs, so the plugin writes both the loop and the original expression, with a test that chooses.
- It joins `+ - * /`, a minus in front, `x ^ 2` and ten functions of one number, for `float64` arrays of one shape, each in one block of memory, on the CPU backend. Anything else runs as it is written. Looking costs about 39 ns for each expression.
- Nanoseconds an item, lower is better, today / one loop / NumPy. Twelve operations: 101 / 17 / 309 on ten items, 7.0 / 0.84 / 7.0 on a million. Four operations, `1 / (1 + exp(-z))`: 65 / 17 / 160 and 7.7 / 5.6 / 2.9. `a + b * c`: 20 / 21 / 54 and 1.4 / 1.1 / 1.4.
- 55 real formulas have 26 expressions of two operations or more. 15 ran as one loop, and 7 of the others did not because their shapes broadcast.
- The first compilation takes 5 to 12 seconds more. After a change there is no visible difference.
- It can be asked for, with `oneLoop()` in a module, or be on for every program. Nimony has two faults with any module that a plugin has read, even one that changes nothing: a procedure with an empty body stops the compiler, and a template with `let v = e`, `e` untyped, is refused.
- Pietro chose on 25 December 2026 that a module asks for it (decision 0062). On Nim 2 and in a browser the line does nothing.
- If two parts fail, the message can name the other.

## Terms

- Walk: one pass through the memory of the arrays.
- Owner: whoever holds a reference to an array.
- Recording backend: a part of narry that notes the operations and computes them later.

## Not known

- Not tried: `float32`, programs with threads, a newer Nimony.

## Links

- `overfirst.nim`, `joined.nim`, `onepass.nim`, `always.nim`, `measured.json`, `counts.txt`, beside this file
- [Decision 0062](https://pietroppeter.github.io/narry/decisions/#0062-on-nimony-a-module-can-ask-for-one-loop-per-formula)
- [An array nobody can name](https://pietroppeter.github.io/narry/devlog/an-array-nobody-can-name/)
- [What does `a + b * c` cost?](https://pietroppeter.github.io/narry/devlog/what-does-a-plus-b-times-c-cost/)
