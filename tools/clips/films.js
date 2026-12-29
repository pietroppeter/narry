// The films of the band, one line or a few for each: read by film.js, which says what the words mean.
module.exports = ({ press, slide, there, ease, finger }) => ({
  town: { u: 'a-town-of-arrays', a: 'town', n: 180, fps: 12, on: 'canvas',   // a finger that crosses the canvas turns the town by 3.6 radians: 75 degrees to each side, never the back
    start: async (p, f) => { await slide(f, 14); await finger(f, 'pointerdown', 0, .5, 'canvas'); }, step: (p, f, t) => finger(f, 'pointermove', 1.3 / 3.6 * Math.sin(2 * Math.PI * t), .5, 'canvas') },
  life: { u: 'game-of-life-on-an-array', a: 'life', n: 150, fps: 12, ms: 170, start: (p, f) => press(f, /play/) },
  roots: { u: 'roots-that-fly', a: 'roots', n: 144, fps: 24, start: (p, f) => press(f, /fly/) },
  ball: { u: 'rays-through-a-glass-ball', a: 'look', n: 120, fps: 15, ms: 400, on: 'canvas', start: async (p, f, tick) => { await finger(f, 'pointerdown', 0, .5, 'canvas'); await tick(500); },
    step: async (p, f, t) => { const w = (await f.locator('canvas').boundingBox()).width; await finger(f, 'pointermove', 2 * Math.PI * 110 * t / w, .5, 'canvas'); } },
  rainbow: { u: 'a-rainbow-from-one-drop', a: 'sky', n: 90, fps: 12, hide: 'text', step: (p, f, t) => slide(f, Math.round(2 + 34 * there(t))) },
  few: { u: 'a-picture-in-few-numbers', a: 'sums', n: 72, fps: 8, on: 'canvas', step: (p, f, t) => slide(f, Math.round(1 + 39 * ease(t / .8) ** 1.5)) },
  mandelbrot: { u: 'a-mandelbrot-set-broadcast', a: 'mandelbrot', n: 80, fps: 12, ms: 40, cut: [.16, .03, .88], start: (p, f) => press(f, /^again$/) },
  heal: { u: 'heal-a-picture', a: 'heal', n: 48, fps: 12, ms: 24, start: async (p, f) => { await press(f, /lose 9/); await press(f, /heal/); } },
  line: { u: 'watch-a-line-learn', a: 'learn', n: 120, fps: 15, start: async (p, f) => { await press(f, /forget/); await press(f, /learn/); } },
  cache: { u: 'a-product-that-fits-the-cache', a: 'product', n: 120, fps: 12, ms: 80, start: (p, f) => press(f, /play/) },
  crank: { u: 'a-snowflake-with-a-crank', a: 'crank', n: 100, fps: 15, ms: 85, on: 'canvas', cut: [.1, .02, .96], start: (p, f) => press(f, /turn it/) },
  globe: { u: 'what-happens-in-a-snow-globe', a: 'globe', n: 75, fps: 15, ms: 22, on: 'canvas', start: (p, f) => press(f, /shake/i) },
  crystal: { u: 'how-snow-crystals-grow', a: 'grow', n: 80, fps: 15, ms: 60, each: 9, on: 'canvas', start: (p, f) => press(f, '▶') },
  formula: { u: 'type-a-formula', a: 'landscape', n: 45, twice: true, fps: 15, real: 80, pace: 1000 * Math.PI / 90, on: 'canvas', start: (p, f) => press(f, 'a stone in water') },
  shader: { u: 'what-is-a-shader', a: 'line', n: 90, fps: 15, gpu: true, real: 70, pace: 33, on: 'canvas', start: (p, f) => press(f, 'five waves') },
  // stopped, and one generation for each picture: the gun is back where it was after thirty
  guns: { u: 'the-game-of-life-on-a-gpu', a: 'board', n: 60, fps: 12, gpu: true, real: 60, on: 'canvas', cut: [.46, .4, .6], start: async (p, f, tick) => { await press(f, 'glider gun'); await tick(5000); await press(f, /stop/); await tick(500); },
    step: (p, f) => press(f, 'one generation') },
  // the small picture is the map: the finger moves it under the ring, and the large one is the Julia set of the place in the ring
  julia: { u: 'a-map-of-julia-sets', a: 'atlas', n: 60, fps: 12, gpu: true, real: 200, on: 'canvas', which: 'large', start: async (p, f, tick) => { await tick(1500); await press(f, /Swap/); await tick(500); await press(f, /Full screen/); await tick(1500); await finger(f, 'pointerdown', .5, .5, 'canvas:visible', 0); },
    step: (p, f, t) => finger(f, 'pointermove', .5 + .2 * Math.sin(2 * Math.PI * t), .5 + .2 * there(t), 'canvas:visible', 0) },
  modes: { u: 'two-drums-that-sound-the-same', a: 'drums', n: 40, fps: 5, ms: 50, hide: 'svg text', cut: [-.03, .04, .95], start: (p, f) => press(f, /hit A/) },
  stars: { u: 'name-that-tune', a: 'listen', n: 50, fps: 12, real: 80, cut: [.3, .05, .74], start: (p, f) => press(f, /again/) },
  sound: { u: 'a-sound-as-a-picture', a: 'lens', n: 72, fps: 12, cut: [.3, .06, .74], step: (p, f, t, i) => (i % 24 === 0 ? press(f, ['256 ms', '64 ms', '16 ms'][i / 24]) : 0) },
  flakes: { u: 'what-is-the-sound-of-snow', a: 'steps', n: 30, fps: 12, real: 40, cut: [.3, .09, .68], start: async (p, f, tick) => { await press(f, /20 °C/); await tick(1000); } },
  walk: { u: 'a-walk-made-from-numbers', a: 'two', n: 72, fps: 12, which: 1, cut: [.4, .095, .56], step: (p, f, t, i) => (i % 12 === 0 ? press(f, 'make another') : 0) },
  // a sighting drawn aside and back, and the orbit follows
  planet: { u: 'a-planet-lost-and-found', a: 'planet', n: 110, fps: 15, which: 2, start: (p, f) => finger(f, 'pointerdown', .9, .5, '[data-i=strip]'), step: (p, f, t) => finger(f, 'pointermove', .9, .5 + .4 * Math.sin(2 * Math.PI * t), '[data-i=strip]') },
  ladybird: { u: 'why-many-dimensions', a: 'clip', n: 96, fps: 12, cut: [.08, 0, .82], start: (p, f) => press(f, /play/) },
  why: { u: 'why-arrays', a: 'memories', n: 80, fps: 10, which: 'large', step: (p, f, t, i) => (i % 20 === 0 ? press(f, ['one reading', 'day 1', 'every evening', 'everything'][i / 20]) : 0) },
  pictures: { u: 'pictures-of-an-array', a: 'mosaic', n: 80, fps: 10, step: (p, f, t, i) => (i % 10 === 0 ? press(f, ['(48, 4)', '(32, 6)', '(24, 8)', '(16, 12)', '(8, 24)', '(16, 12)', '.T', '[::-1]'][i / 10]) : 0) },
  missing: { u: 'a-number-that-is-not-there', a: 'week', n: 70, fps: 10, cut: [0, 0, 1], step: (p, f, t, i) => (i % 10 === 5 ? f.locator('[data-i]').nth(Math.floor(i / 10)).click({ force: true }) : 0) },
  nan: { u: 'not-a-number-a-biography', a: 'tiny', n: 64, fps: 8, cut: [0, .1, 1], step: (p, f, t, i) => f.locator(`[data-i="${i * 2 + 1}"]`).first().dispatchEvent('click') },
  // the last three run Python in the page: it wakes first
  digit: { u: 'guess-the-digit-you-draw', a: 'digit', n: 70, fps: 12, real: 40, start: async (p, f, tick) => { await press(f, /Wake/); await f.locator('.app-guess', { hasText: 'Show me' }).waitFor({ timeout: 60000 }); },
    step: async (p, f, t, i) => { const line = [[.36, .14], [.3, .58], [.76, .58], [.62, .3], [.6, .9]], k = i / 9, at = (k) => { const j = Math.min(Math.floor(k), 3), u = Math.min(k - j, 1); return [0, 1].map((c) => line[j][c] + u * (line[j + 1][c] - line[j][c])); };
      const pen = (kind, k) => finger(f, kind, ...at(k), '.app-touch svg');
      if (i === 0) await pen('pointerdown', 0); else if (i < 18) await pen('pointermove', k); else if (i === 18) { await pen('pointermove', 1.999); await pen('pointerup', 1.999); }
      else if (i === 24) await pen('pointerdown', 3); else if (i > 24 && i < 34) await pen('pointermove', 3 + (i - 24) / 10); else if (i === 34) { await pen('pointermove', 4); await pen('pointerup', 4); } } },
  playground: { u: 'a-playground-in-python', a: 'playground', n: 110, fps: 15, real: 1, on: '.app-stage', start: async (p, f, tick) => { await press(f, 'Run'); await f.locator('.app-where', { hasText: 'pictures' }).waitFor({ timeout: 60000 }); await press(f, 'Run'); await tick(60); } },
  pyscript: { u: 'narry-in-pyscript', a: 'python', n: 90, fps: 12, real: 30, on: 'textarea', cut: [0, 0, 2.6], start: async (p, f, tick) => { await press(f, 'Run'); await f.locator('.app-where', { hasText: 'It took' }).waitFor({ timeout: 60000 }); },
    step: async (p, f, t, i) => { const words = 'import narry as ny\n\nx = ny.reshape(ny.arange(12), (3, 4))\nx * x'; if (i <= 60) await f.locator('textarea').fill(words.slice(0, Math.ceil(words.length * i / 60))); if (i === 62) await press(f, 'Run'); } },
});
