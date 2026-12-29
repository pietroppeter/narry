// Films the snowman of the post Drawing with distances in its valley, for the home page (films.sh) and for the Nim forum: the eye goes
// along an arc in front of him, never behind, while a day passes. The sun rises over the mountains on the left, stands high when he is
// seen from the front, and sets behind the cabin, whose windows are lit at the end. Played there and back. Paints land.wgsl of that post with
// SwiftShader, Chromium's stand-in for a GPU: about 3 seconds a picture of 100,000 pixels for each ray.
//   node snowman.js FOLDER WIDE HIGH FRAMES [RAYS FIRST STEP]     FOLDER/0000.png and on; RAYS is 1, or 4 for soft edges; FIRST and STEP make only some of them
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
const [out, w, h, n, rays = 1, first = 0, step = 1] = process.argv.slice(2).map((x, i) => (i ? +x : x));
const post = path.join(__dirname, '../../docs/devlog/data/drawing_with_distances/land.wgsl');
// In the post the sun goes up and down in one place. Here it also has a direction, in the first spare number after the rays.
const fixed = 'return vec3f(-0.5 * cos(up), sin(up), 0.866 * cos(up));';
const code = fs.readFileSync(post, 'utf8');
if (!code.includes(fixed)) throw new Error('land.wgsl has another sunWay');
const land = code.replace(fixed, 'return vec3f(sin(frame.spare[0].y) * cos(up), sin(up), cos(frame.spare[0].y) * cos(up));');
const degrees = Math.PI / 180, front = 0.476;       // the front, and noon, are a little before the middle
function numbers(i) {
  const s = (1 - Math.cos(Math.PI * i / (n - 1))) / 2;               // slow at both ends, where the film turns back
  const turn = 1.05 * (s - front);
  const sun = s < front ? 40 - 34 * (1 - s / front) ** 2 : 40 - 46 * ((s - front) / (1 - front)) ** 2;
  const where = (-50 - 260 * s ** 1.15) * degrees;                   // from beside the mountains, round behind the eye, to the other side
  return [w, h, turn, 2.3, sun, 7, 130, 0.25, rays, where];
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
  }, land);
  fs.mkdirSync(out, { recursive: true });
  for (let i = first; i < n; i += step) {
    const file = path.join(out, String(i).padStart(4, '0') + '.png'), t0 = Date.now();
    if (fs.existsSync(file)) continue;
    const png = await p.evaluate(async numbers => {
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
    }, numbers(i));
    fs.writeFileSync(file, Buffer.from(png, 'base64'));
    console.log(i, Date.now() - t0, 'ms');
  }
  await b.close();
})();
