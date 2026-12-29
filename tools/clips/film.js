// Films a figure of a built page of the site for the band of the home page: it presses the figure's own buttons, moves its sliders or draws
// with a finger, moves the page's clock one frame at a time, and saves a square JPEG for each frame.
//   node film.js SITE FOLDER NAME [NAME ...]     SITE is the folder docs/ of a built site; writes FOLDER/NAME/0000.jpg and on. films.sh joins them
//   node film.js --list                          the name of each film and its frames a second
const http = require('http'), fs = require('fs'), path = require('path');

// ---- what a plan does with a figure `f` of a page `p`
const press = (f, words) => f.locator('button:visible', { hasText: words }).first().click({ timeout: 5000 });
const slide = (f, value, which = 0) => f.locator('input[type=range]').nth(which).evaluate((e, v) => { e.value = v; e.dispatchEvent(new Event('input', { bubbles: true })); }, value);
const there = (t) => (1 - Math.cos(2 * Math.PI * t)) / 2;                                   // 0, 1 and 0 again, slow at the ends
const ease = (t) => (t <= 0 ? 0 : t >= 1 ? 1 : (1 - Math.cos(Math.PI * t)) / 2);             // 0 to 1
// a finger on the drawing, in parts of its width and height: `finger(f, 'pointerdown', .5, .5)`
const finger = (f, kind, x, y, on = 'canvas:visible, svg:visible', which = 0) => f.locator(on).nth(which).evaluate((e, [kind, x, y]) => {
  e.setPointerCapture = () => {}; const b = e.getBoundingClientRect();
  e.dispatchEvent(new PointerEvent(kind, { clientX: b.left + x * b.width, clientY: b.top + y * b.height, pointerId: 1, isPrimary: true, bubbles: true, cancelable: true, buttons: 1, view: window }));
}, [kind, x, y]);

// ---- the films. u: the post; a: the figure; n: how many frames, fps: how many a second; ms: how far the page's clock goes for each frame;
// on, which: the drawing (else the first canvas or svg; 'large' is the largest); cut: the square, [left, top, side] in parts of the drawing's smaller side (else the middle);
// start: what is done before the first frame; step: what is done before frame i, where t goes from 0 to 1; each: every time the page asks what time it is, it is this many ms later: for a figure that computes for as long as it has time;
// gpu: a figure painted by WebGPU; hide: what is not shown, a selector; real: for a page that computes beside
// its clock (a graphics card, a worker): the clock runs by itself, and the film waits this many ms for each frame;
// pace: with `real`, what performance.now tells the page goes on by this many ms for each frame, however long the frame took: without it a slow computer makes a fast film (30 ms of each are real, so a page can still time its own work)
// twice: the frames are one full turn, and the film shows it two times
const plans = require('./films.js')({ press, slide, there, ease, finger });

if (process.argv[2] === '--list') { for (const [k, q] of Object.entries(plans)) console.log(k, q.fps); process.exit(); }
const [, , site, out, ...names] = process.argv;
const types = { '.html': 'text/html', '.js': 'text/javascript', '.mjs': 'text/javascript', '.css': 'text/css', '.wasm': 'application/wasm', '.json': 'application/json', '.svg': 'image/svg+xml' };
const server = http.createServer((q, a) => {
  let file = path.join(site, decodeURIComponent(q.url.split('?')[0])); if (file.endsWith('/')) file += 'index.html';
  fs.readFile(file, (e, d) => { a.writeHead(e ? 404 : 200, { 'content-type': types[path.extname(file)] || 'application/octet-stream' }); a.end(e ? '' : d); });
});

