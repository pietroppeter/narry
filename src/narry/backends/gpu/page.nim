## Internal: the GPU as the backend sees it, in a web page: what `device.nim` is on C, with the same names, over the browser's own
## WebGPU. The kernels, the list and the rooms are the same. Three things are not (decision 0125):
##
## - **A page asks for the GPU once, and the browser answers later**: `await gpuReady()` comes before the first array.
## - **A page may not stop and wait.** The browser hands numbers over with a promise, for later (`arrive`), and `values` cannot wait
##   for one. But a picture can be read at once, so `get` has the GPU paint its numbers as colours, and reads the picture. The way is TensorFlow.js's
##   (`readSync` in its `backend_webgpu.ts`), and jax-js took it too. It is slower than a promise, and the page stands still meanwhile.
## - **Nobody says when an array is not used any more.** The browser tells it when it likes, and only while the program pauses
##   (`FinalizationRegistry`): `forgotten` gives the room back then.
import std/[asyncjs, jsffi]
import ../../compat/[failing, rows]
include ../../compat/canfail

type
  Room* = ref object
    ## A piece of the GPU's memory. It goes back after the last array that has it was forgotten by the browser.
    h: JsObject
    bytes*: int
  Handle* = JsObject
    ## What `run` is given for a room.
  Kernel* = JsObject
    ## A kernel that was compiled.

  GpuCounts* = object
    ## What the GPU was asked so far.
    kernels*: int          ## how many kernels it ran
    lists*: int            ## how many lists of kernels were handed to it
    waits*: int            ## how many times the program waited for it
    rooms*: int            ## how many pieces of its memory were made
    byProcessor*: int      ## how many requests had no kernel, and were answered by the CPU backend
    compiled*: int         ## how many kernels were compiled: one for each formula

const inThePage = staticRead("page.js")
{.emit: inThePage.}

proc jsOpen(): Future[cstring] {.importjs: "narryGpu.open()".}
proc jsIsOpen(): bool {.importjs: "(narryGpu.device !== null)".}
proc jsName(): cstring {.importjs: "(narryGpu.name)".}
proc jsLargest(): int {.importjs: "(narryGpu.largest)".}
proc jsProblem(): cstring {.importjs: "((p) => { if (!narryGpu.lost) narryGpu.problem = ''; return p; })(narryGpu.problem)".}
proc jsCount(which: int): int {.importjs: "narryGpu.counts[#]".}
proc jsProcessor() {.importjs: "(narryGpu.counts[4]++)".}
proc jsRoom(bytes: int): JsObject {.importjs: "narryGpu.room(#)".}
proc jsForgotten(owner: Room; h: JsObject) {.importjs: "narryGpu.forgotten.register(#, #)".}
proc jsNone(h: JsObject): bool {.importjs: "(# == null)".}
proc jsFind(name: cstring): JsObject {.importjs: "(narryGpu.kernels.get(#) || null)".}
proc jsCompile(name, code: cstring): JsObject {.importjs: "narryGpu.compile(#, #)".}
proc jsRun(k: JsObject; rooms: openArray[JsObject]; told: openArray[int32]; x, y: int) {.importjs: "narryGpu.run(@)".}
proc jsPut(h: JsObject; at: int; numbers: JsObject) {.importjs: "narryGpu.put(@)".}
proc jsNow(h: JsObject; at: int; numbers: JsObject) {.importjs: "narryGpu.now(@)".}
proc jsLater(h: JsObject; at: int; numbers: JsObject): Future[cstring] {.importjs: "narryGpu.later(@)".}

# numbers as WebGPU takes them: 32 bits each, one after the other
proc typed(kind: cstring; n: int): JsObject {.importjs: "new globalThis[#](#)".}
proc into[T](a: JsObject; z: Row[T]; n: int) {.importjs: "((a, z, n) => { for (let k = 0; k < n; k++) z[k] = a[k]; })(@)".}
proc outOf[T](a: JsObject; z: Row[T]; n: int) {.importjs: "((a, z, n) => { for (let k = 0; k < n; k++) a[k] = z[k]; })(@)".}

