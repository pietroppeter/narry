## One sum, and the procedures it goes through. The two shapes do not fit, so the sum fails inside the CPU backend, and Nim lists every procedure on the way there.
import narry
try:
  discard asarray([1, 2, 3], dtInt8) + asarray([0.5, 0.25])
except ArrayError as e:
  echo e.msg
  echo e.getStackTrace()
