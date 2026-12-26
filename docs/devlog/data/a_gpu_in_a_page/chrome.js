// Runs a program in Chromium, whose stand-in for a GPU is SwiftShader, until it says `over`: node chrome.js FILE.js [what globalThis.narryHow is]
const { chromium } = require('playwright');
const fs = require('fs');
(async () => {
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan', '--use-vulkan=swiftshader', '--use-angle=vulkan'] });
  const p = await b.newPage();
  await p.route('**/*', r => r.fulfill({ body: '<html></html>', contentType: 'text/html' }));
  await p.goto('http://localhost/');
  const over = new Promise(done => p.on('console', m => { if (m.text() === 'over') done(); else if (!m.text().startsWith('WebGPU canvas')) console.log(m.text()); }));
  p.on('pageerror', e => { console.log('ERROR ' + e.message); process.exit(1); });
  p.on('crash', () => { console.log('the page crashed'); process.exit(1); });
  await p.evaluate(how => {
    globalThis.narryHow = how;
    globalThis.narryMade = 0;                     // the bytes of the GPU's memory that the page has asked for
    const make = GPUDevice.prototype.createBuffer;
    GPUDevice.prototype.createBuffer = function (wish) { if (wish.usage & 0x80 && wish.size !== 131072) narryMade += wish.size; return make.call(this, wish); };
  }, process.argv[3] || '');
  await p.addScriptTag({ content: fs.readFileSync(process.argv[2], 'utf8') });
  await over;
  await b.close();
})();
