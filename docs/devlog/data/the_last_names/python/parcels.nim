
# ---- DLPack, and whether an error is about the numbers: everywhere.sh adds these lines to the capi.nim of the post *narry for Python*

import narry/dlpack

{.push exportc, cdecl, dynlib.}
proc na_no_answer(): cint = cint(ord(noAnswer))
proc na_lend(x: int; copied, old: cint; answer: ptr pointer): cint =
  guarded:
    if old != 0: answer[] = cast[pointer](toOldDlpack(held(x), copied != 0))
    else: answer[] = cast[pointer](toDlpack(held(x), copied != 0))
    0
proc na_take_back(parcel: pointer; old: cint) =
  ## For a parcel that nobody has opened.
  if old != 0: (let p = cast[ptr DLOldParcel](parcel); p.deleter(p))
  else: (let p = cast[ptr DLParcel](parcel); p.deleter(p))
proc na_borrow(parcel: pointer; copied, old: cint; answer: ptr int): cint =
  guarded:
    if old != 0: answer[] = handle(fromDlpack(cast[ptr DLOldParcel](parcel), copied != 0))
    else: answer[] = handle(fromDlpack(cast[ptr DLParcel](parcel), copied != 0))
    0
{.pop.}
