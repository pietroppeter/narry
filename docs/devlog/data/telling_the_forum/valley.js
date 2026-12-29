// Films the snowy valley of the post Drawing with distances for the forum: what a ray learns, one layer after the other, while the eye
// goes around the snowman, then the sun going up. Paints ../drawing_with_distances/land.wgsl with SwiftShader, Chromium's stand-in for a GPU.
//   node valley.js FOLDER [FIRST LAST]     FOLDER/0000.png and on
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
const [out, first = 0, last = 999] = process.argv.slice(2);
const [w, h] = [420, 280], frames = [];
const layers = 6, each = 6, day = 30, total = layers * each + day;   // the layers 1 to 6, then the whole picture from night to noon
for (let i = 0; i < total; i++) {
  const k = Math.max(0, (i - layers * each) / (day - 1)), smooth = k * k * (3 - 2 * k);
  const layer = i < layers * each ? 1 + Math.floor(i / each) : 7;
  frames.push([w, h, 0.35 + 0.75 * i / total, 2.6, layer < 7 ? 14 : -6 + 46 * smooth, layer, 160, 0.25, 1]);
}
(async () => {
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-angle=vulkan', '--disable-vulkan-surface'] });
  const p = await b.newPage();
  await p.route('**/*', r => r.fulfill({ contentType: 'text/html', body: '<canvas></canvas>' }));
  await p.goto('http://localhost/');
  await p.evaluate(async code => {
    window.d = await (await navigator.gpu.requestAdapter()).requestDevice();
    const m = d.createShaderModule({ code });
    window.pipe = await d.createRenderPipelineAsync({ layout: 'auto', vertex: { module: m }, fragment: { module: m, targets: [{ format: 'rgba8unorm' }] } });
  }, fs.readFileSync(path.join(__dirname, '../drawing_with_distances/land.wgsl'), 'utf8'));
  for (let i = +first; i <= Math.min(+last, total - 1); i++) {
    const t0 = Date.now();
    const png = await p.evaluate(async ({ numbers }) => {
      const [w, h] = numbers;
      const u = d.createBuffer({ size: 64, usage: 0x48 });
      d.queue.writeBuffer(u, 0, new Float32Array(numbers));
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
      return c.toDataURL('image/png').split(',')[1];
    }, { numbers: frames[i] });
    fs.writeFileSync(path.join(out, String(i).padStart(4, '0') + '.png'), Buffer.from(png, 'base64'));
    if (i % 12 === 0) console.log(i, Date.now() - t0, 'ms');
  }
  await b.close();
})();
