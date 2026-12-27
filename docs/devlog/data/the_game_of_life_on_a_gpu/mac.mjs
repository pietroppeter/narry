// Opens the figure *measure my device* in Chrome, as a reader would, presses its button and prints what its *copy the results* copies:
//   nim js -d:release -o:/tmp/app.js app.nim && node mac.mjs /tmp/app.js
import http from 'http';
import fs from 'fs';
import os from 'os';
import { spawn } from 'child_process';
const page = `<!doctype html><meta charset="utf-8"><div class="app" data-app="sizes"></div><script>
const say = t => fetch('/say', { method: 'POST', body: t });
addEventListener('error', e => say('ERROR ' + e.message));
addEventListener('unhandledrejection', e => say('ERROR ' + e.reason));
</script><script src="/program.js"></script><script>
setTimeout(async () => {
  const root = document.querySelector('[data-app=sizes]'), copied = [];
  Object.defineProperty(navigator, 'clipboard', { value: { writeText: t => copied.push(t) } });
  root.querySelector('button').click();
  while (!root.querySelector('[data-copy]') && !/stopped/.test(root.innerText)) await new Promise(f => setTimeout(f, 200));
  if (root.querySelector('[data-copy]')) root.querySelector('[data-copy]').click();
  say(copied.join('\\n') || root.innerText);
}, 2000);
</script>`;
let chrome;
const server = http.createServer((ask, answer) => {
  if (ask.url === '/say') {
    let t = '';
    ask.on('data', d => t += d);
    ask.on('end', () => { answer.end(); console.log(t); chrome.kill(); process.exit(0); });
  } else if (ask.url === '/program.js') answer.setHeader('content-type', 'text/javascript').end(fs.readFileSync(process.argv[2]));
  else answer.setHeader('content-type', 'text/html').end(page);
}).listen(0, () => {
  chrome = spawn(process.env.CHROME || '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome', [...(process.env.CHROME_FLAGS || '').split(' ').filter(f => f),
    '--no-first-run', '--no-default-browser-check', '--user-data-dir=' + fs.mkdtempSync(os.tmpdir() + '/chrome-'), `http://localhost:${server.address().port}/`], { stdio: 'ignore' });
  setTimeout(() => { console.log('nothing after five minutes'); chrome.kill(); process.exit(1); }, 300000);
});