async function film(browser, name) {
  const q = plans[name], folder = path.join(out, name), wide = q.wide || 480;
  const p = await browser.newPage({ viewport: { width: wide, height: 1600 }, colorScheme: 'light', deviceScaleFactor: 1.5 });
  p.on('pageerror', (e) => console.log(name, 'ERROR', e.message.slice(0, 200)));
  if (!q.real) await p.clock.install();
  const tick = async (ms) => { if (q.real) await p.waitForTimeout(ms); else await p.clock.runFor(ms); };
  await p.goto(`http://localhost:${server.address().port}/devlog/${q.u}/`);
  await p.addStyleTag({ content: 'header{position:static!important}.app-drag{visibility:hidden!important}' + (q.hide ? `[data-app] ${q.hide}{visibility:hidden!important}` : '') });
  if (q.each) await p.evaluate((ms) => { let t = 0; performance.now = () => (t += ms); }, q.each);
  await tick(500);
  const f = p.locator(`[data-app="${q.a}"]`).first();
  await f.scrollIntoViewIfNeeded(); await p.waitForTimeout(400); await tick(200);
  if (q.pace) await p.evaluate(() => { const real = performance.now.bind(performance); let at = real(), from = at; performance.now = () => at + Math.min(real() - from, 30); window.goOn = (ms) => { at += ms; from = real(); }; });
  if (q.start) await q.start(p, f, tick);
  fs.rmSync(folder, { recursive: true, force: true }); fs.mkdirSync(folder, { recursive: true });
  const n = +(process.env.FRAMES || q.n), t0 = Date.now();
  // asked in one go, because a figure may write its drawing again at any moment
  const drawing = () => f.evaluate((root, [on, which]) => {
    const all = [...root.querySelectorAll(on)].filter((e) => e.getClientRects().length), size = (e) => { const b = e.getBoundingClientRect(); return b.width * b.height; };
    const e = which === 'large' ? all.sort((a, b) => size(b) - size(a))[0] : all[which];
    e.scrollIntoView({ block: 'center', behavior: 'instant' });
    const b = e.getBoundingClientRect(); return { x: b.left, y: b.top, width: b.width, height: b.height };
  }, [q.on || 'canvas, svg', q.which || 0]);
  for (let k = 0; k < n; k++) {
    const i = Math.floor(k * q.n / n), before = k ? Math.floor((k - 1) * q.n / n) : -1;     // FRAMES=8 makes a quick sample of the whole
    if (q.step) for (let j = before + 1; j <= i; j++) if (j === i || q.every) await q.step(p, f, j / q.n, j, tick);
    if (q.pace) await p.evaluate((ms) => window.goOn(ms), q.pace * (i - before));
    await tick(q.real || (q.ms || 42) * (i - before));
    const b = await drawing(), m = Math.min(b.width, b.height), [x, y, s] = q.cut || [(b.width - m) / 2 / m, (b.height - m) / 2 / m, 1];
    await p.screenshot({ path: path.join(folder, String(k).padStart(4, '0') + '.jpg'), type: 'jpeg', quality: 92, clip: { x: b.x + x * m, y: b.y + y * m, width: s * m, height: s * m } });
  }
  if (q.twice) for (let k = 0; k < n; k++) fs.copyFileSync(path.join(folder, String(k).padStart(4, '0') + '.jpg'), path.join(folder, String(n + k).padStart(4, '0') + '.jpg'));
  console.log(name, n, 'frames', Math.round((Date.now() - t0) / 1000) + ' s');
  await p.close();
}

(async () => {
  const { chromium } = require('playwright');
  await new Promise((done) => server.listen(0, done));
  // WebGPU without a graphics card; the other figures are filmed without it, and draw with the processor
  const args = ['--enable-unsafe-webgpu', '--enable-features=Vulkan', '--use-webgpu-adapter=swiftshader', '--use-vulkan=swiftshader', '--use-angle=swiftshader'];
  const plain = await chromium.launch({ args: ['--mute-audio'] }), gpu = await chromium.launch({ args });
  const queue = [...names];
  await Promise.all(Array.from({ length: +(process.env.AT_ONCE || 3) }, async () => {
    while (queue.length) { const name = queue.shift(); try { await film(plans[name].gpu ? gpu : plain, name); } catch (e) { console.log(name, 'FAILED', e.message.slice(0, 300)); } }
  }));
  await plain.close(); await gpu.close(); server.close();
})();
