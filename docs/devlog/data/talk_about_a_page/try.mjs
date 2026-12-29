// Tries the review mode on a built page, in Chromium at a phone's size: the small bar, the comment's box, both
// moved, and Talk with a stand-in for the voice that stops by itself and starts a phrase over, as Safari may.
//   node docs/devlog/data/talk_about_a_page/try.mjs PAGE.html [FOLDER FOR PICTURES]
import { createRequire } from 'node:module';
import path from 'node:path';
import assert from 'node:assert';
const { chromium, devices } = createRequire(import.meta.url)('playwright');
const [file, shots] = process.argv.slice(2), url = 'file://' + path.resolve(file);
const browser = await chromium.launch();
const context = await browser.newContext({ ...devices['iPhone 13'] });
const page = await context.newPage(), errors = [];
page.on('pageerror', e => errors.push(e.message));
await context.addInitScript(() => {
  window.voices = [];
  window.SpeechRecognition = window.webkitSpeechRecognition = class {
    start() { window.voices.push(this); this.res = []; setTimeout(() => this.onstart(), 20); }
    stop() { setTimeout(() => this.onend(), 50); }
    abort() { setTimeout(() => this.onend(), 20); }
    hear(i, transcript, isFinal) { this.res[i] = Object.assign([{ transcript }], { isFinal }); this.onresult({ resultIndex: i, results: this.res }); }
  };
});
const rest = ms => page.waitForTimeout(ms);
const shot = async n => { if (shots) await page.screenshot({ path: path.join(shots, n + '.png') }); };
const hear = (t, f = false) => page.evaluate(([t, f]) => window.voices.at(-1).hear(0, t, f), [t, f]);
const does = what => `.rv-bar [data-do="${what}"]`;
const box = s => page.locator(s).boundingBox();
const text = () => page.inputValue('.rv-export textarea');

// a reader who never reviewed sees no ✎
await page.goto(url);
assert.equal(await page.isVisible('.rv-bar'), false, 'nothing floats for a new reader');
await page.tap('.rv-toggle');
assert.ok(await page.isVisible(does('add'))); await shot('1-open');
assert.equal(await page.isVisible(does('export')), false, 'nothing to export yet');

// a comment on selected words, then the box
await page.evaluate(() => {
  const p = [...document.querySelectorAll('main > p, main p')].filter(p => p.textContent.length > 120)[2];
  p.scrollIntoView({ block: 'center' });
  const t = document.createTreeWalker(p, NodeFilter.SHOW_TEXT).nextNode(), r = document.createRange();
  r.setStart(t, 0); r.setEnd(t, Math.min(20, t.length)); getSelection().removeAllRanges(); getSelection().addRange(r);
});
await rest(100);
assert.equal(await page.textContent(does('add')), 'Comment ✓');
await page.tap(does('add')); await page.keyboard.type('Clearer words here.'); await rest(1500); await shot('2-comment');
const sheet = await box('.rv-panel'), mark = await box('mark.rv-current >> nth=0');
assert.ok(sheet.y >= 0 && sheet.y + sheet.height < 664, 'the box is in sight');
assert.ok(mark.y >= sheet.y + sheet.height && mark.y < 664, 'the words are in sight under it');
const drag = async (from, dx, dy) => { await page.mouse.move(from.x, from.y); await page.mouse.down(); await page.mouse.move(from.x + dx / 2, from.y + dy / 2); await page.mouse.move(from.x + dx, from.y + dy); await page.mouse.up(); await rest(50); };
await drag({ x: sheet.x + 150, y: sheet.y + 20 }, 0, 200);
assert.ok(Math.abs((await box('.rv-panel')).y - sheet.y - 200) < 4, 'the box moved');
await page.tap('.rv-head [data-do="done"]');
assert.equal(await page.textContent(does('next')), '1');

// the bar, moved and remembered; a drag is not a press
const before = await box('.rv-bar');
await drag({ x: before.x + 20, y: before.y + 20 }, 0, -300);
assert.ok(Math.abs((await box('.rv-bar')).y - before.y + 300) < 4 && await page.isVisible(does('add')), 'the bar moved and is still open');
await page.reload();
assert.ok(Math.abs((await box('.rv-bar')).y - before.y + 300) < 30, 'it is where it was left');
await page.tap(does('mode')); assert.equal(await page.isVisible(does('add')), false); await rest(50);
const small = await box('.rv-bar'); assert.ok(small.width < 60); await shot('3-small');
await page.tap(does('mode'));

// Talk
const link = 'main p a >> nth=0', h2 = 'main h2 >> nth=1';
await page.tap(does('talk')); await rest(100);
await hear('I like the top'); await rest(1500);
await page.evaluate(() => document.querySelectorAll('main h2')[1].scrollIntoView()); await rest(2300);
await hear('I like the top but this title'); await rest(200);
await page.tap(h2, { position: { x: 60, y: 14 } }); await rest(1400);
await hear('I like the top but this title is long'); await shot('4-talking');
await hear('I like the top, but this title is long.', true);
await page.evaluate(() => window.voices.at(-1).onend()); await rest(300);
assert.equal(await page.evaluate(() => window.voices.length), 2, 'it listens again after it stopped');
await page.tap(does('language')); await rest(200);
assert.equal(await page.evaluate(() => window.voices.at(-1).lang), 'it-IT');
await hear('e adesso premo questo'); await page.locator(link).scrollIntoViewIfNeeded(); await page.tap(link); await rest(1500);
await hear('mi piace'); await rest(100); await hear('mi piace molto'); await rest(100);
assert.equal(page.url(), url, 'the link was not followed');
await page.tap(does('talk')); await rest(300); await shot('5-export');
const out = await text(); console.log(out);
assert.match(out, /format: nimib-review\/6/); assert.match(out, /comments: 1\ntalks: 1/);
assert.match(out, /but this title \[tap 1\] is long\./); assert.match(out, /tap 1, at 0:\d\d: the words “.*⟦/);
assert.match(out, /e adesso premo questo[\s\S]*\[tap 2\]/); assert.match(out, /mi piace molto/); assert.match(out, /tap 2.*the link/);
await page.tap('.rv-export [value="history"]'); assert.match(await page.textContent('.rv-n'), /1 comment, 1 talk/); await shot('6-history');
await page.tap('.rv-history [value="close"]');

// refused, and a browser without speech
await page.tap(does('talk')); await rest(60);
await page.evaluate(() => { const v = window.voices.at(-1); v.onerror({ error: 'not-allowed' }); v.onend(); });
assert.match(await page.textContent('.rv-heard'), /refused/); await shot('7-refused');
await page.tap(does('told')); assert.ok(await page.isVisible(does('add')));
const wide = await page.evaluate(() => [...document.querySelectorAll('.rv-bar, .rv-panel')].every(e => e.hidden || e.getBoundingClientRect().right <= innerWidth));
assert.ok(wide); assert.deepEqual(errors, []);
await browser.close(); console.log('all passed');
