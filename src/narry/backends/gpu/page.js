// The browser's WebGPU as narry's GPU backend asks for it: a list of kernels, rooms of memory, and two ways to read numbers back.
// `page.nim` puts it in the program; it is what `through_wgpu.c` is on C, and the list and the sizes of the rooms are the same.
const narryGpu = {
  device: null, name: '', largest: 0, problem: '', lost: false,
  counts: [0, 0, 0, 0, 0, 0],
  encoder: null, pass: null, told: null, telling: new Int32Array(64 * 512), written: 0, slot: 0, list: 1,
  unused: new Map(), unusedBytes: 0, kernels: new Map(), canvases: null, forgotten: null,

  async open() {                                   // '' when there is a GPU, or why there is none
    if (this.device) await new Promise(f => setTimeout(f, 0));            // the browser says that it took the GPU back only when the page pauses
    if (this.device && !this.lost) return '';
    if (typeof navigator === 'undefined' || !navigator.gpu) return 'this browser has no WebGPU';
    try {
      const adapter = await navigator.gpu.requestAdapter({powerPreference: 'high-performance'});
      if (!adapter) return 'this browser finds no GPU';
      const l = adapter.limits, i = adapter.info || {};
      const device = await adapter.requestDevice({requiredLimits: {maxStorageBufferBindingSize: l.maxStorageBufferBindingSize, maxBufferSize: l.maxBufferSize}});
      this.device = device;
      this.lost = false;
      this.largest = Math.min(l.maxStorageBufferBindingSize, l.maxBufferSize, 2147483644);
      this.name = [i.vendor, i.architecture, i.device, i.description].filter((s, at, all) => s && all.indexOf(s) === at).join(' ');
      this.format = navigator.gpu.getPreferredCanvasFormat();
      this.told = device.createBuffer({size: 256 * 512, usage: 0x8C});
      this.encoder = this.pass = this.canvases = null;
      this.written = this.slot = this.unusedBytes = 0;
      this.unused = new Map(); this.kernels = new Map(); this.problem = '';
      this.forgotten = new FinalizationRegistry(r => this.giveBack(r));
      device.addEventListener('uncapturederror', e => { if (!this.problem) this.problem = e.error.message; });
      device.lost.then(why => { if (this.device === device) { this.lost = true; this.problem = 'the browser took it back, with every array on it. ' + why.message; } });
      return '';
    } catch (e) { return String(e.message || e); }
  },

  // ---- The list
  closePass() { if (this.pass) { this.pass.end(); this.pass = null; } },
  handOver() {
    if (!this.encoder) return;
    this.closePass();
    if (this.written) this.device.queue.writeBuffer(this.told, 0, this.telling, 0, this.slot * 64);
    this.device.queue.submit([this.encoder.finish()]);
    this.encoder = null; this.written = this.slot = 0; this.list++; this.counts[1]++;
  },
  startList() { if (!this.encoder) this.encoder = this.device.createCommandEncoder(); },
  isOld(r) {                                       // an array of a GPU that the browser took back is gone
    if (r.device === this.device) return false;
    this.problem = this.problem || 'this array was made before the browser took it back: make it again';
    return true;
  },
  run(kernel, rooms, told, x, y) {
    if (rooms.some(r => this.isOld(r))) return;
    const pieces = Math.ceil(told.length / 64);
    if (this.written === 256 || this.slot + pieces > 512) this.handOver();
    this.startList();
    if (!this.pass) this.pass = this.encoder.beginComputePass();
    const entries = rooms.map((r, binding) => { r.list = this.list; return {binding, resource: {buffer: r.buffer}}; });
    this.telling.set(told, this.slot * 64);
    entries.push({binding: rooms.length, resource: {buffer: this.told, offset: this.slot * 256, size: pieces * 256}});
    this.pass.setPipeline(kernel.pipeline);
    this.pass.setBindGroup(0, this.device.createBindGroup({layout: kernel.layout, entries}));
    this.pass.dispatchWorkgroups(x, y);
    this.written++; this.slot += pieces; this.counts[0]++;
  },
  compile(name, code) {
    const module = this.device.createShaderModule({code});
    const pipeline = this.device.createComputePipeline({layout: 'auto', compute: {module, entryPoint: 'main'}});
    const kernel = {pipeline, layout: pipeline.getBindGroupLayout(0)};
    this.kernels.set(name, kernel);
    this.counts[5]++;
    return kernel;
  },

  // ---- Memory: the same sizes as on C, four between a power of two and the next
  room(bytes) {
    let size = 256;
    if (bytes >= 256) { let step = 64; while (step * 8 < bytes) step *= 2; size = Math.ceil(bytes / step) * step; }
    if (size > this.largest) size = Math.ceil(bytes / 4) * 4;
    if (size > this.largest) return null;
    const drawer = this.unused.get(size);
    if (drawer && drawer.length) { this.unusedBytes -= size; return drawer.pop(); }
    this.counts[3]++;
    return {buffer: this.device.createBuffer({size, usage: 0x8C}), bytes: size, list: 0, device: this.device};
  },
  giveBack(r) {
    if (r.device !== this.device) return;
    if (this.unusedBytes + r.bytes > 536870912) { r.buffer.destroy(); return; }
    this.unusedBytes += r.bytes;
    if (!this.unused.has(r.bytes)) this.unused.set(r.bytes, []);
    this.unused.get(r.bytes).push(r);
  },
  put(r, at, numbers) {
    if (this.isOld(r)) return;
    if (r.list === this.list) this.handOver();
    this.device.queue.writeBuffer(r.buffer, at, numbers);
  },

  // ---- Numbers for the processor, at once: painted as colours, and the picture is read. One pixel is one number, its four bytes are red,
  // green, blue (or the other way round, as the browser likes) and how opaque the pixel is. A canvas that ignores the last gives the other three as they are, and one that does not gives the last.
  now(r, at, numbers) {
    if (this.isOld(r)) return;
    const wide = 256, d = this.device, bytes = new Uint8Array(numbers.buffer);
    const red = this.format === 'bgra8unorm' ? 2 : 0;          // which byte of a number is painted red
    this.handOver();
    this.counts[2]++;
    // a GPU that the browser took back paints nothing, and says so only when the page pauses: so a pixel of its own, another each time,
    // is painted under the numbers, and when it is not in the picture the numbers are not either
    const sign = 1 + this.counts[2] % 0xfffffe;
    d.queue.writeBuffer(this.told, 0, new Uint32Array([sign]));
    for (let done = 0; done < numbers.length;) {
      const left = numbers.length - done;
      const w = Math.min(left, wide), h = left < wide ? 1 : Math.min(Math.floor(left / wide), 1024);
      const {painted, read} = this.canvasesOf(wide, h <= 16 ? 16 : 1024);
      painted.forEach(({c, context}, which) => {
        const e = d.createCommandEncoder();
        e.copyBufferToTexture({buffer: r.buffer, offset: at + 4 * done, bytesPerRow: 4 * wide}, {texture: context.getCurrentTexture()}, {width: w, height: h});
        e.copyBufferToTexture({buffer: this.told, bytesPerRow: 256}, {texture: context.getCurrentTexture(), origin: [0, h]}, {width: 1, height: 1});
        d.queue.submit([e.finish()]);
        read.clearRect(0, 0, w, h + 1);
        read.drawImage(c, 0, 0);
        if (which === 0) {
          const [a, b, z] = read.getImageData(0, h, 1, 1).data;
          if ((red ? z | b << 8 | a << 16 : a | b << 8 | z << 16) !== sign) { this.lost = true; this.problem = this.problem || 'it did not answer: the browser may have taken it back'; return; }
        }
        const p = read.getImageData(0, 0, w, h).data;
        let z = 4 * done;
        if (which === 0) for (let k = 0; k < p.length; k += 4, z += 4) { bytes[z + red] = p[k]; bytes[z + 1] = p[k + 1]; bytes[z + 2 - red] = p[k + 2]; }
        else for (let k = 0; k < p.length; k += 4, z += 4) bytes[z + 3] = p[k + 3];
      });
      done += w * h;
    }
  },
  canvasesOf(wide, high) {                         // a small one for a few numbers, a large one for many: reading walks the whole canvas
    if (!this.canvases) this.canvases = {};
    if (!this.canvases[high]) {
      const canvas = () => new OffscreenCanvas(wide, high + 1);
      const painted = ['opaque', 'premultiplied'].map(alphaMode => {
        const c = canvas(), context = c.getContext('webgpu');
        context.configure({device: this.device, format: this.format, usage: 0x02, alphaMode});
        return {c, context};
      });
      this.canvases[high] = {painted, read: canvas().getContext('2d', {willReadFrequently: true})};
    }
    return this.canvases[high];
  },

  // ---- The same numbers for later, with a promise: the page goes on meanwhile
  async later(r, at, numbers) {
    if (this.isOld(r)) return this.problem;
    const d = this.device, size = numbers.byteLength;
    const into = d.createBuffer({size, usage: 0x09});
    this.startList(); this.closePass();
    this.encoder.copyBufferToBuffer(r.buffer, at, into, 0, size);
    this.handOver();
    this.counts[2]++;
    try { await into.mapAsync(1); }
    catch (e) { await new Promise(f => setTimeout(f, 0)); return this.problem || String(e.message); }       // `lost` is told after it
    new Uint8Array(numbers.buffer).set(new Uint8Array(into.getMappedRange()));
    into.destroy();
    return '';
  }
};
// ---- the end of narryGpu
