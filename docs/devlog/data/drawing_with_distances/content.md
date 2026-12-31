<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Drawing with distances

## Point

A landscape can be one function: how far is the nearest thing from this point? A ray may walk that far without looking, then ask again. The reader's GPU draws a snowy valley this way, and so does narry: a formula for one point is a formula for a table of points.

## Facts

- A circle is the distance to its middle, less its radius: 0 on the edge, less than 0 inside.
- Outside two shapes, `minimum(a, b)` is the distance to both together, `maximum(a, b)` keeps the overlap, `maximum(a, -b)` cuts the second out of the first. `softJoin` takes a little off the smaller distance where both are close.
- For the soft join the formula may give a little less than the true distance.
- A ray that skims past an edge takes many short steps: the loop has a limit.
- Facing, shadow and half shadow come from the same function.
- For the ground the function starts from the point's height above it. On a slope that is more than the distance, so a step is three quarters of the height near by and half of it in the mountains.
- The first shadows had a grain on the snow. The smaller of the nearest thing measured and how near another tree could be is safe for a step, wrong for shadow. Now the function answers with two numbers: how far a step may go, and the nearest thing that was measured.
- A table of points and single points agree to the last bit on narry's two backends. On SwiftShader, a stand-in for a GPU, half of 4,096 distances are within 0.000004 metres of narry's, and all within 0.003.
- Of 395,791 steps as long as the distance allows, each in one random direction, one ended inside something, by 0.01 metres.
- One picture of 21,600 rays, with C, in ms, less is better: a table, every ray asking to the end 1,656; only rays still walking 423; a loop, ray by ray, 273.
- In JavaScript, a smaller picture of 5,400 rays: 3,656, 974 and 313.
- iPhone: the fine picture in 140 to 170 ms.

## Terms

- Signed distance: how far a point is from a shape, less than 0 inside.
- Sphere tracing: walking along a ray by steps as long as the distance (John Hart).
- Shader: the program that a GPU runs for each pixel.

## Not known

- The time of a picture during a drag, on a real GPU.
- The landscape in Nim does not compile on Nimony.
- Inigo Quilez's articles were not read: his site asks AI programs to stay out.

## Links

- `land.wgsl`, `land.nim`, `shapes.nim`, `march.nim`, `check.nim`, `times.txt`, `gpu.txt`, `iphone.txt`, here
- [Hart's paper](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf)
- [Quilez's articles](https://iquilezles.org/articles/)
- [What is a shader?](../../what-is-a-shader/), [Rays through a glass ball](../../rays-through-a-glass-ball/)
