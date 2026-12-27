## The guide's examples on what happens when an array function cannot do what was asked.
import narry

let table = reshape(arange(12), [3, 4])

# ---- catch
try:
  echo table + asarray([1, 2, 3])
except ArrayError as e:
  echo "it failed: ", e.msg

# ---- kind
let twins = asarray([[1.0, 2.0], [2.0, 4.0]])      # the second row is twice the first
try:
  echo inv(twins)
except ArrayError as e:
  if e.kind == aeNoAnswer: echo "no inverse, so the nearest thing: ", round(pinv(twins) * 100.0) / 100.0
  else: echo "the program is wrong: ", e.msg

# ---- ask
echo fails(table + asarray([1, 2, 3]))
echo fails(table + asarray([1, 2, 3, 4]))
