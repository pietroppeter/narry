// Opens the playground in Safari on a Mac, runs every program, and prints what the page says of each:
//   sudo safaridriver --enable; node safari.mjs FOLDER_OF_THE_SITE [iphone]     # or the site's address in place of the folder
// With `iphone` it is the Safari of the iPhone simulator that comes with Xcode, which must have started: xcrun simctl bootstatus 'iPhone 16' -b
import http from 'http';
import fs from 'fs';
import path from 'path';
import zlib from 'zlib';
import { spawn } from 'child_process';
const live = /^http/.test(process.argv[2]), site = path.resolve(process.argv[2]);
const kinds = { html: 'text/html', mjs: 'text/javascript', js: 'text/javascript', wasm: 'application/wasm', css: 'text/css', json: 'application/json' };
const server = http.createServer((ask, answer) => {
  let file = path.join(site, decodeURIComponent(ask.url.split(/[?#]/)[0]));
  if (file.endsWith('/')) file += 'index.html';
  if (!file.startsWith(site) || !fs.existsSync(file)) return answer.writeHead(404).end();
  answer.setHeader('content-type', kinds[file.split('.').pop()] || 'application/octet-stream').end(fs.readFileSync(file));
}).listen(8124);
const driver = spawn('safaridriver', ['-p', '4545'], { stdio: 'inherit' });
const wait = ms => new Promise(f => setTimeout(f, ms));
await wait(3000);
const call = async (method, where, body) => {
  const answer = await (await fetch('http://localhost:4545' + where, { method, body: body && JSON.stringify(body) })).json();
  if (answer.value && answer.value.error) throw new Error(answer.value.message);
  return answer.value;
};
const session = await call('POST', '/session', { capabilities: { alwaysMatch: process.argv[3] === 'iphone' ? { browserName: 'safari', platformName: 'iOS', 'safari:useSimulator': true, 'safari:deviceType': 'iPhone', ...(process.env.PHONE ? { 'safari:deviceUDID': process.env.PHONE } : {}) } : { browserName: 'safari' } } });
console.log('Safari', session.capabilities.browserVersion, session.capabilities.platformName, session.capabilities['safari:deviceName'] || '');
const here = '/session/' + session.sessionId;
const page = script => call('POST', here + '/execute/sync', { script, args: [] });
// How many colours a part of the page has, counted on a photograph of it that the browser takes: what a reader sees, not what the page thinks it drew.
const photograph = async element => {
  const name = Object.values(element)[0];
  if (process.argv[3] !== 'iphone') return pixels(Buffer.from(await call('GET', here + '/element/' + name + '/screenshot'), 'base64'));
  // the phone photographs only what is on its screen, so the piece is cut out of that
  const [left, top, right, bottom, across] = await call('POST', here + '/execute/sync', { script: 'arguments[0].scrollIntoView({ block: "start", behavior: "instant" }); const r = arguments[0].getBoundingClientRect(); return [r.left, Math.max(0, r.top), r.right, Math.min(innerHeight, r.bottom), innerWidth]', args: [element] });
  await wait(500);
  const all = pixels(Buffer.from(await call('GET', here + '/screenshot'), 'base64')), scale = all.wide / across, at = x => Math.round(x * scale);
  const rows = all.rows.slice(at(top), at(bottom)).map(r => r.subarray(at(left) * all.each, at(right) * all.each));
  return { rows, each: all.each, wide: at(right) - at(left), high: rows.length };
};
const colours = async element => { const { rows, each } = await photograph(element); return new Set(rows.flatMap(r => Array.from({ length: r.length / each }, (_, i) => r.readUIntBE(i * each, 3)))).size; };
function pixels(png) {
  const wide = png.readUInt32BE(16), high = png.readUInt32BE(20), each = (png[24] / 8) * (png[25] === 6 ? 4 : 3), data = [];
  for (let at = 8; at < png.length; at += 12 + png.readUInt32BE(at)) if (png.toString('latin1', at + 4, at + 8) === 'IDAT') data.push(png.subarray(at + 8, at + 8 + png.readUInt32BE(at)));
  const raw = zlib.inflateSync(Buffer.concat(data)), line = wide * each, rows = [];
  let above = Buffer.alloc(line);
  for (let y = 0; y < high; y++) {
    const filter = raw[y * (line + 1)], row = Buffer.from(raw.subarray(y * (line + 1) + 1, (y + 1) * (line + 1)));
    for (let i = 0; i < line; i++) {
      const a = i < each ? 0 : row[i - each], b = above[i], c = i < each ? 0 : above[i - each], p = a + b - c;
      const nearest = Math.abs(p - a) <= Math.abs(p - b) && Math.abs(p - a) <= Math.abs(p - c) ? a : Math.abs(p - b) <= Math.abs(p - c) ? b : c;
      row[i] += [0, a, b, (a + b) >> 1, nearest][filter];
    }
    rows.push(above = row);
  }
  return { rows, each, wide, high };
}
// The colours lie under a textarea whose letters cannot be seen: how many pixels to the side of them, and below, are they? Both should be 0, or the caret is beside its letter.
async function apart() {
  const box = await page('return document.querySelector(".app-code")'), dark = 150;
  await page('const t = document.querySelector(".app-code textarea"); t.blur(); document.querySelector(".app-under").style.color = "black"');
  const under = await photograph(box);
  await page('const t = document.querySelector(".app-code textarea"); t.style.cssText += ";color:black !important;-webkit-text-fill-color:black !important;background:white !important"');
  const over = await photograph(box);
  await page('document.querySelector(".app-code textarea").style.cssText = ""; document.querySelector(".app-under").style.color = ""');
  const ink = (p, x, y) => y >= 0 && y < p.high && x >= 0 && x < p.wide && p.rows[y][x * p.each] < dark;
  let best = [-1];
  for (let down = -9; down <= 9; down++) for (let side = -15; side <= 15; side++) {
    let same = 0, all = 0;
    for (let y = 20; y < over.high - 20; y += 2) for (let x = 20; x < over.wide - 20; x += 1) if (ink(over, x, y)) { all++; if (ink(under, x + side, y + down)) same++; }
    if (same / all > best[0]) best = [same / all, side, down];
  }
  return `${best[1]} to the side and ${best[2]} below, where ${(100 * best[0]).toFixed(0)}% of the ink is the same, on a picture ${over.wide} wide`;
}
let failed = false;
try {
  await call('POST', here + '/url', { url: (live ? process.argv[2] : 'http://localhost:8124/') + 'playground/' });
  const names = await page('return [...document.querySelectorAll(".app-programs button")].map(b => b.textContent)');
  const text = () => page('return document.querySelector(".app-where").textContent');
  const until = async test => { for (let k = 0; k < 150; k++) { const t = await text(); if (test(t)) return t; await wait(200); } return 'nothing after 30 s: ' + await text(); };
  console.log('the colours are away from the letters by', await apart());
  const begun = Date.now();
  await page('document.querySelector(".app-run").click()');
  const first = await until(t => /Playing|took|pictures|mistake|not start/.test(t));
  console.log('ready after', ((Date.now() - begun) / 1000).toFixed(1), 's |', first);
  for (const name of names) {
    await page(`[...document.querySelectorAll(".app-programs button")].find(b => b.textContent === ${JSON.stringify(name)}).click()`);
    await wait(3000);
    if (/Playing/.test(await text())) await page('document.querySelector(".app-run").click()');
    const drawn = await colours(await page('return document.querySelector(".app-stage")'));
    const said = await text();
    console.log(name, '|', said, '|', drawn, 'colours on the screen');
    if (drawn < 3 || /mistake|not start/.test(said)) failed = true;
  }
  if (!/Playing|pictures/.test(first)) failed = true;
  await page('const e = document.querySelector(".app-code textarea"); e.value = "while True: pass"; document.querySelector(".app-run").click()');
  await wait(1500);
  await page('document.querySelector(".app-run").click()');
  const ended = await until(t => /middle/.test(t));
  console.log('a program that never ends |', ended);
  if (!/middle/.test(ended)) failed = true;
} finally {
  await call('DELETE', here);
  driver.kill();
  server.close();
}
process.exit(failed ? 1 : 0);
