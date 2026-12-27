// The picture of the first page of a new repository, on a phone, in both modes: node shot.js NEW_REPOSITORY (needs Playwright). Writes light.jpg and dark.jpg.
const { chromium } = require('playwright');
(async () => {
  const browser = await chromium.launch();
  for (const colorScheme of ['light', 'dark']) {
    const page = await browser.newPage({ viewport: { width: 390, height: 1010 }, deviceScaleFactor: 2, colorScheme });
    await page.goto('file://' + process.argv[2] + '/docs/index.html');
    await page.locator('.phases details > summary').first().click();
    await page.mouse.move(0, 0);
    await page.waitForTimeout(1200);
    await page.screenshot({ path: __dirname + '/' + colorScheme + '.jpg', type: 'jpeg', quality: 72 });
  }
  await browser.close();
})();
