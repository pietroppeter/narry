// Checks that Bubble Star works on the built pages of the site, in Chromium at a phone's size: it opens and closes from the header, looks as
// the icons beside it, takes a comment, exports it with the section's number, and brings along a comment written before it had a repository.
// The pages load the script from Bubble Star's own site, so this checks the one that is online, and needs the network.
// Every button of it is tested in its own repository. In JavaScript, because it works a browser through Playwright.
//   node tools/bubble.mjs [FOLDER FOR PICTURES]
import { createRequire } from 'node:module';
import path from 'node:path';
import assert from 'node:assert';
const { chromium, devices } = createRequire(import.meta.url)('playwright');
const docs = path.join(import.meta.dirname, '..', 'docs'), shots = process.argv[2];
const pages = [['index.html', 'docs/index.nim'], ['review-a-page/index.html', 'docs/reviewing.nim'], ['look/index.html', 'docs/look.nim'],
               ['devlog/talk-about-a-page/index.html', 'docs/devlog/talk_about_a_page.nim'], ['api/index.html', 'docs/api.nim']];
const browser = await chromium.launch();
// the pages are checked side by side and would share the computer's clipboard: each gets one of its own
const ownClipboard = () => Object.defineProperty(navigator, 'clipboard', { value: { writeText: async text => { window.copied = text; } } });

async function check([file, source], colorScheme) {
  const context = await browser.newContext({ ...devices['iPhone 13'], colorScheme });
  const page = await context.newPage(), errors = [], where = file + ', ' + colorScheme;
  page.on('pageerror', e => errors.push(e.message));
  const button = '.masthead [data-bubble-star]', does = what => `.bs-bar [data-do="${what}"]`;
  const colors = () => page.evaluate(() => {
    const style = (s, name) => getComputedStyle(document.querySelector('.masthead ' + s))[name];
    const probe = document.body.appendChild(document.createElement('i')); probe.style.color = 'var(--primary)';
    const purple = getComputedStyle(probe).color; probe.remove();
    return { line: style('.bs-icon > *', 'stroke'), inside: style('.bs-icon > *', 'fill'), beside: style('.repo', 'color'), behind: style('.review', 'backgroundColor'), purple };
  });
  await page.addInitScript(ownClipboard);
  await page.goto('file://' + path.join(docs, file));
  assert.match(await page.textContent('[data-bubble-star-revision], .bs-line'), /^Page revision \d+/, where);
  assert.equal(await page.isVisible('.bs-bar'), false, where + ': closed, nothing floats');
  let c = await colors(); assert.equal(c.line, c.beside, where + ': as gray as the icon beside it'); assert.equal(c.inside, 'none');
  await page.tap(button);
  assert.ok((await page.getAttribute('.bs-help .bs-actions a', 'href')).endsWith('index.html'), where + ': the window leads to the page that explains it');
  if (file.startsWith('review')) {   // the page quotes the window word for word
    const words = el => el.textContent.replace(/\s+/g, ' ').trim();
    const said = await page.$$eval('.bs-help form > p:not(.bs-name):not(.bs-build), .bs-help li', (all, w) => all.map(eval(w)), words.toString());
    const quoted = await page.evaluate(() => document.querySelector('main, body').textContent.replace(/\s+/g, ' '));
    for (const line of said) assert.ok(quoted.split(line).length > 2, where + ': the page does not quote the window: ' + line);
  }
  await page.tap('.bs-help .bs-save');
  c = await colors(); assert.equal(c.inside, c.purple, where + ': purple while a review is open'); assert.equal(c.behind, 'rgba(0, 0, 0, 0)', 'and no square behind it');
  if (shots) await page.screenshot({ path: path.join(shots, file.replaceAll('/', '-') + '-' + colorScheme + '.png') });
  await page.evaluate(() => {
    const p = [...document.querySelectorAll('main p, body p')].filter(p => p.textContent.length > 120 && p.offsetParent && p.previousElementSibling?.matches('h2'))[0];
    if (!p) return;
    p.scrollIntoView({ block: 'center' });
    const t = document.createTreeWalker(p, NodeFilter.SHOW_TEXT).nextNode(), r = document.createRange();
    r.setStart(t, 0); r.setEnd(t, Math.min(12, t.length)); getSelection().removeAllRanges(); getSelection().addRange(r);
  });
  await page.waitForTimeout(150);
  await page.tap(does('add')); await page.keyboard.type('Clearer words here.'); await page.tap('.bs-head [data-do="done"]');
  await page.tap(does('export')); await page.waitForTimeout(150);
  const out = await page.evaluate(() => window.copied);
  assert.match(out, /format: bubble-star\/1/, where); assert.ok(out.includes(`source: "${source}"`), out); assert.match(out, /Clearer words here\./);
  if (file.startsWith('devlog') || file.startsWith('review')) assert.match(out, /, section \d/, where + ': the number of the section');
  const send = await page.getAttribute('script[data-send]', 'data-send');   // where Send leads; pressing it is tested in Bubble Star's repository
  assert.equal(send, 'https://panpan.pietroppeter.xyz/send/narry/', where); assert.ok(await page.isVisible(does('send')), where);
  if (shots) await page.screenshot({ path: path.join(shots, 'send-' + file.replaceAll('/', '-') + '-' + colorScheme + '.png') });
  await page.tap(button); assert.equal(await page.isVisible('.bs-bar'), false, where);
  assert.deepEqual(errors, [], where);
  await context.close();
}

