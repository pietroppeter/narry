// Presses the figures in a headless Chromium, whose stand-in for a GPU is SwiftShader, and writes what they say:
//   nim js -d:release -o:/tmp/app.js app.nim && node browser.js /tmp/app.js [board or sizes] [folder for pictures] > browser.txt
const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan',
    '--use-vulkan=swiftshader', '--use-angle=vulkan', '--disable-vulkan-surface'] });
  const p = await b.newPage({ viewport: { width: 390, height: 844 } });
  p.on('pageerror', e => console.log('ERROR ' + e.message));
  p.on('console', m => m.type() === 'error' && console.log('ERROR ' + m.text()));
  await p.route('**/*', r => r.fulfill({ contentType: 'text/html', body: `<style>canvas { display: block; width: 100%; aspect-ratio: 3 / 2 } [hidden] { display: none }</style>
    <body><style>html { --secondary: #0E6E9E; --primary: #8E3A93; --paper: #fff }</style><div class="app" data-app="board"></div><div class="app" data-app="places"></div><div class="app" data-app="sizes"></div>` }));
  // this Chromium cannot show a canvas that a GPU paints, so the shader paints a texture, which `shown` reads back (browser.js of What is a shader?)
  await p.addInitScript(() => {
    globalThis.narryLargest = 256;
    const plain = HTMLCanvasElement.prototype.getContext;
    HTMLCanvasElement.prototype.getContext = function (kind, ...more) {
      if (kind !== 'webgpu') return plain.call(this, kind, ...more);
      const canvas = this;
      return { configure(c) { canvas.set = c; }, getCurrentTexture() {
        if (canvas.last) canvas.last.destroy();
        return canvas.last = canvas.set.device.createTexture({ size: [canvas.width, canvas.height], format: canvas.set.format, usage: 17 });
      } };
    };
    window.shown = async canvas => {
      const d = canvas.set.device, w = canvas.width, h = canvas.height, row = Math.ceil(w / 64) * 256;
      const to = d.createBuffer({ size: row * h, usage: 9 }), e = d.createCommandEncoder();
      e.copyTextureToBuffer({ texture: canvas.last }, { buffer: to, bytesPerRow: row }, [w, h]);
      d.queue.submit([e.finish()]);
      await to.mapAsync(1);
      const from = new Uint8Array(to.getMappedRange()), image = new ImageData(w, h), turned = canvas.set.format.startsWith('bgra');
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) for (let b = 0; b < 4; b++)
        image.data[4 * (y * w + x) + b] = from[y * row + 4 * x + (turned && b < 3 ? 2 - b : b)];
      const c = new OffscreenCanvas(w, h);
      c.getContext('2d').putImageData(image, 0, 0);
      const f = new FileReader(), done = new Promise(r => f.onload = () => r(f.result));
      f.readAsDataURL(await c.convertToBlob());
      return done;
    };
  });
  await p.goto('http://localhost/');
  await p.addScriptTag({ path: process.argv[2] });
  const board = p.locator('[data-app=board]'), sizes = p.locator('[data-app=sizes]');
  if (process.argv[3] !== 'sizes') {
    const facts = async () => (await board.locator('[data-facts]').textContent()).trim();
    await board.locator('[data-start=gun]').click();
    await p.waitForFunction(() => /generation [1-9]/.test(document.querySelector('[data-facts]').textContent));
    const picture = async name => {                 // the last picture that the shader painted
      await p.waitForTimeout(1500);
      const url = await p.evaluate(() => shown(document.querySelector('[data-app=board] canvas')));
      if (process.argv[4]) require('fs').writeFileSync(process.argv[4] + '/' + name + '.png', Buffer.from(url.split(',')[1], 'base64'));
    };
    await p.waitForTimeout(3000);
    await picture('gun');
    console.log('board | ' + await facts());
    for (const name of ['line', 'random', 'pentomino']) {
      await board.locator(`[data-start=${name}]`).click();
      await p.waitForTimeout(3000);
      await picture(name);
      console.log(name + ' | ' + await facts());
    }
    // a stroke of the finger on an empty board
    await board.locator('[data-start=clear]').click();
    await board.locator('[data-play]').click();
    const box = await board.locator('canvas').boundingBox();
    await p.mouse.move(box.x + 60, box.y + 60);
    await p.mouse.down();
    for (let k = 0; k <= 20; k++) await p.mouse.move(box.x + 60 + 12 * k, box.y + 110 + 50 * Math.sin(k / 3));
    await p.mouse.up();
    await picture('stroke');
  }
  if (process.argv[3] !== 'board') {
    if (process.env.TALK) setInterval(async () => console.log(await sizes.textContent()), 4000);
    await sizes.locator('button').click();
    await p.waitForFunction(() => /( alive\.|wrong|stopped)/.test(document.querySelector('[data-app=sizes] .app-note').textContent), null, { timeout: 400000 });
    console.log('sizes | ' + await sizes.locator('.app-note').textContent());
    for (const l of await sizes.locator('tbody tr').all()) console.log('sizes | ' + (await l.locator('td').allTextContents()).join(' | '));
  }
  await b.close();
})();
