// Paints land.wgsl without a page, in a headless Chromium whose stand-in for a GPU is SwiftShader, and saves PNG files:
//   [LAND=other.wgsl] node still.js OUT WIDE HIGH 'name turn lift sun layer steps soft rays' ...
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
(async () => {
  const [out, w, h, ...pictures] = process.argv.slice(2);
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-angle=vulkan', '--disable-vulkan-surface'] });
  const p = await b.newPage();
  await p.route('**/*', r => r.fulfill({ contentType: 'text/html', body: '<canvas></canvas>' }));
  await p.goto('http://localhost/');
  const code = fs.readFileSync(process.env.LAND || path.join(__dirname, 'land.wgsl'), 'utf8');
  for (const line of pictures) {
    const [name, turn, lift, sun, layer, steps, soft, rays] = line.split(' ');
    const got = await p.evaluate(async ({ code, w, h, numbers }) => {
      if (!window.d) window.d = await (await navigator.gpu.requestAdapter()).requestDevice();
      const m = d.createShaderModule({ code });
      const wrong = (await m.getCompilationInfo()).messages.filter(x => x.type === 'error').map(x => x.lineNum + ': ' + x.message);
      if (wrong.length) return { wrong };
      const pipe = await d.createRenderPipelineAsync({ layout: 'auto', vertex: { module: m }, fragment: { module: m, targets: [{ format: 'rgba8unorm' }] } });
      const t0 = performance.now();
      const u = d.createBuffer({ size: 64, usage: 0x48 });
      d.queue.writeBuffer(u, 0, new Float32Array([w, h, ...numbers]));
      const t = d.createTexture({ size: [w, h], format: 'rgba8unorm', usage: 17 }), row = Math.ceil(w / 64) * 256;
      const back = d.createBuffer({ size: row * h, usage: 9 }), e = d.createCommandEncoder();
      const s = e.beginRenderPass({ colorAttachments: [{ view: t.createView(), loadOp: 'clear', storeOp: 'store' }] });
      s.setPipeline(pipe);
      s.setBindGroup(0, d.createBindGroup({ layout: pipe.getBindGroupLayout(0), entries: [{ binding: 0, resource: { buffer: u } }] }));
      s.draw(3); s.end();
      e.copyTextureToBuffer({ texture: t }, { buffer: back, bytesPerRow: row }, [w, h]);
      d.queue.submit([e.finish()]);
      await back.mapAsync(1);
      const from = new Uint8Array(back.getMappedRange()), image = new ImageData(w, h);
      for (let y = 0; y < h; y++) image.data.set(from.subarray(y * row, y * row + 4 * w), 4 * y * w);
      const c = document.querySelector('canvas'); c.width = w; c.height = h; c.getContext('2d').putImageData(image, 0, 0);
      return { png: c.toDataURL('image/png'), ms: performance.now() - t0 };
    }, { code, w: +w, h: +h, numbers: [turn, lift, sun, layer, steps, soft, rays].map(Number) });
    if (got.wrong) { console.log('ERROR ' + got.wrong.join('\n')); process.exit(1); }
    fs.writeFileSync(path.join(out, name + '.png'), Buffer.from(got.png.split(',')[1], 'base64'));
    console.log(name, Math.round(got.ms) + ' ms');
  }
  await b.close();
})();
