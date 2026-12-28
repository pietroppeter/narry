## The numbers the programs start from: those of tools/bench/programs.nim, from the same seeds, as plain seqs. A module of its own,
## because narry and Arraymancer have many names in common.
import narry

proc table*(rows, columns, seed: int): seq[float] {.raises: [ArrayError].} =
  randomState(seed).uniform(-1.0, 1.0, @[rows, columns]).values.f

proc whole*(high, count, seed: int): seq[int] {.raises: [ArrayError].} =
  for x in astype(randomState(seed).randint(0, int64(high), count), dtFloat64).values.f: result.add int(x)
