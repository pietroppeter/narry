// Takes the two pictures of the post: the page of pan-pan that a press on Send opens, with a small review in it, and the comment of an open issue
// on a page of narry. GitHub's answer for the second is given here. Run it from the repository, after the pages are built.
//   node docs/devlog/data/sending_a_review_from_the_page/pages.mjs
import { createRequire } from 'node:module';
import path from 'node:path';
import { execFileSync } from 'node:child_process';
const { chromium, devices } = createRequire(import.meta.url)('playwright');
const here = import.meta.dirname, docs = path.join(here, '..', '..', '..'), browser = await chromium.launch();
const open = async () => (await browser.newContext({ ...devices['iPhone 13'], deviceScaleFactor: 2 })).newPage();
const review = 'format: bubble-star/1\nsource: "docs/reviewing.nim"';

const send = await open(), text = '# Review of “How to review a page · narry”\n\n```yaml\n' + review + '\n```\n\n## 1. In “The window and the bar”\n\n> the bar stays at the bottom\n\nCan I move it?\n';
const html = execFileSync('curl', ['-s', 'https://panpan.pietroppeter.xyz/send/narry/'], { encoding: 'utf8' });   // the page as the server gives it
await send.route('https://panpan.pietroppeter.xyz/**', r => r.request().url().includes('/api/me') ? r.fulfill({ json: {} }) : r.fulfill({ contentType: 'text/html', body: html }));
await send.goto('https://panpan.pietroppeter.xyz/send/narry/#title=' + encodeURIComponent('Review of “How to review a page”') + '&review=' + encodeURIComponent(text));
await send.waitForTimeout(500); await send.screenshot({ path: path.join(here, "send.png") });   // the two pictures are then saved as WebP

const page = await open();
await page.addInitScript(() => localStorage.setItem('bubble-star-explained', '1'));
await page.route('https://api.github.com/**', r => r.fulfill({ headers: { 'access-control-allow-origin': '*' }, json: [{ number: 1, author_association: 'OWNER', user: { login: 'a-reader' }, labels: [], comments: 1,
  body: '```yaml\n' + review + '\n```\n\n## 1. In “The window and the bar” (#x)\n\n> the bar stays at the bottom\n\nAround it: “…Press Got it, and ⟦the bar stays at the bottom⟧ of the screen…”\n\nCan I move it?\n' }] }));
await page.goto('file://' + path.join(docs, 'review-a-page', 'index.html')); await page.tap('.masthead [data-bubble-star]');
await page.tap('.bs-bar [data-do="theirs"]'); await page.waitForTimeout(900); await page.screenshot({ path: path.join(here, 'open_comment.png') });
await browser.close();