template kindOf(T: typedesc): cstring =
  when T is float32: cstring"Float32Array"
  elif T is int32: cstring"Int32Array"
  else: cstring"Uint32Array"

proc gpuReady*(): Future[void] {.async.} =
  ## Asks the browser for the GPU. A page awaits it once, before its first array there; it fails when there is none.
  let why = $(await jsOpen())
  if why.len > 0: raise newException(ArrayError, "no GPU: " & why)

proc ready() {.canFail.} =
  if not jsIsOpen(): fail("no GPU yet: a page asks for it first, with await gpuReady()")

proc complain() {.canFail.} =
  ## Fails when something went wrong on the way: the browser says it later than it happens.
  let what = $jsProblem()
  if what.len > 0: fail("the GPU: " & what)

proc gpuName*(): string {.canFail.} =
  ## The GPU of this machine, as far as the browser says.
  ready()
  result = $jsName() & ", through the browser"

proc gpuCounts*(): GpuCounts =
  ## What the GPU was asked since the program started.
  result = GpuCounts(kernels: jsCount(0), lists: jsCount(1), waits: jsCount(2), rooms: jsCount(3), byProcessor: jsCount(4), compiled: jsCount(5))

proc gpuPatience*(microseconds: int) = discard
  ## Nothing in a page, which cannot ask again and again.

proc noRoom*(): Room = nil
  ## No memory at all: what an array with no item yet has.

proc newRoom*(bytes: int): Room {.canFail.} =
  ## A piece of the GPU's memory. Its numbers are whatever was there.
  ready()
  complain()
  let h = jsRoom(bytes)
  if jsNone(h): fail("an array of " & $bytes & " bytes: the most this GPU has for one is " & $jsLargest())
  result = Room(h: h, bytes: bytes)
  jsForgotten(result, h)

proc put*[T](r: Room; at: int; numbers: Row[T]; bytes: int) =
  ## Numbers of the processor into the room, from the byte `at` on.
  let n = bytes div 4
  let a = typed(kindOf(T), n)
  outOf(a, numbers, n)
  jsPut(r.h, at, a)

proc get*[T](r: Room; at: int; numbers: Row[T]; bytes: int) {.canFail.} =
  ## Numbers of the room for the processor, at once: the page stands still until they are there.
  let n = bytes div 4
  let a = typed(kindOf(T), n)
  jsNow(r.h, at, a)
  complain()
  into(a, numbers, n)

proc arrive*[T](r: Room; at: int; numbers: Row[T]; bytes: int): Future[void] {.async.} =
  ## The same, for later: the page goes on.
  let n = bytes div 4
  let a = typed(kindOf(T), n)
  let why = $(await jsLater(r.h, at, a))
  if why.len > 0: raise newException(ArrayError, "the GPU: " & why)
  into(a, numbers, n)

proc waitForAll*() {.canFail.} =
  ## Waits until the GPU has done all that was written on the list.
  ready()
  let r = newRoom(4)
  jsNow(r.h, 0, typed("Int32Array", 1))
  complain()

proc findKernel*(name: string): Kernel = jsFind(name.cstring)
  ## The kernel that was compiled under this name, or none.

proc isNone*(k: Kernel): bool = jsNone(k)
  ## Whether there is no such kernel.

proc compile*(name, wgsl: string): Kernel {.canFail.} =
  ## Compiles a kernel, and keeps it under a name. What the browser has against it, it says later.
  ready()
  result = jsCompile(name.cstring, wgsl.cstring)

proc refuseSize*(bytes: int) {.canFail.} =
  ## Fails when the GPU has no room of so many bytes: an array may be asked for long before its room is.
  ready()
  if bytes > jsLargest(): fail("an array of " & $bytes & " bytes: the most this GPU has for one is " & $jsLargest())

proc handle*(r: Room): Handle = r.h
  ## What `run` is given for a room.

proc run*(kernel: Kernel; rooms: openArray[Handle]; told: openArray[int32]; x, y: int) = jsRun(kernel, rooms, told, x, y)
  ## Writes a kernel on the list, for x times y groups of workers. `told` is what it is told.

proc countProcessor*() = jsProcessor()
  ## One more request that had no kernel.
