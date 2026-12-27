## Internal: the GPU as the backend sees it: rooms of its memory, a list of kernels, and one place that waits. The calls are
## in C (`through_wgpu.c`), over wgpu-native, the C library of WebGPU, which is Metal on a Mac, Vulkan on Linux and DirectX on Windows.
##
## `-d:narryWgpu=<folder>` says where wgpu-native is, the folder with its `include` and `lib` (`tools/gpu.sh` fetches it).
##
## With `-d:narryWgpuLater` nothing is linked, and only `include` is needed: the program calls `gpuLibrary(path)` before its first array on the GPU.
import ../../compat/failing
include ../../compat/canfail

when defined(js):
  {.error: "in a page the GPU is reached through the browser: `page.nim`".}

const narryWgpu {.strdefine.} = "wgpu"
const later = defined(narryWgpuLater)
when defined(wasm32): discard        # a program compiled to WebAssembly: the page that runs it answers the calls
elif defined(nimony):
  {.passC: "-I" & narryWgpu & "/include/webgpu".}
  {.compile: "through_wgpu.c".}
else:
  {.compile("through_wgpu.c", "-I" & narryWgpu & "/include/webgpu" & (if later: " -DNARRY_WGPU_LATER" else: "")).}
when defined(wasm32): discard
elif later:
  when not defined(windows): {.passL: "-lm -ldl".}
elif defined(windows):
  {.passL: narryWgpu & "/lib/libwgpu_native.dll.a".}      # and wgpu_native.dll beside the program
else:
  {.passL: narryWgpu & "/lib/libwgpu_native.a".}
  {.passL: "-lm".}
when later: discard
elif defined(macosx):
  {.passL: "-framework Metal -framework QuartzCore -framework Foundation -framework CoreFoundation -framework CoreGraphics -framework IOKit -lobjc".}
elif not defined(windows) and not defined(wasm32):
  {.passL: "-ldl -lpthread".}

type
  Room* = object
    ## The one owner of a piece of the GPU's memory: when it goes, the piece is given back.
    h: uint64
    bytes*: int

  Handle* = uint64
    ## What `run` is given for a room.
  Kernel* = uint64
    ## A kernel that was compiled.

  GpuCounts* = object
    ## What the GPU was asked so far.
    kernels*: int          ## how many kernels it ran
    lists*: int            ## how many lists of kernels were handed to it
    waits*: int            ## how many times the program waited for it
    rooms*: int            ## how many pieces of its memory were made
    byProcessor*: int      ## how many requests had no kernel, and were answered by the CPU backend
    compiled*: int         ## how many kernels were compiled: one for each formula

proc narry_gpu_open(): int32 {.importc, cdecl.}
proc narry_gpu_name(): cstring {.importc, cdecl.}
proc narry_gpu_backend(): cstring {.importc, cdecl.}
proc narry_gpu_largest(): int64 {.importc, cdecl.}
proc narry_gpu_count(which: int32): int64 {.importc, cdecl.}
proc narry_gpu_problem(): cstring {.importc, cdecl.}
proc narry_gpu_wait() {.importc, cdecl.}
proc narry_gpu_patience(ns: int64) {.importc, cdecl.}
proc narry_gpu_room(bytes: int64): uint64 {.importc, cdecl.}
proc narry_gpu_give_back(room: uint64) {.importc, cdecl.}
proc narry_gpu_put(room: uint64; at: int64; numbers: pointer; bytes: int64) {.importc, cdecl.}
proc narry_gpu_get(room: uint64; at: int64; numbers: pointer; bytes: int64): int32 {.importc, cdecl.}
proc narry_gpu_answered_by_processor() {.importc, cdecl.}
proc narry_gpu_kernel(name: pointer; length: int64): uint64 {.importc, cdecl.}
proc narry_gpu_compile(name: pointer; nameLength: int64; wgsl: pointer; length: int64): uint64 {.importc, cdecl.}
proc narry_gpu_run(kernel: uint64; rooms: pointer; roomCount: int32; numbers: pointer; count, x, y: int32) {.importc, cdecl.}

proc `=wasMoved`(x: var Room) = x.h = 0'u64
proc `=destroy`(x: Room) =
  if x.h != 0'u64: narry_gpu_give_back(x.h)
proc `=copy`(dest: var Room; source: Room) {.error.}
proc `=dup`(x: Room): Room {.error.}

proc ready() {.canFail.} =
  ## The GPU, opened the first time it is needed.
  if narry_gpu_open() == 0'i32: fail("no GPU: " & $narry_gpu_problem())

