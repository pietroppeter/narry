// Tries the page in Chromium at a phone's size, with a stand-in for the voice that behaves as
// Safari is reported to: it stops after a silence, and may start a phrase over. node trials/talk/try.js
const { chromium, devices } = require('playwright'), path = require('path');
const assert = require('assert');
(async () => {
  const browser = await chromium.launch();
  const context = await browser.newContext({ ...devices['iPhone 13'], permissions: [] });
  const page = await context.newPage();
  page.on('pageerror', e => { throw e; });
  await page.addInitScript(() => {
    window.voices = [];
    window.SpeechRecognition = window.webkitSpeechRecognition = class {
      start() { window.voices.push(this); this.res = []; setTimeout(() => { this.onstart(); this.onaudiostart(); }, 20); }
      stop() { setTimeout(() => this.onend(), 50); }
      abort() { this.onend(); }
      hear(i, transcript, isFinal) { this.res[i] = Object.assign([{ transcript }], { isFinal }); this.onresult({ resultIndex: i, results: this.res }); }
    };
  });
  const url = 'file://' + path.join(__dirname, 'index.html');
  await page.goto(url);
  const hear = (i, t, f = false) => page.evaluate(([i, t, f]) => window.voices.at(-1).hear(i, t, f), [i, t, f]);
  const rest = ms => page.waitForTimeout(ms);
  const shot = n => process.argv[2] && page.screenshot({ path: path.join(process.argv[2], n + '.png') });
  await shot('1-start');
  await page.tap('.talk-go'); await rest(100);
  await hear(0, 'I like the top'); await rest(700);
  await page.evaluate(() => document.querySelector('#twelve-numbers').scrollIntoView()); await rest(900);
  await hear(0, 'I like the top but this tile'); await rest(100);
  await page.tap('figure svg g:nth-of-type(6)'); await rest(700);
  await hear(0, 'I like the top but this tile is hard to read'); await rest(700);
  await shot('2-talking');
  await hear(0, 'I like the top, but this tile is hard to read.', true);
  await page.evaluate(() => window.voices.at(-1).onend()); await rest(400);   // it stops by itself
  assert.equal(await page.evaluate(() => window.voices.length), 2, 'it listens again');
  await page.evaluate(() => document.querySelector('#adding-an-axis-away').scrollIntoView()); await rest(1000);
  await hear(0, 'now I press this'); await page.tap('#turn'); await rest(700);
  await hear(0, 'and the'); await rest(600);   // it starts the phrase over
  await hear(0, 'and the tiles turn'); await rest(700);
  await page.tap('#somewhere-else + p a'); await rest(300);
  await page.touchscreen.tap(120, 200); await rest(300);
  assert.equal(page.url(), url, 'the link was not followed');
  await page.tap('.talk-go'); await rest(300);
  await shot('3-text');
  const text = await page.inputValue('.talk-sheet textarea');
  console.log(text);
  assert.match(text, /this tile \[tap 1\] is hard to read/);
  assert.match(text, /tap 1.*the tile 5 in “Twelve numbers”, row 1, column 1/);
  assert.match(text, /now I press this \[tap 2\] and the tiles turn \[tap 3\]/);
  assert.match(text, /the button “Show the sum of each row”/);
  assert.match(text, /the link “user guide”/);
  assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth), 'fits the width');
  // refused, and absent
  await page.reload(); await page.tap('.talk-go'); await rest(80);
  await page.evaluate(() => { const v = window.voices.at(-1); v.onerror({ error: 'not-allowed' }); v.onend(); });
  assert.match(await page.textContent('.talk-says'), /refused/); await shot('4-refused');
  await page.tap('.talk-read'); assert.match(await page.inputValue('.talk-sheet textarea'), /error: not-allowed/);
  const bare = await context.newPage();
  await bare.addInitScript(() => { delete window.webkitSpeechRecognition; delete window.SpeechRecognition; window.SpeechRecognition = window.webkitSpeechRecognition = undefined; });
  await bare.goto(url); await bare.tap('.talk-go');
  assert.match(await bare.textContent('.talk-says'), /no speech recognition/);
  await browser.close(); console.log('all passed');
})().catch(e => { console.error(e); process.exit(1); });
