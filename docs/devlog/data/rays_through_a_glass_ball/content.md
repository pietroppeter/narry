<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Rays through a glass ball

```yaml
did:
  - {kind: found, part: cpu, what: "A long formula loses to a loop, because every step goes through memory"}
  - {kind: rule, part: site, what: "Guideline for side quests: look for a case whose answer is nothing"}
```

## Point

A small ray tracer written with narry keeps all the rays of a picture in tables, one ray in a column, with no loop over rays. Checking that a ball which bends nothing cannot be seen found two mistakes. On a processor a plain loop for each ray is faster than the tables; in a browser the tables are faster than the loop we wrote.

## Facts

- The tracer is about 150 lines. It runs on Nim 2, JavaScript and Nimony, and on four backends.
- A ball bends light on the way in and on the way out. Top and foot change places behind it, so the picture is upside down.
- Rays near the axis meet `n / (2 (n - 1))` radii from the centre; the tracer agrees.
- Straight on, glass mirrors 4% of the light; at the rim, all.
- A second program with loops agreed to the thirteenth digit and had the same two mistakes: the glass was drawn over what stood before it, and the haze started again behind the glass.
- With index 1, Schlick's short formula still mirrors more than half of the light near the rim. Fresnel's gives 0, so we use it.
- Mac, 960 by 1,280, milliseconds, less is better: loop on one core 99, on four threads 31; tables on narry's backend 294, GPU 356, Arraymancer 1,349. The loop is in `float64`, the tables in `float32`.
- Linux, 240 by 320: loop 8.7; tables on narry's backend 35, on Arraymancer 101.
- Why the loop wins: for one picture of 240 by 320 the program with tables makes 1,337 requests, and the backend computes 73,386,075 numbers (956 for each ray, 0.6 nanoseconds each). For most requests it writes a whole new table to memory, and reads it back for the next. The loop keeps one ray in registers, and stops at the first ball that gives shadow.
- What helped the tables: a column for each ray (a row for each takes 3.1 to 4.2 times as long on the Mac, 1.7 to 2.6 on Linux, in `float32`); bending only the rays that meet the glass (more than halves the time); `float32`.
- Node, 240 by 320: tables 435 ms, loop 882. Four fifths of the loop's time is `nimCopy`, which copies small objects.

## Terms

- Backend: the part of narry that holds the numbers and computes.
- Refractive index: how much a material bends light; air 1, water 1.33, glass 1.5, diamond 2.42.
- Registers: the small storage inside the processor itself.

## Not known

- Whether a loop on plain numbers would win in a browser: very likely, not written.

## Links

- `tracer.nim`, `plain.nim`, `check.nim`, `times-*.txt`, `where.txt`, `profile.txt`, here
- [Trace of Radiance](https://github.com/mratsim/trace-of-radiance)
- [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)
