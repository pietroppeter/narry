## The operators for an operand without a name, as they were on 25 December 2026: a part of src/nimarray/operators.nim at
## commit 1bd9e4b. The post shows some of it from here; nothing compiles this file.

when ownersAreCounted and not handedOver:
  # Nim 2 on C. The same four operators once more, for an operand that is written as a call:
  # `Given{call}` matches `b * c` and `sqrt(b)`, and not `b`, `box.b`, `bs[0]`, or a procedure
  # that answers `lent Array`. So the operand has no name, and only then may it be written over.
  # The last parameter is never given: it makes these procedures of another type, so that `+` as
  # a value (`let plus: proc (x, y: Array): Array = `+``) is still the one above.
  # The operand is given (`sink`), so that in a chain only its answer holds the numbers when the next
  # operator asks. `sink` is safe on an operand that has no name.
  type Given = sink Array
  template overACall(symbol, op: untyped) =
    proc symbol*(x1: Given{call}; x2: Given{call}; unnamed: bool = true): Array = reusing(op, x1, x2, true, true)
    proc symbol*(x1: Given{call}; x2: Array; unnamed: bool = true): Array = reusing(op, x1, x2, true, false)
    proc symbol*(x1: Array; x2: Given{call}; unnamed: bool = true): Array = reusing(op, x1, x2, false, true)
    proc symbol*(x1: Given{call}; x2: float; unnamed: bool = true): Array = reusing(op, x1, beside(op, x1, x2), true, true)
    proc symbol*(x1: Given{call}; x2: int; unnamed: bool = true): Array = reusing(op, x1, beside(op, x1, x2), true, true)
    proc symbol*(x1: float; x2: Given{call}; unnamed: bool = true): Array = reusing(op, beside(op, x2, x1), x2, true, true)
    proc symbol*(x1: int; x2: Given{call}; unnamed: bool = true): Array = reusing(op, beside(op, x2, x1), x2, true, true)

  overACall(`+`, bAdd)
  overACall(`-`, bSubtract)
  overACall(`*`, bMultiply)
  overACall(`/`, bDivide)
