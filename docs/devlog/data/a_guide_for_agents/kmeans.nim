## The case kmeans, ported by a helper that had the guide: its first version, which ran on both compilers.
import narry
when defined(nimony): import std/syncio

type Fit = object
  centres, labels, inertia: Array
  steps: int

proc kmeans(X: Array, k, seed: int, steps = 50): Fit {.raises: ArrayError.} =
  let rng = randomState(seed)
  let n = X.shape[0]
  var centres = X[rng.permutation(n)[0 ..< k]]
  var labels = zeros([n], dtInt64)
  var inertia = zeros([1])
  var taken = 0
  for step in 1 .. steps:
    let d = sum((X[_, newaxis, _] - centres[newaxis, _, _]) ^ 2, axis = 2)
    labels = argmin(d, axis = 1)
    inertia = sum(d.pointsAt(arange(n), labels))
    var rows: seq[Array] = @[]
    for j in 0 ..< k:
      let mine = labels == j
      if toBool(any(mine)): rows.add mean(X[mine], axis = 0)
      else: rows.add centres[j]
    let next = stack(rows)
    let moved = max(abs(next - centres))
    centres = next
    taken = step
    if toBool(moved < 1e-9): break
  result = Fit(centres: centres, labels: labels, inertia: inertia, steps: taken)

proc main() {.raises: ArrayError.} =
  let rng = randomState(0)
  let X = concat([rng.randn(40, 2) + asarray([0, 0]),
                  rng.randn(40, 2) + asarray([6, 1]),
                  rng.randn(40, 2) + asarray([-4, 5])])
  let fit = kmeans(X, 3, seed = 1)
  let order = argsort(fit.centres[_, 0])
  echo round(fit.centres[order] * 10000) / 10000
  var counts: seq[Array] = @[]
  for j in 0 ..< 3: counts.add sum(fit.labels == j)
  echo stack(counts)[order], " ", round(fit.inertia * 1000000) / 1000000, " ", fit.steps

try: main()
except ArrayError as e: echo "failed: ", e.msg
