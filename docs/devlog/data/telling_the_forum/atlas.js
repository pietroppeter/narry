// Films the figure of the post A map of Julia sets (the built page) for the forum: a finger takes the map around, so that the ring in its
// middle walks along the edge of the set and the Julia set in the square changes; then the finger stops at a place and the map comes closer.
//   node atlas.js FOLDER [test]     about five minutes: SwiftShader stands in for the GPU, and the page opens again for every frame, by its own link
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
const site = path.join(__dirname, '../../..'), [out, test] = process.argv.slice(2);
const deep = [-0.743643887037158704, 0.131825904205311970], deepText = ['-0.743643887037158704752191506114774', '0.131825904205311970493132056385139'];
const whole = 3.1, WALK = 64, REST = 6, DIVE = 60, END = 9e-6;
// a little outside the edge of the large part of the set; the walk ends where the dive begins
const edge = a => [1.03 * (Math.cos(a) / 2 - Math.cos(2 * a) / 4), 1.03 * (Math.sin(a) / 2 - Math.sin(2 * a) / 4)];
const ease = t => t * t * (3 - 2 * t);
const frames = [];
for (let i = 0; i < WALK; i++) {
  const t = i / (WALK - 1), a = Math.PI * (1 - .03) - 2 * Math.PI * .97 * ease(t), near = Math.min(1, t * 6), last = ease(Math.max(0, (t - .85) / .15));
  let c = edge(a); c = [-.65 + (c[0] + .65) * ease(near), c[1] * ease(near)];
  frames.push({ c: [c[0] + (deep[0] - c[0]) * last, c[1] + (deep[1] - c[1]) * last], width: whole, finger: Math.min(1, i / 4, 1) });
}
for (let i = 0; i < REST; i++) frames.push({ c: deep, width: whole, finger: Math.max(0, 1 - i / 3) });
for (let i = 1; i <= DIVE; i++) frames.push({ text: deepText, c: deep, width: whole * Math.pow(END / whole, i / DIVE), finger: 0 });
if (test) frames.splice(0, frames.length, ...[.02, .003, 4e-4, 5e-5, 6e-6, 5e-7, 4e-8, 4e-9].map(width => ({ text: deepText, c: deep, width, finger: 0 })));
(async () => {
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-angle=vulkan', '--disable-vulkan-surface'] });
  const kinds = { '.html': 'text/html', '.css': 'text/css', '.js': 'text/javascript', '.woff2': 'font/woff2', '.svg': 'image/svg+xml' };
  const worker = async (k, of) => {
    const p = await b.newPage({ viewport: { width: 420, height: 844 }, deviceScaleFactor: 1.25, colorScheme: 'light', reducedMotion: 'reduce' });
    p.on('pageerror', e => console.log('ERROR ' + e.message));
    await p.route('**/*', r => {
      const file = path.join(site, new URL(r.request().url()).pathname);
      return fs.existsSync(file) && fs.statSync(file).isFile() ? r.fulfill({ body: fs.readFileSync(file), contentType: kinds[path.extname(file)] || 'application/octet-stream' }) : r.fulfill({ status: 404, body: '' });
    });
    // as in ../a_map_of_julia_sets/browser.js: the shader paints a texture, which `shown` puts in an image over the canvas
    await p.addInitScript(() => {
      if (!window.GPUQueue) return;                            // the empty page between two frames
      const plain = HTMLCanvasElement.prototype.getContext, submit = GPUQueue.prototype.submit;
      window.lastWork = 0;
      GPUQueue.prototype.submit = function (list) { window.busy = (window.busy || 0) + 1; const r = submit.call(this, list);
        this.onSubmittedWorkDone().then(() => { window.busy--; window.lastWork = performance.now(); }); return r; };
      HTMLCanvasElement.prototype.getContext = function (kind, ...more) {
        if (kind !== 'webgpu') return plain.call(this, kind, ...more);
        const canvas = this;
        return { configure(c) { canvas.set = c; }, getCurrentTexture() {
          return canvas.last = canvas.set.device.createTexture({ size: [canvas.width, canvas.height], format: canvas.set.format, usage: 17 });
        } };
      };
      window.shown = async canvas => {
        const d = canvas.set.device, w = canvas.last.width, h = canvas.last.height, row = Math.ceil(w / 64) * 256;
        const to = d.createBuffer({ size: row * h, usage: 9 }), e = d.createCommandEncoder();
        e.copyTextureToBuffer({ texture: canvas.last }, { buffer: to, bytesPerRow: row }, [w, h]);
        d.queue.submit([e.finish()]);
        await to.mapAsync(1);
        const from = new Uint8Array(to.getMappedRange()), image = new ImageData(w, h), turned = canvas.set.format.startsWith('bgra');
        for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) for (let k = 0; k < 4; k++)
          image.data[4 * (y * w + x) + k] = from[y * row + 4 * x + (turned && k < 3 ? 2 - k : k)];
        const c = document.createElement('canvas'); c.width = w; c.height = h; plain.call(c, '2d').putImageData(image, 0, 0);
        const i = new Image(); i.src = c.toDataURL(); i.style.cssText = 'position:absolute;left:0;top:0;width:100%;height:100%';
        canvas.after(i); await i.decode();
      };
    });
    for (let i = k; i < frames.length; i += of) {
      const f = frames[i], name = path.join(out, String(i).padStart(4, '0') + '.png');
      if (fs.existsSync(name)) continue;
      const [x, y] = f.text || f.c.map(v => v.toFixed(12));
      await p.goto('about:blank');
      await p.goto(`http://localhost/devlog/a-map-of-julia-sets/index.html#at=${x},${y},${f.width.toExponential(4)},0`);
      await p.locator('.app-two-views').evaluate(e => e.scrollIntoView({ behavior: 'instant' }));   // it starts when it is seen
      await p.waitForSelector('.app-map canvas');
      await p.waitForFunction(() => window.lastWork > 0 && !window.busy && performance.now() - window.lastWork > 900, null, { timeout: 300000, polling: 100 });
      const r = await p.evaluate(async ({ f, whole }) => {
        document.querySelector('.app-two-views .app-drag').hidden = true;
        document.querySelector('.app-two-views').classList.add('awake');
        for (const c of document.querySelectorAll('.app-two-views canvas')) await shown(c);
        const v = document.querySelector('.app-two-views'); window.scrollTo(0, v.getBoundingClientRect().top + scrollY - 60);
        const r = v.getBoundingClientRect(), scale = r.width / whole;
        // the finger holds the map, so it moves the other way
        v.insertAdjacentHTML('beforeend', `<i style="position:absolute;z-index:3;width:38px;height:38px;margin:-19px;border-radius:50%;background:#fff;opacity:${f.finger * .5};box-shadow:0 0 0 2px #0004;left:${r.width * .33 - (f.c[0] + .65) * scale * .9}px;top:${r.height * .62 + f.c[1] * scale * .9}px"></i>`);
        return { x: r.x, y: r.y, width: r.width, height: r.height };
      }, { f, whole });
      await p.screenshot({ path: name, clip: r });
    }
  };
  await Promise.all([0, 1, 2].map(k => worker(k, 3)));
  console.log(fs.readdirSync(out).length + ' of ' + frames.length + ' frames');
  await b.close();
})();