/** The comments in open issues, with GitHub's answer given here: a review of this page is counted in the bar, and a tap shows it. */
async function openIssues() {
  const context = await browser.newContext({ ...devices['iPhone 13'] }), page = await context.newPage();
  await page.addInitScript(() => localStorage.setItem('bubble-star-explained', '1'));
  const body = '```yaml\nformat: bubble-star/1\nsource: "docs/reviewing.nim"\n```\n\n## 1. On the whole page\n\nWhat does the bar do?\n';
  await page.route('https://api.github.com/repos/pietroppeter/narry/issues?*', route => route.fulfill({ headers: { 'access-control-allow-origin': '*' },
    json: [{ number: 1, body, author_association: 'OWNER', user: { login: 'author' }, labels: [], comments: 0 }] }));
  await page.goto('file://' + path.join(docs, 'review-a-page/index.html')); await page.tap('.masthead [data-bubble-star]');
  await page.tap('.bs-bar [data-do="theirs"]');
  assert.match(await page.textContent('.bs-note'), /What does the bar do\?/); assert.equal(await page.getAttribute('.bs-issue', 'href'), 'https://github.com/pietroppeter/narry/issues/1');
  await context.close();
}

/** A comment kept by the review mode the pages had until 31 December 2026, and never copied: it is in the export. */
async function oldComment() {
  const context = await browser.newContext({ ...devices['iPhone 13'] }), page = await context.newPage();
  await page.addInitScript(ownClipboard);
  await page.addInitScript(() => {
    localStorage.setItem('bubble-star-explained', '1');
    localStorage.setItem('nimib-review:docs/reviewing.nim@v3', JSON.stringify([{ id: '1', quote: '', prefix: '', suffix: '', section: null, text: 'From before.', at: '2026-12-30T10:00:00Z' }]));
  });
  await page.goto('file://' + path.join(docs, 'review-a-page/index.html')); await page.tap('.masthead [data-bubble-star]');
  await page.tap('.bs-bar [data-do="export"]'); await page.waitForTimeout(150);
  assert.match(await page.evaluate(() => window.copied), /From before\./, 'a comment written before comes along');
  await context.close();
}

await Promise.all([oldComment(), openIssues(), ...pages.map((p, i) => check(p, i % 2 ? 'dark' : 'light')), check(pages[0], 'dark')]);
await browser.close();
console.log(`Bubble Star works on ${pages.length} pages of the site`);
