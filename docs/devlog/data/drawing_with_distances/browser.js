// Opens the built page in a headless Chromium of a phone's size, presses and drags the four figures, says what they answer, and
// saves pictures of them:  node browser.js OUT   (from any folder, after building the page)
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
(async () => {
  const out = process.argv[2], site = path.join(__dirname, '../../..');
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-angle=vulkan', '--disable-vulkan-surface'] });
  const p = await b.newPage({ viewport: { width: 390, height: 844 }, deviceScaleFactor: 2 });
  p.on('pageerror', e => console.log('ERROR ' + e.message));
  const kinds = { '.html': 'text/html', '.css': 'text/css', '.js': 'text/javascript', '.woff2': 'font/woff2', '.svg': 'image/svg+xml' };
  await p.route('**/*', r => {
    const file = path.join(site, new URL(r.request().url()).pathname);
    return fs.existsSync(file) && fs.statSync(file).isFile() ? r.fulfill({ body: fs.readFileSync(file), contentType: kinds[path.extname(file)] || 'application/octet-stream' }) : r.fulfill({ status: 404, body: '' });
  });
  // this Chromium cannot show a canvas that a GPU paints, so the shader paints a texture, which `shown` puts in an image over the canvas
  await p.addInitScript(() => {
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
      let sum = 0;
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) for (let k = 0; k < 4; k++)
        sum += image.data[4 * (y * w + x) + k] = from[y * row + 4 * x + (turned && k < 3 ? 2 - k : k)];
      const c = document.createElement('canvas'); c.width = w; c.height = h; plain.call(c, '2d').putImageData(image, 0, 0);
      const old = canvas.parentElement.querySelector('img'); if (old) old.remove();
      const i = new Image(); i.src = c.toDataURL(); i.style.cssText = 'position:absolute;left:0;top:0;width:100%;pointer-events:none';
      canvas.after(i); await i.decode();
      return Math.round(sum / (w * h * 4));
    };
  });
  await p.goto('http://localhost/devlog/drawing-with-distances/index.html');
  const wide = await p.evaluate(() => document.documentElement.scrollWidth);
  console.log('page is ' + wide + ' wide');
  const drag = async (what, from, to) => {
    const r = await p.locator(what).boundingBox();
    const at = ([x, y]) => [r.x + x * r.width, r.y + y * r.height];
    await p.mouse.move(...at(from)); await p.mouse.down(); await p.mouse.move(...at(to), { steps: 4 }); await p.mouse.up();
  };
  const save = async name => p.locator(`figure:has([data-app=${name.split('-')[0]}])`).screenshot({ path: path.join(out, name + '.png') });
  const facts = name => p.locator(`[data-app=${name}] [data-facts]`).textContent();
  const plane = p.locator('[data-app=plane]');
  await plane.scrollIntoViewIfNeeded(); await save('plane-1');
  await plane.locator('[data-choose="4"]').click();
  await plane.locator('.app-photo').scrollIntoViewIfNeeded();
  await drag('[data-app=plane] .app-photo svg', [0.7, 0.3], [0.45, 0.8]);
  console.log('plane | ' + await facts('plane')); await save('plane-2');
  const walk = p.locator('[data-app=walk]');
  await walk.scrollIntoViewIfNeeded(); await save('walk-1');
  await drag('[data-app=walk] [data-side]', [0.5, 0.5], [0.47, 0.42]);
  console.log('walk | ' + await facts('walk')); await save('walk-2');
  const gpu = async (name, act) => {
    const f = p.locator(`[data-app=${name}]`);
    await f.scrollIntoViewIfNeeded();
    if (act) { await f.locator('[data-facts]').evaluate(e => { e.textContent = ''; }); await act(f); }
    await p.waitForFunction(n => /stops:.* ms/.test(document.querySelector(`[data-app=${n}] [data-facts]`).textContent), name, { timeout: 90000 });
    const mean = await f.locator('canvas').evaluate(c => shown(c));
    console.log(`${name} | ${await facts(name)} | mean ${mean} of 255 | hint ${await f.locator('.app-drag').isVisible() ? 'shown' : 'gone'}`);
    await save(name + (act ? '-2' : '-1'));
  };
  await gpu('land');
  await gpu('land', async f => { await f.locator('[data-slide-to="-14"]').evaluate(e => e.click()); await drag('[data-app=land] canvas', [0.6, 0.5], [0.45, 0.5]); });
  await gpu('layers');
  await gpu('layers', async f => { await f.locator('[data-choose="0"]').click(); });
  await b.close();
})();
