// Opens the playground in Safari on a Mac, runs every program, and prints what the page says of each:
//   sudo safaridriver --enable; node safari.mjs FOLDER_OF_THE_SITE
// Safari on a Mac has the engine of every browser on an iPhone, so this is as near to a phone as a machine without one gets.
import http from 'http';
import fs from 'fs';
import path from 'path';
import zlib from 'zlib';
import { spawn } from 'child_process';
const site = path.resolve(process.argv[2]);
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
const session = await call('POST', '/session', { capabilities: { alwaysMatch: { browserName: 'safari' } } });
console.log('Safari', session.capabilities.browserVersion);
const here = '/session/' + session.sessionId;
const page = script => call('POST', here + '/execute/sync', { script, args: [] });
// How many colours a part of the page has, counted on a photograph of it that the browser takes: what a reader sees, not what the page thinks it drew.
const colours = async element => {
  const png = Buffer.from(await call('GET', here + '/element/' + Object.values(element)[0] + '/screenshot'), 'base64');
  return distinct(png);
};
function distinct(png) {
  const wide = png.readUInt32BE(16), high = png.readUInt32BE(20), each = (png[24] / 8) * (png[25] === 6 ? 4 : 3), data = [];
  for (let at = 8; at < png.length; at += 12 + png.readUInt32BE(at)) if (png.toString('latin1', at + 4, at + 8) === 'IDAT') data.push(png.subarray(at + 8, at + 8 + png.readUInt32BE(at)));
  const raw = zlib.inflateSync(Buffer.concat(data)), line = wide * each, seen = new Set();
  let above = Buffer.alloc(line);
  for (let y = 0; y < high; y++) {
    const filter = raw[y * (line + 1)], row = Buffer.from(raw.subarray(y * (line + 1) + 1, (y + 1) * (line + 1)));
    for (let i = 0; i < line; i++) {
      const a = i < each ? 0 : row[i - each], b = above[i], c = i < each ? 0 : above[i - each], p = a + b - c;
      const nearest = Math.abs(p - a) <= Math.abs(p - b) && Math.abs(p - a) <= Math.abs(p - c) ? a : Math.abs(p - b) <= Math.abs(p - c) ? b : c;
      row[i] += [0, a, b, (a + b) >> 1, nearest][filter];
    }
    for (let i = 0; i < line; i += each) seen.add(row.toString('hex', i, i + each));
    above = row;
  }
  return seen.size;
}
let failed = false;
try {
  await call('POST', here + '/url', { url: 'http://localhost:8124/playground/' });
  const names = await page('return [...document.querySelectorAll(".app-programs button")].map(b => b.textContent)');
  const text = () => page('return document.querySelector(".app-where").textContent');
  const until = async test => { for (let k = 0; k < 150; k++) { const t = await text(); if (test(t)) return t; await wait(200); } return 'nothing after 30 s: ' + await text(); };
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
  await page('const e = document.querySelector(".app-program"); e.value = "while True: pass"; document.querySelector(".app-run").click()');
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
