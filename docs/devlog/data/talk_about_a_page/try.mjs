// Tries the review mode on a built page, in Chromium at a phone's size: the small bar, the comment's box, both
// moved, and Talk with a stand-in for the voice that stops by itself and starts a phrase over, as Safari may.
//   node docs/devlog/data/talk_about_a_page/try.mjs PAGE.html [FOLDER FOR PICTURES]
import { createRequire } from 'node:module';
import path from 'node:path';
import assert from 'node:assert';
const { chromium, devices } = createRequire(import.meta.url)('playwright');
const [file, shots] = process.argv.slice(2), url = 'file://' + path.resolve(file);
const browser = await chromium.launch();
const context = await browser.newContext({ ...devices['iPhone 13'], permissions: ['clipboard-read', 'clipboard-write'] });
const page = await context.newPage(), errors = [];
page.on('pageerror', e => errors.push(e.message));
await context.addInitScript(() => {
  window.voices = [];
  window.SpeechRecognition = window.webkitSpeechRecognition = class extends EventTarget {
    // window.mute: what an iPhone may do from the second start on, no start, no words, no error and no end
    start() { window.voices.push(this); this.res = []; this.mute = window.mute; if (!this.mute) setTimeout(() => { this.dispatchEvent(new Event('start')); this.onstart?.(); }, 20); }
    stop() { if (!this.mute && !window.endless) setTimeout(() => this.onend?.(), 50); }
    abort() { this.gone = true; if (!this.mute) setTimeout(() => this.onend?.(), 20); }
    hear(i, transcript, isFinal) { this.res[i] = Object.assign([{ transcript }], { isFinal }); this.onresult({ resultIndex: i, results: this.res }); }
  };
});
const rest = ms => page.waitForTimeout(ms);
const shot = async n => { if (shots) await page.screenshot({ path: path.join(shots, n + '.png') }); };
const hear = (t, f = false) => page.evaluate(([t, f]) => window.voices.at(-1).hear(0, t, f), [t, f]);
const does = what => `.rv-bar [data-do="${what}"]`;
const box = s => page.locator(s).boundingBox();
const text = () => page.evaluate(() => navigator.clipboard.readText());

// nothing floats over a page that is not being reviewed
await page.goto(url);
assert.equal(await page.isVisible('.rv-bar'), false, 'nothing floats');
const bubble = '[data-review-button]';   // in the header, which is always in sight
await page.tap(bubble);
assert.ok(await page.isVisible('.rv-help'), 'the first time, a window says what this is'); await rest(200); await shot('0-help');
await page.tap('.rv-help .rv-save'); assert.equal(await page.isVisible('.rv-help'), false);
assert.ok(await page.isVisible(does('add'))); await shot('1-open');
await page.tap(does('help')); assert.ok(await page.isVisible('.rv-help')); assert.match(await page.textContent('.rv-help h2'), /Bubble Star/); assert.match(await page.getAttribute('.rv-help a', 'href'), /review-a-page|index.html/); await page.tap('.rv-help .rv-save');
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
await rest(500); await page.reload();
assert.ok(Math.abs((await box('.rv-bar')).y - before.y + 300) < 30, 'it is where it was left');
assert.equal(await page.locator(does('mode')).count(), 0, 'one button is enough'); await page.tap(bubble); assert.equal(await page.isVisible('.rv-bar'), false, 'closed, nothing is left'); await shot('3-closed');
await rest(500); await page.reload(); assert.equal(await page.isVisible('.rv-bar'), false, 'nor on the next visit');
await page.evaluate(() => scrollTo(0, 2000)); await page.tap(bubble); assert.ok(await page.isVisible(does('add')), 'the pencil is in sight far down the page');

// a comment that an older revision left behind, never copied
await page.evaluate(() => {
  const key = Object.keys(localStorage).find(k => k.startsWith('nimib-review:'));
  localStorage.setItem(key.replace(/@v.*/, '@v0'), JSON.stringify([{ id: 'old', at: '2026-01-01T00:00:00Z', quote: '', prefix: '', suffix: '', section: { title: '', id: '' }, text: 'Left behind.' }]));
});

