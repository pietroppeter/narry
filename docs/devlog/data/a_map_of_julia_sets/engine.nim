## Makes and paints the pictures of the explorer: on the GPU with deep.wgsl and paint.wgsl, or, in a browser that gives a page no GPU,
## with the same loops in Nim. A picture is made in strips, so the page can go on between them, and give up one nobody waits for any more.
import std/[asyncjs, dom, jsffi]
import digits, deep, colours

type
  Numbers {.importjs: "Float32Array".} = ref object
  Engine* = ref object
    device, format, kernel, painter: JsObject
    lost*: bool
    rows: float                ## how many points of a picture fit in one strip
  Picture* = ref object
    ## What was seen, and where: the painter moves it to where it belongs in the view of the moment.
    wide*, high*: int
    x*, y*: Long
    pixel*: float
    stamp*: int                ## which view it was made for
    fine*: bool
    late*, later*: float       ## the share of points that left in the last half of the turns, and in the last three quarters
    room: JsObject             ## on the GPU
    points: Numbers            ## without one

proc numbers(n: int): Numbers {.importjs: "new Float32Array(#)".}
proc `[]=`(a: Numbers; i: int; v: float) {.importjs: "#[#] = #".}
proc `[]`(a: Numbers; i: int): float {.importjs: "#[#]".}
proc now*(): float {.importjs: "performance.now(@)".}
proc sleep*(ms: int): Future[void] {.importjs: "new Promise(r => setTimeout(r, #))".}
proc none(a: JsObject): bool {.importjs: "(# == null)".}
proc onGpu*(e: Engine): bool = not none(e.device)

proc open(kernel, painter: cstring): Future[JsObject] {.importjs: """(async (kernel, painter) => {
  try {
    const a = navigator.gpu && await navigator.gpu.requestAdapter();
    if (!a) return {};
    const d = await a.requestDevice(), f = navigator.gpu.getPreferredCanvasFormat();
    const k = d.createShaderModule({code: kernel}), p = d.createShaderModule({code: painter});
    return {d, f, k: await d.createComputePipelineAsync({layout: 'auto', compute: {module: k, entryPoint: 'item'}}),
      p: await d.createRenderPipelineAsync({layout: 'auto', vertex: {module: p, entryPoint: 'corner'}, fragment: {module: p, entryPoint: 'pixel', targets: [{format: f}]}})};
  } catch (e) { console.log('no GPU: ' + e.message); return {}; }
})(@)""".}
proc part(a: JsObject; name: cstring): JsObject {.importjs: "#[#]".}
proc whenLost(d: JsObject; f: proc ()) {.importjs: "#.lost.then(#)".}

const
  kernelText = staticRead("deep.wgsl")
  painterText = withColours(staticRead("paint.wgsl"))

proc openEngine*(whenGone: proc ()): Future[Engine] {.async.} =
  let o = await open(cstring(kernelText), cstring(painterText))
  let e = Engine(device: o.part("d"), format: o.part("f"), kernel: o.part("k"), painter: o.part("p"), rows: 60000.0)
  if e.onGpu: e.device.whenLost(proc () =
    e.lost = true
    whenGone())
  return e

# ------------------------------------------------------------------------------------------------------------------ making

proc begin(d: JsObject; xs, ys: openArray[float]; points: int): JsObject {.importjs: """((d, xs, ys, points) => {
  const both = new Float32Array(2 * xs.length);
  for (let i = 0; i < xs.length; i++) { both[2 * i] = xs[i]; both[2 * i + 1] = ys[i]; }
  const path = d.createBuffer({size: both.byteLength, usage: 0x88}), late = d.createBuffer({size: 8, usage: 0x84});
  d.queue.writeBuffer(path, 0, both);
  return {path, late, room: d.createBuffer({size: points * 16, usage: 0x84}), job: d.createBuffer({size: 48, usage: 0x48})};
})(#, #, #, #)""".}

proc strip(d, kernel, w: JsObject; wide, high, row, rows, limit, start, last, zero, zeroLast: int; pixel, julia, unit: float): Future[void] {.importjs: """((d, kernel, w, wide, high, row, rows, limit, start, last, zero, zeroLast, pixel, julia, unit) => {
  const job = new ArrayBuffer(48);
  new Uint32Array(job, 0, 8).set([wide, high, row, limit, start, last, zero, zeroLast]);
  new Float32Array(job, 32, 3).set([pixel, julia, unit]);
  d.queue.writeBuffer(w.job, 0, job);
  const e = d.createCommandEncoder(), s = e.beginComputePass();
  s.setPipeline(kernel);
  s.setBindGroup(0, d.createBindGroup({layout: kernel.getBindGroupLayout(0), entries: [w.job, w.path, w.room, w.late].map((buffer, binding) => ({binding, resource: {buffer}}))}));
  s.dispatchWorkgroups(Math.ceil(wide / 8), Math.ceil(rows / 8)); s.end();
  d.queue.submit([e.finish()]);
  return d.queue.onSubmittedWorkDone();
})(@)""".}

proc finish(d, w: JsObject; keep: bool): Future[JsObject] {.importjs: """(async (d, w, keep) => {
  let late = [0, 0];
  if (keep) {
    const back = d.createBuffer({size: 8, usage: 9}), e = d.createCommandEncoder();
    e.copyBufferToBuffer(w.late, 0, back, 0, 8); d.queue.submit([e.finish()]);
    await back.mapAsync(1); late = [...new Uint32Array(back.getMappedRange())]; back.destroy();
  } else w.room.destroy();
  w.path.destroy(); w.late.destroy(); w.job.destroy();
  return late;
})(@)""".}
proc number(a: JsObject; i: int): float {.importjs: "#[#]".}
proc destroy(a: JsObject) {.importjs: "#.destroy()".}

