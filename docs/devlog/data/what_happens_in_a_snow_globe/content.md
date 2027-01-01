<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What happens in a snow globe

```yaml
did:
  - {kind: added, part: posts, what: "A snow globe whose water is fifty swirls, which feels how a phone is held"}
```

## Point
A snow globe computed with narry in the browser, which feels how a phone is held. Its water is fifty numbers, one for each of fifty swirls that `svd`, `cholesky`, `inv` and `eigh` find when the page opens.

## Facts
- Pull in the glass = pull of the Earth − push of the hand. A phone reports this sum. An iPhone reports it with the opposite sign of the specification.
- A push stirs nothing (less than 1e-12), because the globe is full and the pressure pushes back. A turn does: the round glass slips past the water, then drags it along.
- The fifty swirls: 105 candidates that stand still at the glass (35 products, three directions); `svd` keeps the 50 mixtures where nothing piles up; `eigh` finds those that fade without changing shape. Moving a fluid with a list of swirls is from de Witt, Lessig and Fiume (2012); the swirls of a ball, as polynomials, are ours.
- The slowest swirls fade at 20.24 (exact 20.191) and 33.402 (exact 33.217): less than one part in a hundred away.
- A flake falls at one speed: weight in water / (16 · viscosity · radius), 5.6 mm a second flat, 1.5 times as fast on its edge.
- Small eddies are guessed with Smagorinsky's rule (1963), not derived. Highest mean height of the snow after a shake: 24% of the ball with them, 8% without, 8% at rest.
- The heap uses position based dynamics, with friction. A flake that touches something and moved less than a tenth of a step's fall stays where it was.
- The first globe was jerky for three reasons: a new random push for each picture, a switch that turned gravity over, and steps as long as the pictures. From picture to picture a flake's movement changed by 119% of its speed; here by 1% (medians).
- A step of 1600 flakes takes 2.2 ms in C and 15.1 ms in JavaScript on Node (less is better); a picture has 16.7 ms, so the page does half a step in each.
- `check.nim` passes on C, JavaScript and Nimony, the new Nim compiler.
- For narry: the Array API standard has no way to add into places with repeats (the gap *Counting into bins*); Nimony refuses an object filled in field by field.

## Terms
- Swirl: a movement of all the water in which nothing piles up and the water at the glass stands still.
- Eddies: swirls too small for the fifty.

## Not known
- The falling formula is for very thick liquids; ours is at the edge (Reynolds number 1.5).
- No real globe was filmed, and the sizes are a guess.
- One phone was tried, an iPhone. Android only with made-up movements on a computer.

## Links
- [Fluid Simulation using Laplacian Eigenfunctions](https://www.dgp.toronto.edu/~tyler/fluids/FluidDynamicsLaplacianEigenfunctions.pdf)
- [Device Orientation and Motion](https://www.w3.org/TR/orientation-event/)
- [Upstream debt](https://pietroppeter.github.io/narry/upstream/)