// Talk
const link = 'main p a >> nth=0', h2 = 'main h2 >> nth=1';
await page.tap(does('talk')); await rest(100);
await hear('I like the top'); await rest(1500);
await page.evaluate(() => document.querySelectorAll('main h2')[1].scrollIntoView()); await rest(2300);
await hear('I like the top but this title'); await rest(200);
await page.tap(h2, { position: { x: 60, y: 14 } }); await rest(1400);
await hear('I like the top but this title is long'); await shot('4-talking');
await page.tap(h2, { position: { x: 200, y: 14 } }); assert.equal(await page.locator('.rv-dot').count(), 2);
const second = await box('.rv-dot >> nth=1'); await page.touchscreen.tap(second.x + 22, second.y + 22);
assert.equal(await page.locator('.rv-dot').count(), 1, 'a tap on its square takes a tap back');
const p2 = await box('main h2 >> nth=1 >> xpath=following::p[1]'); await page.touchscreen.tap(p2.x + 60, p2.y + 12);   // the next is 2 again
assert.equal(await page.textContent('.rv-dot >> nth=1'), '2');
const told = () => page.evaluate(() => JSON.parse(localStorage.getItem(Object.keys(localStorage).find(k => k.startsWith('nimib-talks:')))).at(-1).text);
const was = await told(); await drag({ x: p2.x + 60, y: p2.y + 12 }, 90, 27); await shot('4-dragged');
assert.equal(await page.locator('.rv-dot').count(), 2); assert.notEqual(await told(), was, 'a dragged square is about other words');
const moved = await box('.rv-dot >> nth=1'); await page.touchscreen.tap(moved.x + 22, moved.y + 22);
assert.equal(await page.locator('.rv-dot').count(), 1);
await page.tap('.tool.look'); await page.tap('.tool.look');
assert.equal(await page.locator('.rv-dot').count(), 1, 'the buttons of the header are not noted');
await hear('I like the top, but this title is long.', true);
await page.evaluate(() => window.voices.at(-1).onend()); await rest(300);
assert.equal(await page.evaluate(() => window.voices.length), 2, 'it listens again after it stopped');
await page.tap(does('language')); await rest(200);
assert.equal(await page.evaluate(() => window.voices.at(-1).lang), 'it-IT');
await hear('e adesso premo questo'); await page.locator(link).scrollIntoViewIfNeeded(); await page.tap(link); await rest(1500);
await hear('mi piace'); await rest(100); await hear('mi piace molto'); await rest(100);
assert.equal(page.url(), url, 'the link was not followed');
await page.tap(does('talk')); await rest(300);
assert.equal(await page.isVisible('dialog'), false, 'nothing opens');
assert.equal(await page.isVisible(does('clear')), false, 'nothing to clear before it is copied');
await page.tap(does('export')); await rest(100); await shot('5-copied');
assert.equal(await page.textContent(does('export')), 'Copied ✓'); assert.equal(await page.isVisible('dialog'), false);
const out = await text(); console.log(out);
assert.match(out, /format: nimib-review\/6/); assert.match(out, /comments: 2\ntalks: 1/);
assert.match(out, /but this title \[tap 1\] is long\./); assert.match(out, /tap 1, at 0:\d\d: the words “.*⟦/);
assert.match(out, /e adesso premo questo[\s\S]*\[tap 2\]/); assert.match(out, /mi piace molto/); assert.match(out, /tap 2.*the link/);
assert.match(out, /From page revision 0\.\n\nLeft behind\./);
await page.tap(does('export')); await rest(100);
assert.match(await text(), /comments: 1\ntalks: 1/, 'what an older revision left is copied once');
await page.tap(does('clear')); assert.equal(await page.textContent(does('clear')), 'Clear all?'); await shot('6-clear');
await page.tap(does('clear')); assert.equal(await page.isVisible(does('export')), false); assert.equal(await page.isVisible('mark.rv-mark'), false);
assert.equal(await page.evaluate(() => Object.keys(localStorage).filter(k => /@v/.test(k)).length), 0, 'the page is empty');

