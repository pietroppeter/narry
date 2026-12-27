// Presses the figures in a headless Chromium, whose stand-in for a GPU is SwiftShader, a program that plays one on the processor:
//   nim js -d:release -o:/tmp/app.js app.nim && node browser.js /tmp/app.js [PICTURE.png] > browser.txt
const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan', '--use-vulkan=swiftshader', '--use-angle=vulkan'] });
  const p = await b.newPage({ viewport: { width: 390, height: 900 } });
  p.on('pageerror', e => console.log('ERROR ' + e.message));
  await p.route('**/*', r => r.fulfill({ contentType: 'text/html', body: `<style>canvas { width: 100% }</style>
    <body><style>html { --secondary: #0E6E9E; --primary: #8E3A93; --photo-light: #fff }</style><div class="app" data-app="stones"></div><div class="app" data-app="ways"></div>` }));
  await p.goto('http://localhost/');
  await p.addScriptTag({ path: process.argv[2] });
  await p.waitForTimeout(4000);
  console.log('stones |', await p.innerText('[data-app="stones"] [data-note]'));
  if (process.argv[3]) await p.locator('canvas').screenshot({ path: process.argv[3] });
  await p.evaluate(() => { globalThis.before = narryGpu.device; narryGpu.device.destroy(); });          // as a phone may do
  await p.waitForTimeout(3000);
  console.log('after the GPU was taken back |', await p.evaluate(() => narryGpu.device !== before), '|', await p.innerText('[data-app="stones"] [data-note]'));
  await p.click('[data-app="ways"] button');
  await p.waitForSelector('[data-copy]', { timeout: 120000 });
  console.log((await p.innerText('[data-app="ways"]')).trim());
  await b.close();
})();
