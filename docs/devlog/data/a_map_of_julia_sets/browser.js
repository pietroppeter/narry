// Opens the built page in a headless Chromium of a phone's size, uses the explorer with two fingers, says what it answers, and saves
// pictures:  node browser.js OUT [nogpu]   (after building the page)
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
(async () => {
  const out = process.argv[2], noGpu = process.argv[3] === 'nogpu', site = path.join(__dirname, '../../..');
  const b = await chromium.launch({ args: noGpu ? [] : ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-angle=vulkan', '--disable-vulkan-surface'] });
  const p = await b.newPage({ viewport: { width: 390, height: 844 }, deviceScaleFactor: 2, hasTouch: true, isMobile: true, reducedMotion: 'reduce' });   // no flights: a place is there at once
  p.on('pageerror', e => console.log('ERROR ' + e.message));
  p.on('console', m => console.log('console: ' + m.text()));
  const kinds = { '.html': 'text/html', '.css': 'text/css', '.js': 'text/javascript', '.woff2': 'font/woff2', '.svg': 'image/svg+xml' };
  await p.route('**/*', r => {
    const file = path.join(site, new URL(r.request().url()).pathname);
    return fs.existsSync(file) && fs.statSync(file).isFile() ? r.fulfill({ body: fs.readFileSync(file), contentType: kinds[path.extname(file)] || 'application/octet-stream' }) : r.fulfill({ status: 404, body: '' });
  });
  // this Chromium cannot show a canvas that a GPU paints, so the shader paints a texture, which `shown` puts in an image over the canvas
  if (!noGpu) await p.addInitScript(() => {
    const plain = HTMLCanvasElement.prototype.getContext;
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
      const old = canvas.parentElement.querySelector('img'); if (old) old.remove();
      const i = new Image(); i.src = c.toDataURL(); i.style.cssText = 'position:absolute;left:0;top:0;width:100%;height:100%;pointer-events:none';
      canvas.after(i); await i.decode();
    };
  });
  await p.goto('http://localhost/devlog/a-map-of-julia-sets/index.html');
  console.log('page is ' + await p.evaluate(() => document.documentElement.scrollWidth) + ' wide');
  const app = p.locator('[data-app=atlas]'), views = p.locator('.app-two-views');
  await app.scrollIntoViewIfNeeded();
  await p.waitForSelector('.app-map canvas');
  const still = async name => {        // waits until nothing is being made any more, then takes a picture
    await p.waitForTimeout(noGpu ? 6000 : 2500);
    if (!noGpu) await p.evaluate(async () => { for (const c of document.querySelectorAll('.app-two-views canvas')) await shown(c); });
    await views.evaluate(e => window.scrollTo(0, e.getBoundingClientRect().top + scrollY - 60));
    await p.waitForTimeout(100);
    await p.screenshot({ path: path.join(out, name + '.png') });
    await p.evaluate(() => document.querySelectorAll('.app-two-views img').forEach(i => i.remove()));
    console.log(name + ' | ' + (await app.locator('[data-facts]').innerText()).replace(/\n/g, ' | '));
  };
  const cdp = await p.context().newCDPSession(p);
  const touch = (type, points) => cdp.send('Input.dispatchTouchEvent', { type, touchPoints: points.map(([x, y], id) => ({ x, y, id })) });
  const go = async (from, to, steps = 12) => {
    await touch('touchStart', from);
    for (let i = 1; i <= steps; i++) { await touch('touchMove', from.map(([x, y], k) => [x + (to[k][0] - x) * i / steps, y + (to[k][1] - y) * i / steps])); await p.waitForTimeout(20); }
    await touch('touchEnd', []);
  };
  const steps = {
    start: async () => {},
    drag: async () => {
      const r = await views.boundingBox(), y0 = await p.evaluate(() => scrollY);
      await p.touchscreen.tap(r.x + 80, r.y + 120); await p.waitForTimeout(1500);
      console.log('touch-action: ' + await p.evaluate(() => getComputedStyle(document.querySelector('.app-map canvas')).touchAction + ' ' + document.querySelector('.app-two-views').className));
      await go([[r.x + 150, r.y + 200]], [[r.x + 90, r.y + 260]]);
      console.log('scrolled by the drag: ' + (await p.evaluate(() => scrollY) - y0));
    },
    pinch: async () => { const r = await views.boundingBox(); await go([[r.x + 140, r.y + 140], [r.x + 220, r.y + 220]], [[r.x + 60, r.y + 60], [r.x + 290, r.y + 290]]); },
    path: async () => { await app.locator('[data-place="0"]').click(); await p.waitForTimeout(3000); await app.locator('[data-do=path]').click(); await p.waitForTimeout(2500); },
    seahorses: async () => { await app.locator('[data-place="1"]').click(); await p.waitForTimeout(4000); },
    twins: async () => { await app.locator('[data-place="2"]').click(); await p.waitForTimeout(6000); },
    star: async () => { await app.locator('[data-place="3"]').click(); await p.waitForTimeout(20000); },
    deepest: async () => { await app.locator('[data-place="4"]').click(); await p.waitForTimeout(45000); },
    full: async () => { await app.locator('[data-do=full]').click(); await p.waitForTimeout(9000); },
  };
  const only = (process.env.STEPS || Object.keys(steps).join(',')).split(',');
  for (const name of only) { await steps[name](); await still(name); }
  await b.close();
})();
