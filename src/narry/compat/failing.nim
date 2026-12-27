## What happens when an array function is given something it cannot work with: two shapes
## that do not fit, a dtype the function is not defined for, arrays on two backends.
##
## A failure raises `ArrayError`, with a message, on Nim 2 (C and JavaScript) and on Nimony:
## what a Python user expects (decision 0019). When the call was right and the numbers have no
## answer, it is a `NoAnswerError`, which is an `ArrayError` too (decision 0126). A compatibility module (decision 0006), because
## the two compilers do it differently. On Nim 2 any procedure may raise. On Nimony a
## procedure that raises says so, and so does every procedure that calls it, up to the one
## that catches: in the library that is the pragma `canFail` (`compat/canfail.nim`), and in a
## program it is `{.raises: ArrayError.}` or a `try`.
##
## A program that does not want that builds with `-d:narryStop`: a failure then stops the
## program with its message, as an index out of range does, and nothing has to be marked.
## Every check also has a twin that answers instead of failing (`promote` for `resultType`).

const failuresCanBeCaught* = not defined(narryStop)
  ## Whether a program can catch a failure of narry: true, unless it was built with
  ## `-d:narryStop`, where a failure stops the program.

when defined(nimony):
  import std/syncio   # Nimony's `quit` lives here

  type
    ArrayError* = ref object of Exception
      ## The error narry raises. Its message (`msg`) says what did not fit.
    NoAnswerError* = ref object of ArrayError
      ## The call was right, and these numbers have no answer. It is an `ArrayError` too.
else:
  type
    ArrayError* = object of CatchableError
      ## The error narry raises. Its message (`msg`) says what did not fit: two shapes, a dtype, an index. The program asked for
      ## something that cannot be, and has to change. `NoAnswerError` is the one that is about the numbers instead, and catching
      ## `ArrayError` catches it too.
      ##
      ## ```nim
      ## try:
      ##   echo ones([2, 3]) + ones([2, 2])
      ## except ArrayError:
      ##   echo "two shapes that do not fit"
      ## ```
      ## ```text
      ## two shapes that do not fit
      ## ```
    NoAnswerError* = object of ArrayError
      ## The call was right, and these numbers have no answer: a table with no inverse (`inv`, `solve`), one that is not positive
      ## (`cholesky`), eigenvalues that were not found. Other numbers would do, so a program can catch this one and go another way,
      ## while a mistake in the call is still seen. NumPy's `LinAlgError` is the closest thing: it is raised for a wrong shape too,
      ## where this one is not.
      ##
      ## ```nim
      ## let table = asarray([[1.0, 2.0], [2.0, 4.0]])
      ## try:
      ##   echo inv(table)
      ## except NoAnswerError:
      ##   echo round(pinv(table) * 100) / 100
      ## ```
      ## ```text
      ## [[0.04, 0.08], [0.08, 0.16]]
      ## ```

include canfail

when defined(narryStop):
  proc fail*(msg: string) {.noreturn.} =
    ## Fails with a message: stops the program (`-d:narryStop`).
    quit("narry: " & msg)

  proc failNoAnswer*(msg: string) {.noreturn.} =
    ## Fails because the numbers have no answer: stops the program (`-d:narryStop`).
    quit("narry: " & msg)

  template fails*(expression: untyped): bool =
    ## With `-d:narryStop` a failure cannot be caught, so the expression is not run: the
    ## answer is always true, and the same test without the switch is the one that checks.
    true

  template refuses*(statement: untyped): bool =
    ## `fails`, for a statement. With `-d:narryStop` it is not run: the answer is true.
    true
else:
  when defined(nimony):
    proc fail*(msg: string) {.noreturn, canFail.} =
      ## Fails with a message: raises `ArrayError`.
      raise ArrayError(msg: msg)

    proc failNoAnswer*(msg: string) {.noreturn, canFail.} =
      ## Fails because the numbers have no answer: raises `NoAnswerError`.
      raise NoAnswerError(msg: msg)
  else:
    proc fail*(msg: string) {.noreturn.} =
      ## Fails with a message: raises `ArrayError`, or stops the program with
      ## `-d:narryStop`. Every failure of the library goes through here.
      ##
      ## ```nim
      ## try:
      ##   fail("two shapes that do not fit")
      ## except ArrayError as e:
      ##   echo e.msg
      ## ```
      ## ```text
      ## two shapes that do not fit
      ## ```
      raise (ref ArrayError)(msg: msg)

    proc failNoAnswer*(msg: string) {.noreturn.} =
      ## Fails because the numbers have no answer, where the call was right: raises
      ## `NoAnswerError`, or stops the program with `-d:narryStop`.
      ##
      ## ```nim
      ## try:
      ##   failNoAnswer("a table with no inverse")
      ## except NoAnswerError as e:
      ##   echo e.msg
      ## ```
      ## ```text
      ## a table with no inverse
      ## ```
      raise (ref NoAnswerError)(msg: msg)

  template fails*(expression: untyped): bool =
    ## Whether computing the expression fails with an `ArrayError`. For tests. With
    ## `-d:narryStop` it does not run the expression and answers true.
    ##
    ## ```nim
    ## echo fails(resultType(dtUint64, dtInt8))
    ## echo fails(resultType(dtUint8, dtInt8))
    ## ```
    ## ```text
    ## true
    ## false
    ## ```
    var failed = false
    try:
      discard expression
    except ArrayError:
      failed = true
    failed

  template refuses*(statement: untyped): bool =
    ## Whether running the statement fails with an `ArrayError`: `fails`, for something that
    ## has no value, such as a write. For tests. With `-d:narryStop` it does not run the
    ## statement and answers true.
    ##
    ## ```nim
    ## var a = asarray([1, 2, 3])
    ## a.writeable = false
    ## echo refuses(setItem(a, [0], scalar(9)))
    ## ```
    ## ```text
    ## true
    ## ```
    var failed = false
    try:
      statement
    except ArrayError:
      failed = true
    failed
