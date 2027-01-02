<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Drawing with distances

```yaml
did:
  - {kind: added, part: posts, what: "A snowy valley drawn from the distance to the nearest thing, by the GPU and again with arrays"}
```

## Point

A landscape can be one function: how far is the nearest thing from this point? A ray may walk that far, then ask again. The reader's GPU draws a snowy valley this way, and narry draws it a second time on arrays: a formula for one point is a formula for an array of points. Arrays are not needed for the first, and not the fastest way to walk rays.

## Facts

- Who draws what: the valley you can move, the reader's GPU, with a WGSL shader and no narry. The maps of distances, narry. The ray from the side, plain Nim. The gray valley, narry on a processor, saved: 153,600 rays in 3.6 s. The landscape is written twice, in WGSL and in Nim.
- `T: FloatOrArray` is a float or an array, so one Nim text takes one point or many.
- `land`: snowman of three balls joined softly, sticks, cones, boxes, and waves for the ground, all put together with the smallest distance.
- A circle is the distance to its middle, less its radius: 0 on the edge, less than 0 inside.
- Outside two shapes, `minimum(a, b)` is the distance to both together, `maximum(a, b)` keeps the overlap, `maximum(a, -b)` cuts the second out of the first. `softJoin` takes a little off the smaller distance where both are close.
- For the ground the function starts from the point's height above it. On a slope that is too long a step, so it takes three quarters of it, and half in the mountains.
- The first shadows had a grain on the snow. A limit on how near another tree could be is right for a step, wrong for a shadow. Now the function gives both: the safe step, and the nearest thing measured.
- A table of points and single points agree to the last bit on narry's two backends. The GPU's, on a stand-in, are within 0.003 meters.
- Of 395,791 steps as long as the distance allows one ended inside something, by 0.01 meters.
- One picture of 21,600 rays, with C, in ms, less is better: a table, every ray asking to the end 1,656; only rays still walking 423; a loop, ray by ray, 273.
- In JavaScript, 5,400 rays: 3,656, 974 and 313.

## Terms

- Signed distance function, SDF: how far a point is from a shape, less than 0 inside.
- Sphere tracing: walking along a ray by steps as long as the distance (John Hart).

## Not known

- The time of a picture during a drag, on a real GPU.
- The landscape in Nim does not compile on Nimony.
- Inigo Quilez's articles were not read: his site's robots.txt turns away a list of AI programs, and Claude is on it.

## Links

- `land.wgsl`, `land.nim`, `shapes.nim`, `march.nim`, `check.nim`, `times.txt`, `gpu.txt`, `iphone.txt`, here
- [Hart's paper](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf)
- [What is a shader?](https://pietroppeter.github.io/narry/devlog/what-is-a-shader/), [Rays through a glass ball](https://pietroppeter.github.io/narry/devlog/rays-through-a-glass-ball/)