// a browser that lets the page copy nothing
await page.tap(does('add')); await page.keyboard.type('One more.'); await page.tap('.rv-head [data-do="done"]');
await page.evaluate(() => { navigator.clipboard.writeText = () => Promise.reject(); document.execCommand = () => false; });
await page.tap(does('export')); await rest(100);
assert.match(await page.inputValue('.rv-export textarea'), /One more\./, 'the text opens instead'); await page.tap('.rv-export .rv-save');

// refused, and a browser without speech
await page.tap(does('talk')); await rest(60);
await page.evaluate(() => { const v = window.voices.at(-1); v.onerror({ error: 'not-allowed' }); v.onend(); });
assert.match(await page.textContent('.rv-heard'), /refused/); await shot('7-refused');
await page.tap(does('told')); assert.ok(await page.isVisible(does('add')));
// a link that opens the review at a heading: words that come at once belong to that section
const heading = await page.evaluate(() => [...document.querySelectorAll('main h2[id], h2[id]')].at(1).id);
await page.goto(url + '?review#' + heading); await rest(300);
assert.equal(await page.isVisible('.rv-help'), false, 'it opens by itself only once');
assert.ok(await page.isVisible(does('talk')), 'the review is open'); await page.tap(does('talk')); await rest(40);
await hear('at once'); await hear('at once I speak', true); await page.tap(does('talk')); await rest(300);
await page.tap(does('export')); await rest(100);
const placed = (await text()).split('### 1. ')[1]; assert.ok(placed && !placed.startsWith('At the top'), placed);
// talk, stop, and talk again, as often as one likes: one talk, one count, and the squares stay
await page.tap(does('clear')); await page.tap(does('clear'));
const said = () => page.textContent('.rv-heard'), dots = () => page.locator('.rv-dot b').allTextContents();
const spot = async i => { const b = await page.locator('main p').nth(i).boundingBox(); await page.touchscreen.tap(b.x + 40, b.y + 8); await rest(60); };
await page.evaluate(() => scrollTo(0, 0)); await rest(300);
for (let i = 0; i < 4; i++) {
  await page.tap(does('talk')); await rest(60); assert.match(await said(), /Listening/, 'talk ' + (i + 1) + ' listens');
  await hear('this is time ' + (i + 1), true); await rest(1300); await spot(0);
  if (i === 3) { await page.touchscreen.tap(...await page.locator('.rv-dot').last().boundingBox().then(b => [b.x + 22, b.y + 22])); assert.equal((await dots()).length, 3, 'a square of now can be taken back'); }
  else { const b = await page.locator('.rv-dot').last().boundingBox(); await drag({ x: b.x + 22, y: b.y + 22 }, 60 * (i + 1) + 10, 0); }   // out of the way of the next
  await page.tap(does('talk')); await rest(150); assert.equal(await page.textContent(does('talk')), 'Talk');
}
assert.deepEqual(await dots(), ['1', '2', '3']); await shot('8-again');
// no end after Stop: Talk pressed again at once goes on
await page.evaluate(() => { window.endless = true; }); await page.tap(does('talk')); await rest(60); await page.tap(does('talk'));
assert.equal(await page.textContent(does('talk')), 'Talk'); await page.tap(does('talk')); await rest(60);
assert.match(await said(), /Listening/); assert.equal(await page.textContent(does('talk')), 'Stop'); await page.evaluate(() => { window.endless = false; });
await page.tap(does('talk')); await rest(150);
// a recogniser that stays silent is replaced once
const count0 = await page.evaluate(() => { window.mute = true; return window.voices.length; }); await page.tap(does('talk')); await rest(200);
await page.evaluate(() => { window.mute = false; }); await rest(4300);
assert.equal(await page.evaluate(() => window.voices.length), count0 + 2); assert.match(await said(), /Listening/);
assert.ok(await page.evaluate(() => window.voices.at(-2).gone), 'the silent one was let go');
await hear('back again', true); await page.tap(does('talk')); await rest(150);
// and when the new one is silent too, the page says so and Talk can be pressed again
await page.evaluate(() => { window.mute = true; }); await page.tap(does('talk')); await rest(8800);
assert.match(await said(), /did not start.*Press Talk/); assert.equal(await page.textContent(does('talk')), 'Talk'); await shot('9-silent');
await page.evaluate(() => { window.mute = false; }); await page.tap(does('talk')); await rest(60); assert.match(await said(), /Listening/);
await page.tap(does('talk')); await rest(150); await page.tap(does('export')); await rest(100);
const again = await text(); assert.match(again, /talks: 1/); assert.match(again, /time 1[\s\S]*\[tap 1\][\s\S]*time 2[\s\S]*\[tap 2\][\s\S]*time 3[\s\S]*\[tap 3\][\s\S]*time 4[\s\S]*back again/, again);
// it starts and hears nothing: a new recogniser is tried, the bar warns, Stop says so, and the next Talk opens the microphone again
await page.tap(does('clear')); await page.tap(does('clear'));
await page.evaluate(() => { window.opened = 0; navigator.mediaDevices.getUserMedia = async () => { window.opened++; return { getTracks: () => [{ stop() {} }] }; }; });
const quiet = await page.evaluate(() => window.voices.length), warns = () => page.locator('.rv-bar.rv-deaf').count();
await page.tap(does('talk')); await rest(4000); assert.equal(await warns(), 0); await spot(0); await rest(1800);
assert.equal(await page.evaluate(() => window.voices.length), quiet + 2, 'a new one'); assert.equal(await warns(), 1); assert.match(await said(), /Trying the microphone again/);
await rest(5000); assert.match(await said(), /No words are coming/); await shot('10-deaf');
await page.tap(does('talk')); await rest(150); assert.match(await said(), /No words were heard/); assert.equal(await warns(), 1);
await page.tap(does('talk')); assert.equal(await warns(), 0); await rest(900); assert.equal(await page.evaluate(() => window.opened), 1);
assert.match(await said(), /Listening/); await hear('now it hears me', true); assert.match(await said(), /now it hears me/);
await page.tap(does('talk')); await rest(150); await page.tap(does('export')); await rest(100);
const deaf = await text(); assert.match(deaf, /\[tap 1\][\s\S]*now it hears me/); assert.match(deaf, /no words had come for 1\d seconds \([^)]*try 1: start, try 2: start\)/, deaf);
// a phrase that starts over after a pause, and a last word of the browser that is only about the first one: nothing is lost
await page.tap(does('clear')); await page.tap(does('clear')); await page.tap(does('talk')); await rest(60);
await hear('please remove this'); await hear('please remove this sentence from the page'); await rest(300);
await hear('no the review'); await hear('no the review mode was made elsewhere'); await hear('please remove this sentence from the page', true);
await page.tap(does('talk')); await rest(150); await page.tap(does('talk')); await rest(60);
await hear('first a short one', true); await hear('then something else entirely', true); await page.tap(does('talk')); await rest(150);
await page.tap(does('export')); await rest(100); const whole = await text();
for (const part of ['please remove this sentence from the page', 'no the review mode was made elsewhere', 'first a short one', 'then something else entirely'])
  assert.equal(whole.split(part).length, 2, part + ' is there once: ' + whole);
await page.tap(does('clear')); await page.tap(does('clear'));
await page.tap(does('talk')); await rest(60); await hear('one two three', true); await rest(1300);
for (let i = 0; i < 3; i++) { await page.evaluate(i => scrollTo(0, 100 * i), i); await rest(300); await page.locator('main p').nth(0).evaluate(p => p.scrollIntoView({ block: 'center' })); await rest(300); await spot(0); const b = await page.locator('.rv-dot').last().boundingBox(); await drag({ x: b.x + 22, y: b.y + 22 }, 60 * (i + 1) + 10, 0); }
await page.tap(does('talk')); await rest(150);
// after a reload the count goes on
await rest(500); await page.reload(); await rest(300); await page.tap(does('talk')); await rest(60); await hear('later', true); await page.evaluate(() => scrollTo(0, 0)); await rest(300); await spot(0);
assert.deepEqual(await dots(), ['4']); await page.tap(does('talk')); await rest(150);
const wide = await page.evaluate(() => [...document.querySelectorAll('.rv-bar, .rv-panel')].every(e => e.hidden || e.getBoundingClientRect().right <= innerWidth));
assert.ok(wide); assert.deepEqual(errors, []);
await browser.close(); console.log('all passed');
