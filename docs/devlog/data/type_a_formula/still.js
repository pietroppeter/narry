// The still picture of the post *Type a formula, see its landscape*, taken from its own figure in Chromium once the page is built:
// node still.js PAGE.html FOLDER (needs Playwright). It writes hills.jpg, what a reader sees before the script runs.
const { chromium } = require('playwright')
const fs = require('fs')
;(async () => {
  const browser = await chromium.launch()
  const page = await (await browser.newContext({ viewport: { width: 1000, height: 1200 }, deviceScaleFactor: 2 })).newPage()
  await page.goto('file://' + require('path').resolve(process.argv[2]))
  for (const [example, name] of [[0, 'hills']]) {
    await page.click(`[data-example="${example}"]`)
    await page.waitForTimeout(1500)
    const data = await page.evaluate(() => document.querySelector('.app-land canvas').toDataURL('image/jpeg', 0.82))
    fs.writeFileSync(`${process.argv[3]}/${name}.jpg`, Buffer.from(data.split(',')[1], 'base64'))
  }
  await browser.close()
})()
