<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Every number

```yaml
did:
  - {kind: added, part: functions, what: "vectorize calls a function of one number on each number of an array, as fast as a loop typed by hand"}
```

## Point

`vectorize(f, x)` calls a function written for one number once for each number of an array, and gives an array of the answers. It is as fast as a loop typed by hand. 27 December 2026.

## Facts

- It is for functions where each number needs different work: a choice, or a sum that stops when its terms no longer matter. With arrays, all numbers wait for the slowest, and masks keep count of who is done.
- One, two or three arrays, which broadcast. A plain number can stand for any of them.
- The dtype of the answer is what the function says it gives: a function that gives a bool makes an array of bools.
- One line gives a function a form for arrays under its own name: `proc fare(km: Array): Array = vectorize(fare, km)`.
- `gammainc` on 100,000 numbers, in ns a number, less is better: `vectorize` 44.6 on Nim 2, 60.8 on Nimony, 186 in JavaScript; a loop by hand 44.3, 58.8 and 258; written with arrays 364, 450 and 3,851. SciPy's takes 42.0, and covers more cases than ours, whose `a` goes from 1.1 to 20.
- Times: one Intel Xeon at 2.10 GHz, best of three passes, JavaScript in Node. Why `vectorize` beats the loop there was not looked into.
- The simpler the function, the smaller the gain. A polynomial of four operations takes 2.4 ns with `vectorize` and 0.6 with the operators, which do several numbers with one instruction.
- In Python it is `ny.vectorize`, a decorator as in NumPy. Each call is a call of Python: a bump function takes 251 ns a number, 121 with NumPy's, and 5.9 in Nim.
- The name is NumPy's, JAX's, Numba's and R's. Pietro chose it over `map` (decision 0132).
- The function is a value that the loop calls, not code copied into the loop. A call costs a nanosecond or two, and the function can come from anywhere and hold numbers from around it.
- `vectorize(sin, x)` needed a second form for functions of floats, because Nim has several functions called `sin`.
- `effectsOf` tells Nim 2 to look at which errors the given function raises. Without it, a program that declares its errors could not call `vectorize`.
- `gammainc` has the same bits with `vectorize` and with the loop.
- On a GPU the numbers travel to the processor and back.

## Terms

- `gammainc(a, x)`: the share of the gamma function's integral that lies before `x`.
- Backend: the part of narry that stores the numbers and computes.

## Not known

- Not there: functions of four numbers or more, functions with several answers, and on Nimony functions that can fail.

## Links

- `measured.json`, `bench.nim`, `bench.py` and `measure.sh`, beside this file
- [Which piece of SciPy](https://pietroppeter.github.io/narry/devlog/which-piece-of-scipy/), where this was missed
- [Decision 0132](https://pietroppeter.github.io/narry/decisions/#0132-a-function-of-one-number-over-an-array-is-vectorize)