proc forget*(p: Picture) =
  if p != nil and not none(p.room): p.room.destroy()

proc see*(e: Engine; p: Paths; julia: bool; x, y: Long; wide, high: int; pixel: float; limit: int; wanted: proc (): bool): Future[Picture] {.async.} =
  ## The picture around (x, y), or nil when it was no longer `wanted` halfway.
  let pic = Picture(wide: wide, high: high, x: x, y: y, pixel: pixel)
  let points = float(wide * high)
  var row = 0
  if e.onGpu:
    let unit = (if not julia: pixel elif pixel > 1e-15: 1.0 else: pixel * 1e15)
    let w = e.device.begin(p.x, p.y, wide * high)
    while row < high:
      let rows = min(max(int(e.rows / float(wide)) div 8 * 8, 8), high - row)
      let start = now()
      await strip(e.device, e.kernel, w, wide, high, row, rows, limit, p.start, p.last, p.zero, p.zeroLast, pixel, (if julia: 1.0 else: 0.0), unit)
      let ms = max(now() - start, 0.5)
      e.rows = min(max(e.rows * min(max(12.0 / ms, 0.2), 2.0), 2000.0), 4e6)     # strips of about 12 thousandths of a second
      row += rows
      if e.lost or (row < high and not wanted()):
        if not e.lost: discard await finish(e.device, w, false)
        return Picture(nil)
    let late = await finish(e.device, w, true)
    pic.room = w.part("room")
    pic.late = late.number(0) / points
    pic.later = late.number(1) / points
  else:
    pic.points = numbers(4 * wide * high)
    var pause = now()
    var late, later = 0
    while row < high:
      for i in 0 ..< wide:
        let s = look(p, julia, (float(i) + 0.5 - float(wide) / 2.0) * pixel, (float(high) / 2.0 - 0.5 - float(row)) * pixel, pixel, limit)
        let at = 4 * (row * wide + i)
        pic.points[at] = s.turns
        pic.points[at + 1] = s.distance
        pic.points[at + 2] = s.ux
        pic.points[at + 3] = s.uy
        if s.turns > float(limit) * 0.5: inc late
        if s.turns > float(limit) * 0.25: inc later
      inc row
      if now() - pause > 14.0:
        await sleep(0)
        pause = now()
        if not wanted(): return Picture(nil)
    pic.late = float(late) / points
    pic.later = float(later) / points
  return pic

# ---------------------------------------------------------------------------------------------------------------- painting

proc paintOn(d, format, painter: JsObject; canvas: Element; room: JsObject; w, h, shiftX, shiftY, ratio, colours: float) {.importjs: """((d, format, painter, canvas, room, w, h, x, y, ratio, colours) => {
  if (canvas.device !== d) {
    canvas.device = d;
    canvas.gpu = canvas.getContext('webgpu');
    canvas.gpu.configure({device: d, format, alphaMode: 'opaque'});
    canvas.sheet = d.createBuffer({size: 32, usage: 0x48});
  }
  d.queue.writeBuffer(canvas.sheet, 0, new Float32Array([canvas.width, canvas.height, w, h, x, y, ratio, colours]));
  const e = d.createCommandEncoder(), s = e.beginRenderPass({colorAttachments: [{view: canvas.gpu.getCurrentTexture().createView(), loadOp: 'clear', storeOp: 'store'}]});
  s.setPipeline(painter);
  s.setBindGroup(0, d.createBindGroup({layout: painter.getBindGroupLayout(0), entries: [canvas.sheet, room].map((buffer, binding) => ({binding, resource: {buffer}}))}));
  s.draw(3); s.end(); d.queue.submit([e.finish()]);
})(@)""".}

proc drawOn(canvas: Element; bytes: JsObject; w, h, x, y, ratio: float; ground: cstring) {.importjs: """((canvas, bytes, w, h, x, y, ratio, ground) => {
  const o = document.createElement('canvas'); o.width = w; o.height = h;
  o.getContext('2d').putImageData(new ImageData(bytes, w, h), 0, 0);
  const g = canvas.getContext('2d'); g.fillStyle = ground; g.fillRect(0, 0, canvas.width, canvas.height);
  g.drawImage(o, canvas.width / 2 - (x + w / 2) / ratio, canvas.height / 2 - (y + h / 2) / ratio, w / ratio, h / ratio);
})(@)""".}
proc newBytes*(n: int): JsObject {.importjs: "new Uint8ClampedArray(#)".}
proc put*(a: JsObject; i: int; v: float) {.importjs: "#[#] = #".}
proc wideOf*(canvas: Element): int {.importjs: "#.width".}

proc paint*(e: Engine; canvas: Element; p: Picture; x, y: Long; width: float; which: int) =
  ## Paints a picture where it belongs when the view is around (x, y) and `width` wide.
  var ratio = width / float(canvas.wideOf) / p.pixel
  if abs(ratio - 1.0) < 1e-6: ratio = 1.0
  let right = toFloat(x - p.x) / p.pixel
  let down = toFloat(p.y - y) / p.pixel
  if e.onGpu:
    if not e.lost: paintOn(e.device, e.format, e.painter, canvas, p.room, float(p.wide), float(p.high), right, down, ratio, float(which))
  else:
    let bytes = newBytes(4 * p.wide * p.high)
    for i in 0 ..< p.wide * p.high:
      let c = colour(Seen(turns: p.points[4 * i], distance: p.points[4 * i + 1], ux: p.points[4 * i + 2], uy: p.points[4 * i + 3]), which)
      for k in 0 .. 2: bytes.put(4 * i + k, c[k] * 255.0)
      bytes.put(4 * i + 3, 255.0)
    drawOn(canvas, bytes, float(p.wide), float(p.high), right, down, ratio, cstring(ground(which)))
