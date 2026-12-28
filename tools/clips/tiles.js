// Takes the pictures of the band on the home page from the built pages of the site, in the light look: each is a figure of a post, or a part of one.
//   node tiles.js SITE FOLDER [NAME ...]     SITE is docs/devlog of a built site; writes FOLDER/NAME.png
const { chromium } = require('playwright');
const [, , site, out, ...only] = process.argv;
const press = (words) => async (p, f) => { for (const w of words) { await f.locator('button', { hasText: w }).first().click(); await p.waitForTimeout(900); } };
// name: the post, which figure of it, and what to do before the picture is taken
const plans = [
  ['julia', 'a-map-of-julia-sets', 4], ['deep', 'a-map-of-julia-sets', 7], ['twins', 'a-map-of-julia-sets', 5],
  ['ball', 'rays-through-a-glass-ball', 1], ['town', 'a-town-of-arrays', 1, async (p, f) => {
    await f.locator('input').first().evaluate((s) => { s.value = +s.min + (s.max - s.min) * 0.12; s.dispatchEvent(new Event('input', { bubbles: true })); }); await p.waitForTimeout(2500); }],
  ['land', 'a-town-of-arrays', 2], ['valley', 'drawing-with-distances', 6], ['rings', 'drawing-with-distances', 2], ['join', 'drawing-with-distances', 3],
  ['formula', 'type-a-formula', 1], ['rainbow', 'a-rainbow-from-one-drop', 1], ['drop', 'a-rainbow-from-one-drop', 2],
  ['crystal', 'how-snow-crystals-grow', 3], ['floor', 'how-snow-crystals-grow', 12], ['packard', 'how-snow-crystals-grow', 7],
  ['membrane', 'two-drums-that-sound-the-same', 10], ['modes', 'two-drums-that-sound-the-same', 6], ['drums', 'two-drums-that-sound-the-same', 4],
  ['life', 'game-of-life-on-an-array', 2, async (p, f) => { await press([/^play$/])(p, f); await p.waitForTimeout(14000); }],
  ['mandelbrot', 'a-mandelbrot-set-broadcast', 1], ['roots', 'roots-that-fly', 1, async (p, f) => { await press([/fly/])(p, f); await p.waitForTimeout(6000); }],
  ['sound', 'a-sound-as-a-picture', 3], ['digit', 'guess-the-digit-you-draw', 2], ['heal', 'heal-a-picture', 1], ['stars', 'name-that-tune', 6],
  ['magnet', 'fortran-90-in-plain-sight', 2], ['globe', 'what-happens-in-a-snow-globe', 1, press([/Shake it/])], ['few', 'a-picture-in-few-numbers', 3],
];
(async () => {
  const b = await chromium.launch();
  const queue = plans.filter((q) => !only.length || only.includes(q[0]));
  const worker = async () => {
    while (queue.length) {
      const [name, post, n, act] = queue.shift();
      const p = await b.newPage({ viewport: { width: 760, height: 1000 }, colorScheme: 'light', deviceScaleFactor: 1.5 });
      try {
        await p.goto('file://' + site + '/' + post + '/index.html', { timeout: 60000 });
        await p.waitForTimeout(1000);
        const f = p.locator('figure').nth(n - 1);
        await f.scrollIntoViewIfNeeded(); await p.waitForTimeout(1500);
        if (act) await act(p, f);
        const kind = (await f.locator('canvas').count()) ? 'canvas' : 'svg';
        await f.locator(kind).first().screenshot({ path: out + '/' + name + '.png' });
        console.log(name, kind);
      } catch (x) { console.log(name, 'failed:', x.message.slice(0, 120)); }
      await p.close();
    }
  };
  await Promise.all([worker(), worker(), worker()]);
  await b.close();
})();
