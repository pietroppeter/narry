// Opens a page in a browser of this machine, as a reader would, and prints what it says:
//   node visit.mjs safari|chrome|firefox FILE.js [what globalThis.narryHow is] [seconds to wait]
// The page is served at localhost, because a browser gives the GPU only to a page it trusts. Safari is opened by Apple's safaridriver
// (`sudo safaridriver --enable`), the others by their own programs ($CHROME, $FIREFOX).
import http from 'http';
import fs from 'fs';
import os from 'os';
import { spawn } from 'child_process';
const [who, file, how = '', seconds = '200'] = process.argv.slice(2);
let over, opened = false;
const done = new Promise(f => over = f);
const page = `<!doctype html><meta charset="utf-8"><div class="app" data-app="stones"></div><div class="app" data-app="ways"></div><script>
globalThis.narryHow = ${JSON.stringify(how)}; globalThis.narryMade = 0;
let said = Promise.resolve();
const say = t => { said = said.then(() => fetch('/say', { method: 'POST', body: t })); };
console.log = (...x) => say(x.join(' '));
addEventListener('error', e => { say('ERROR ' + e.message); say('over'); });
addEventListener('unhandledrejection', e => { say('ERROR ' + ((e.reason && (e.reason.message || e.reason)) || e)); say('over'); });
if (globalThis.GPUDevice) { const make = GPUDevice.prototype.createBuffer; GPUDevice.prototype.createBuffer = function (w) { if (w.usage & 0x80 && w.size !== 131072) narryMade += w.size; return make.call(this, w); }; }
</script><script src="/program.js"></script><script>
if (narryHow === 'press') setTimeout(async () => {                       // the figures of the post: read what they say
  const text = s => (document.querySelector(s) || {}).innerText || '';
  say('stones | ' + text('[data-app="stones"] [data-note]'));
  document.querySelector('[data-app="ways"] button').click();
  await new Promise(f => setTimeout(f, 1000));
  for (let k = 0; k < 300 && !document.querySelector('[data-copy]') && !text('[data-app="ways"]').startsWith('It stopped'); k++) await new Promise(f => setTimeout(f, 200));
  say(text('[data-app="ways"]').trim());
  say('over');
}, 6000);
</script>`;
const server = http.createServer((ask, answer) => {
  if (ask.url === '/say') {
    let t = '';
    ask.on('data', d => t += d);
    ask.on('end', () => { answer.end(); if (t === 'over') over(); else console.log(t); });
  } else if (ask.url === '/program.js') answer.setHeader('content-type', 'text/javascript').end(fs.readFileSync(file));
  else if (ask.url !== '/') answer.writeHead(404).end();
  else { if (!opened) console.log('browser | ' + ask.headers['user-agent']); opened = true; answer.setHeader('content-type', 'text/html').end(page); }
}).listen(0, async () => {
  const url = `http://localhost:${server.address().port}/`;
  let close;
  if (who === 'safari') {
    const call = async (method, path, body) => (await (await fetch('http://localhost:4545' + path, { method, body: body && JSON.stringify(body), headers: { 'content-type': 'application/json' } })).json()).value;
    let driver, s;
    for (let go = 1; go <= 3; go++) {                                     // seen on a fresh machine: Safari's first start took longer than safaridriver waits
      driver = spawn('safaridriver', ['-p', '4545'], { stdio: 'inherit' });
      await new Promise(f => setTimeout(f, 3000));
      s = await call('POST', '/session', { capabilities: { alwaysMatch: { browserName: 'safari' } } });
      if (s.capabilities) break;
      console.log(`safari did not start (${go} of 3) |`, JSON.stringify(s));
      const gone = new Promise(f => driver.on('exit', f));
      driver.kill();
      await gone;
    }
    if (!s.capabilities) process.exit(1);
    console.log('browser |', s.capabilities.browserName + ' ' + s.capabilities.browserVersion);
    await call('POST', `/session/${s.sessionId}/url`, { url });
    close = async () => { await call('DELETE', `/session/${s.sessionId}`); driver.kill(); };
  } else {
    const start = who === 'firefox'
      ? () => spawn(process.env.FIREFOX || 'firefox', ['--headless', '--no-remote', '--profile', fs.mkdtempSync(os.tmpdir() + '/firefox-'), url], { stdio: 'ignore' })
      : () => spawn(process.env.CHROME || '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome', [...(process.env.CHROME_FLAGS || '').split(' ').filter(f => f), '--no-first-run', '--no-default-browser-check', '--user-data-dir=' + fs.mkdtempSync(os.tmpdir() + '/chrome-'), url], { stdio: 'ignore' });
    let chrome = start();
    close = async () => chrome.kill();
    setTimeout(() => {                                                    // seen once in a few dozen: a browser that starts and opens nothing
      if (!opened) { console.log('the browser opened nothing in 30 seconds: started again'); chrome.kill(); chrome = start(); }
    }, 30000).unref();
  }
  const late = setTimeout(() => { console.log('nothing more after ' + seconds + ' seconds'); over(); }, 1000 * seconds);
  await done;
  clearTimeout(late);
  await close();
  server.close();
  process.exit(0);
});