proc complain() {.canFail.} =
  ## Fails when something went wrong on the way: the GPU says it later than it happens.
  let what = $narry_gpu_problem()
  if what.len > 0: fail("the GPU: " & what)

when later:
  proc narry_gpu_library(path: cstring; version: uint32; why: cstring; room: int32): int32 {.importc, cdecl.}

  proc gpuLibrary*(path: string) {.canFail.} =
    ## Opens the library of WebGPU, wgpu-native 29.0, from a file. For a program that was built with `-d:narryWgpuLater`.
    var why = newString(1024)
    if narry_gpu_library(path.cstring, 0x1D000101'u32, why.cstring, 1024'i32) == 0'i32: fail("the library of WebGPU: " & $why.cstring)

proc gpuName*(): string {.canFail.} =
  ## The GPU of this machine, and what it is reached through.
  ready()
  result = $narry_gpu_name() & ", through " & $narry_gpu_backend()

proc gpuCounts*(): GpuCounts =
  ## What the GPU was asked since the program started.
  result = GpuCounts(kernels: int(narry_gpu_count(0'i32)), lists: int(narry_gpu_count(1'i32)),
                     waits: int(narry_gpu_count(2'i32)), rooms: int(narry_gpu_count(3'i32)),
                     byProcessor: int(narry_gpu_count(4'i32)), compiled: int(narry_gpu_count(5'i32)))

proc waitForAll*() {.canFail.} =
  ## Waits until the GPU has done all that was written on the list.
  ready()
  narry_gpu_wait()
  complain()

proc gpuPatience*(microseconds: int) = narry_gpu_patience(1000'i64 * int64(microseconds))
  ## For how long a program that waits asks the GPU again and again, before it goes to sleep until it is told. Asking keeps one
  ## core busy, and is told sooner. It is 2,000 unless a program says otherwise.

proc noRoom*(): Room = Room(h: 0'u64, bytes: 0)
  ## No memory at all: what an array with no item yet has.

proc newRoom*(bytes: int): Room {.canFail.} =
  ## A piece of the GPU's memory. Its numbers are whatever was there.
  ready()
  let h = narry_gpu_room(int64(bytes))
  if h == 0'u64:
    fail("an array of " & $bytes & " bytes: the most this GPU has for one is " & $narry_gpu_largest())
  result = Room(h: h, bytes: bytes)

proc put*(r: Room; at: int; numbers: pointer; bytes: int) =
  ## Numbers of the processor into the room, from the byte `at` on.
  narry_gpu_put(r.h, int64(at), numbers, int64(bytes))

proc get*(r: Room; at: int; numbers: pointer; bytes: int) {.canFail.} =
  ## Numbers of the room for the processor: hands over the list, and waits.
  let ok = narry_gpu_get(r.h, int64(at), numbers, int64(bytes))
  complain()
  if ok == 0'i32: fail("the GPU did not hand its numbers back")

template textStart(s: string): pointer =
  # not a procedure: Nimony keeps a short text inside the variable, so its address is good only where the variable lives
  when defined(nimony): cast[pointer](readRawData(s))
  else: cast[pointer](unsafeAddr s[0])

proc findKernel*(name: string): Kernel = narry_gpu_kernel(textStart(name), int64(name.len))
  ## The kernel that was compiled under this name, or none.

proc isNone*(k: Kernel): bool = k == 0'u64
  ## Whether there is no such kernel.

proc compile*(name, wgsl: string): Kernel {.canFail.} =
  ## Compiles a kernel for the GPU of this machine, and keeps it under a name.
  ready()
  result = narry_gpu_compile(textStart(name), int64(name.len), textStart(wgsl), int64(wgsl.len))
  complain()

proc refuseSize*(bytes: int) {.canFail.} =
  ## Fails when the GPU has no room of so many bytes: an array may be asked for long before its room is.
  ready()
  if int64(bytes) > narry_gpu_largest():
    fail("an array of " & $bytes & " bytes: the most this GPU has for one is " & $narry_gpu_largest())

proc handle*(r: Room): Handle = r.h
  ## What `run` is given for a room.

proc run*(kernel: Kernel; rooms: openArray[Handle]; told: openArray[int32]; x, y: int) =
  ## Writes a kernel on the list, for x times y groups of workers. `told` is what it is told.
  narry_gpu_run(kernel, unsafeAddr rooms[0], int32(rooms.len), unsafeAddr told[0], int32(told.len), int32(x), int32(y))

proc countProcessor*() = narry_gpu_answered_by_processor()
  ## One more request that had no kernel.
