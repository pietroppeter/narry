// Runs deep.wgsl on the pictures of shader_check.nim and compares the turns:  node shader_check.js JOBS.json   (see shader.sh)
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
(async () => {
  const jobs = JSON.parse(fs.readFileSync(process.argv[2])), code = fs.readFileSync(path.join(__dirname, 'deep.wgsl'), 'utf8');
  const mac = process.platform === 'darwin';
  const b = await chromium.launch(mac ? { channel: 'chrome', args: ['--enable-unsafe-webgpu'] } : { args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan', '--use-vulkan=swiftshader', '--use-angle=vulkan', '--disable-vulkan-surface'] });
  const p = await b.newPage();
  p.on('pageerror', e => console.log('ERROR ' + e.message));
  await p.route('**/*', r => r.fulfill({ body: '<title>shader</title>', contentType: 'text/html' }));
  await p.goto('http://localhost/');
  console.log('adapter | ' + await p.evaluate(async code => {
    const a = await navigator.gpu.requestAdapter(); window.d = await a.requestDevice();
    window.kernel = d.createComputePipeline({ layout: 'auto', compute: { module: d.createShaderModule({ code }), entryPoint: 'item' } });
    return [a.info.vendor, a.info.architecture, a.info.description].filter(x => x).join(' ');
  }, code));
  for (const j of jobs) {
    const { seen, ms } = await p.evaluate(async j => {
      const n = j.side * j.side, both = new Float32Array(2 * j.x.length);
      j.x.forEach((v, i) => { both[2 * i] = v; both[2 * i + 1] = j.y[i]; });
      const room = (size, usage) => d.createBuffer({ size, usage });
      const job = room(48, 0x48), way = room(both.byteLength, 0x88), out = room(16 * n, 0x84), late = room(8, 0x84), back = room(16 * n, 9);
      const numbers = new ArrayBuffer(48);
      new Uint32Array(numbers, 0, 8).set([j.side, j.side, 0, j.limit, j.start, j.last, j.zero, j.zeroLast]);
      new Float32Array(numbers, 32, 3).set([j.pixel, j.julia ? 1 : 0, j.julia ? 1 : j.pixel]);
      d.queue.writeBuffer(job, 0, numbers); d.queue.writeBuffer(way, 0, both);
      const start = performance.now(), e = d.createCommandEncoder(), s = e.beginComputePass();
      s.setPipeline(kernel);
      s.setBindGroup(0, d.createBindGroup({ layout: kernel.getBindGroupLayout(0), entries: [job, way, out, late].map((buffer, binding) => ({ binding, resource: { buffer } })) }));
      s.dispatchWorkgroups(Math.ceil(j.side / 8), Math.ceil(j.side / 8)); s.end();
      e.copyBufferToBuffer(out, 0, back, 0, 16 * n); d.queue.submit([e.finish()]);
      await back.mapAsync(1);
      const all = new Float32Array(back.getMappedRange());
      return { seen: Array.from({ length: n }, (_, i) => all[4 * i]), ms: performance.now() - start };
    }, j);
    const want = j.turns.split(' ').map(Number);
    let same = 0, near = 0, side = 0;
    want.forEach((w, i) => { const g = seen[i]; if ((w < 0) !== (g < 0)) side++; else if (w < 0 || Math.abs(w - g) < 0.01) same++; else if (Math.abs(w - g) < 1) near++; });
    console.log([j.name, j.pixel.toExponential(1), want.length, same, near, want.length - same - near - side, side, ms.toFixed(1)].join(' | '));
  }
  await b.close();
})();
