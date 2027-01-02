## The case kmeans, ported by the thread that writes the guide, before there was one: its last version.
import narry
when defined(nimony): import std/syncio

proc kmeans(X: Array; k, seed: int; steps = 50): tuple[centers, labels, inertia: Array; steps: int] {.raises: ArrayError.} =
  let rng = randomState(seed)
  var centers = X[rng.permutation(X.shape[0])[_ ..< k], _]
  var labels = zeros(X.shape[0], dtInt64)
  var d = zeros([1])
  var used = 0
  for step in 1 .. steps:
    used = step
    d = sum((X[_, newaxis, _] - centers[newaxis, _, _]) ^ 2, axis = 2)
    labels = argmin(d, axis = 1)
    var rows: seq[Array] = @[]
    for j in 0 ..< k:
      let mine = labels == j
      rows.add(if toBool(any(mine)): mean(X[mine], axis = 0) else: centers[j])
    let next = stack(rows)
    let moved = max(abs(next - centers))
    centers = next
    if toBool(moved < 1e-9): break
  result = (centers, labels, sum(min(d, axis = 1)), used)

proc main() {.raises: ArrayError.} =
  let rng = randomState(0)
  var parts: seq[Array] = @[]
  for c in [[0, 0], [6, 1], [-4, 5]]: parts.add rng.randn(40, 2) + asarray(c)
  let X = concat(parts)
  let found = kmeans(X, 3, seed = 1)
  let order = argsort(found.centers[_, 0])
  echo round(found.centers[order] * 1e4) / 1e4
  let counts = uniqueCounts(found.labels).counts
  echo counts[order], " ", round(found.inertia * 1e6) / 1e6, " ", found.steps

try: main()
except ArrayError as e: echo e.msg
