## What the figures need of the GPU of a web page: rooms of memory, kernels that go back and forth between two of them, and a
## picture painted from them. After gpu.nim of the post *What is a shader?*.
import std/[asyncjs, jsffi, dom]

type
  Gpu* = ref object
    device: JsObject
    format: cstring
    name*: string
    lost*: bool                 ## a phone may take the GPU back from a page
    largest*: int               ## bytes of the largest room a kernel may use
  Room* = distinct JsObject     ## a piece of the GPU's memory
  Program* = distinct JsObject  ## a kernel or a shader, compiled
  Words* {.importjs: "Uint32Array".} = ref object
  Floats* {.importjs: "Float32Array".} = ref object

proc newWords*(n: int): Words {.importjs: "new Uint32Array(#)".}
proc `[]`*(a: Words; i: int): uint32 {.importjs: "#[#]".}
proc `[]=`*(a: Words; i: int; v: uint32) {.importjs: "#[#] = #".}
proc len*(a: Words): int {.importjs: "#.length".}
proc floats*(a: openArray[float]): Floats {.importjs: "new Float32Array(#)".}

proc find(): Future[JsObject] {.importjs: """(async () => {
  try {
    const a = navigator.gpu && await navigator.gpu.requestAdapter();
    if (!a) return null;
    const i = a.info || {}, d = await a.requestDevice();
    return {d, f: navigator.gpu.getPreferredCanvasFormat(), n: [i.vendor, i.architecture, i.description].filter((s, at, all) => s && all.indexOf(s) === at).join(' '),
      m: d.limits.maxStorageBufferBindingSize};
  } catch (e) { return null; }
})(@)""".}
proc none(a: JsObject): bool {.importjs: "(# === null)".}
proc whenLost(d: JsObject; f: proc ()) {.importjs: "#.lost.then(#)".}

proc openGpu*(whenGone: proc () = nil): Future[Gpu] {.async.} =
  ## The GPU, or nil where the browser has none to give. `whenGone` is called if the browser takes it back.
  let found = await find()
  if none(found): return Gpu(nil)
  let g = Gpu(device: found.d, format: found.f.to(cstring), name: $found.n.to(cstring), largest: found.m.to(int))
  g.device.whenLost(proc () =
    g.lost = true
    if whenGone != nil: whenGone())
  return g

proc makeKernel(d: JsObject; code: cstring): Future[Program] {.importjs:
  "((d, code) => d.createComputePipelineAsync({layout: 'auto', compute: {module: d.createShaderModule({code}), entryPoint: 'item'}}))(@)".}
proc makePainter(d: JsObject; format, code: cstring): Future[Program] {.importjs: """((d, format, code) => {
  const module = d.createShaderModule({code});
  return d.createRenderPipelineAsync({layout: 'auto', vertex: {module, entryPoint: 'corner'}, fragment: {module, entryPoint: 'pixel', targets: [{format}]}});
})(@)""".}
proc kernel*(g: Gpu; code: string): Future[Program] = makeKernel(g.device, code.cstring)
proc painter*(g: Gpu; code: string): Future[Program] = makePainter(g.device, g.format, code.cstring)

proc makeRoom(d: JsObject; bytes: int): Room {.importjs: "#.createBuffer({size: #, usage: 0x8C})".}
proc room*(g: Gpu; numbers: int): Room = makeRoom(g.device, 4 * numbers)
proc free*(r: Room) {.importjs: "#.destroy()".}
proc writeTo(d: JsObject; r: Room; bytes: int; w: Words) {.importjs: "#.queue.writeBuffer(#, #, #)".}
proc write*(g: Gpu; r: Room; first: int; w: Words) = writeTo(g.device, r, 4 * first, w)

proc runOn(d: JsObject; p: Program; a, b: Room; columns, rows, times: int) {.importjs: """((d, p, a, b, columns, rows, times) => {
  const size = d.createBuffer({size: 16, usage: 0x48});
  d.queue.writeBuffer(size, 0, new Uint32Array([columns, rows]));
  const from = (x, y) => d.createBindGroup({layout: p.getBindGroupLayout(0),
    entries: [size, x, y].map((buffer, binding) => ({binding, resource: {buffer}}))});
  const ways = [from(a, b), from(b, a)];
  const e = d.createCommandEncoder(), s = e.beginComputePass();
  s.setPipeline(p);
  for (let k = 0; k < times; k++) {
    s.setBindGroup(0, ways[k % 2]);
    s.dispatchWorkgroups(Math.ceil(columns / 8), Math.ceil(rows / 8));
  }
  s.end(); d.queue.submit([e.finish()]); size.destroy();
})(@)""".}
proc run*(g: Gpu; p: Program; a, b: Room; columns, rows: int; times = 1) =
  ## Runs a kernel `times` times, from `a` to `b`, then from `b` to `a`, and so on.
  runOn(g.device, p, a, b, columns, rows, times)

proc readFrom(d: JsObject; r: Room; bytes: int): Future[Words] {.importjs: """(async (d, r, bytes) => {
  const back = d.createBuffer({size: bytes, usage: 9}), e = d.createCommandEncoder();
  e.copyBufferToBuffer(r, 0, back, 0, bytes); d.queue.submit([e.finish()]);
  await back.mapAsync(1);
  const w = new Uint32Array(back.getMappedRange().slice(0));
  back.destroy();
  return w;
})(@)""".}
proc read*(g: Gpu; r: Room; numbers: int): Future[Words] = readFrom(g.device, r, 4 * numbers)
  ## The first numbers of a room. It waits for everything asked before.

proc paintOn(d: JsObject; format: cstring; canvas: Element; p: Program; a, b: Room; frame: Floats) {.importjs: """((d, format, canvas, p, a, b, numbers) => {
  if (!canvas.gpu) {
    canvas.gpu = canvas.getContext('webgpu');
    canvas.gpu.configure({device: d, format, alphaMode: 'opaque'});
    canvas.frame = d.createBuffer({size: 80, usage: 0x48});
  }
  d.queue.writeBuffer(canvas.frame, 0, numbers);
  const e = d.createCommandEncoder();
  const s = e.beginRenderPass({colorAttachments: [{view: canvas.gpu.getCurrentTexture().createView(), loadOp: 'clear', storeOp: 'store'}]});
  s.setPipeline(p);
  s.setBindGroup(0, d.createBindGroup({layout: p.getBindGroupLayout(0), entries: [canvas.frame, a, b].map((buffer, binding) => ({binding, resource: {buffer}}))}));
  s.draw(3); s.end(); d.queue.submit([e.finish()]);
})(@)""".}
proc paint*(g: Gpu; canvas: Element; p: Program; a, b: Room; frame: Floats) = paintOn(g.device, g.format, canvas, p, a, b, frame)

proc doneOn(d: JsObject; f: proc ()) {.importjs: "#.queue.onSubmittedWorkDone().then(#)".}
proc whenDone*(g: Gpu; f: proc ()) = doneOn(g.device, f)
  ## Calls `f` when the GPU has finished what it was asked. Without it a page asks for more than the GPU can do, and the work piles up.
