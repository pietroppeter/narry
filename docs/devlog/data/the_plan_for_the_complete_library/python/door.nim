## The door of the posts *narry for Python* and *A PCA and a line, with nothing lent*, with the Fourier transforms, which came later.
## `everywhere.sh` puts this file in front of the second post's door, which it calls second_door.nim.
import std/json
import second_door except call
export second_door except call

proc call*(name: string; xs: seq[Array]; p: JsonNode): Answer =
  template x: Array = xs[0]
  proc given(key: string): bool = not p{key}.isNil and p[key].kind != JNull
  proc whole(key: string): seq[int] =
    if p[key].kind == JInt: result.add p[key].getInt
    else: (for n in p[key]: result.add n.getInt)
  let norm = p{"norm"}.getStr("backward")
  template along(f: untyped): untyped =
    ## A transform along one axis.
    @[if given("n"): f(x, n = p["n"].getInt, axis = p["axis"].getInt, norm = norm) else: f(x, axis = p["axis"].getInt, norm = norm)]
  template over(f: untyped): untyped =
    ## A transform over several axes. With lengths and no axes, the last ones are meant.
    if given("s"):
      var axes = if given("axes"): whole("axes") else: @[]
      if axes.len == 0: (for i in 0 ..< whole("s").len: axes.add ndim(x) - whole("s").len + i)
      @[f(x, axes = axes, s = whole("s"), norm = norm)]
    elif given("axes"): @[f(x, axes = whole("axes"), norm = norm)]
    else: @[f(x, norm = norm)]
  template shifted(f: untyped): untyped = @[if given("axes"): f(x, whole("axes")) else: f(x)]
  case name
  of "fft": along(fft)
  of "ifft": along(ifft)
  of "rfft": along(rfft)
  of "irfft": along(irfft)
  of "hfft": along(hfft)
  of "ihfft": along(ihfft)
  of "fftn": over(fftn)
  of "ifftn": over(ifftn)
  of "rfftn": over(rfftn)
  of "irfftn": over(irfftn)
  of "fftshift": shifted(fftshift)
  of "ifftshift": shifted(ifftshift)
  of "fftfreq": @[fftfreq(p["n"].getInt, p["d"].getFloat)]
  of "rfftfreq": @[rfftfreq(p["n"].getInt, p["d"].getFloat)]
  else: second_door.call(name, xs, p)
