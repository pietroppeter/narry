<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Complex numbers, for two compilers and a browser

```yaml
did:
  - {kind: found, part: words, what: "Complex numbers are best stored as pairs of floats, and Nim's std/complex differs from NumPy on 12 of 26 hard cases"}
```

## Point

Research before narry's complex arrays. It proposes to store them as pairs of floats, with NumPy's arithmetic, `2'j` as the spelling, and no order.

## Facts

- Three ways to store were timed, in plain Nim loops without narry, on one Intel machine: pairs (`1 2 3 4`), two buffers (one for each part), objects (`seq[Complex[float]]`).
- On C, objects cost the same as pairs: they are the same bytes. In a browser a product takes 13 ns a number with objects, 2.6 with pairs or two buffers (less is better).
- Two buffers are faster when only one part is read. Pairs are faster for a large Fourier transform on C: 56 ns against 93.
- Speed does not decide between pairs and two buffers. Pairs can be handed to C or Python as they are and need no new kind of buffer. `real(z)` and `imag(z)` are views, as they could be with two buffers.
- On 26 hard cases, Nim 2's `std/complex` differs from NumPy on 12. Among the reasons: it squares large numbers when it divides, and its `sqrt` ignores the sign of a zero. So narry ports NumPy's arithmetic instead.
- NumPy's own product changes with the processor: 30% of 4,096 random `complex128` products end in other digits when the fused multiply-add (one rounding for `x * y + z`, not two) is switched off. One part can be 96 units in the last place away, but the whole number moves by at most 1 epsilon of its modulus. So the tolerance is about the whole number.
- Without that instruction NumPy's product is the textbook formula to the bit. The values are stored that way, and narry must stop the C compiler from fusing (`-ffp-contract=off`). In a browser `complex64` must be rounded after each operation.
- `2'j` works on the three targets. `x + 1j * y` gives nan when `y` holds infinity, so `complex(x, y)` is needed too.
- NumPy orders complex numbers by real part, then imaginary part. narry refuses: `z < w`, `max(z)` and a cast to a real dtype fail.
- NumPy sums complex and real arrays in different orders, so the last digits differ.
- Pietro said yes to `2'j` and to no order.

## Terms

- Branch cut: the line where a function such as `sqrt` jumps from one answer to the other. The sign of a zero says on which side of it a number is.
- Epsilon: the gap between 1 and the next float.
- Referee: the tool that compares narry with stored answers of NumPy.

## Not known

- The speed of `complex64`; anything on ARM; any browser but Chromium.
- Why the `*` of `std/complex` is slow on C under Nim 2.

## Links

- Decision 0052 in `docs/decisions/`; the step *Complex numbers* on the roadmap.
