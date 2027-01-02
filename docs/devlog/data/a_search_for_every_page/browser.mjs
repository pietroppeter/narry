// Opens the built site in Chromium at a phone's size, presses the magnifier, types, and says what the search finds.
//   node browser.mjs DOCS_FOLDER [PICTURES_FOLDER]
import http from 'node:http'
import { createRequire } from 'node:module'
import { readFile } from 'node:fs/promises'
const { chromium } = createRequire(import.meta.url)('playwright')
const [docs, pictures] = process.argv.slice(2)
const types = { html: 'text/html', css: 'text/css', js: 'text/javascript', json: 'application/json', woff2: 'font/woff2' }
const server = http.createServer(async (ask, answer) => {
  let path = decodeURIComponent(ask.url.split('?')[0])
  if (path.endsWith('/')) path += 'index.html'
  try {
    const body = await readFile(docs + path)
    answer.writeHead(200, { 'content-type': types[path.split('.').pop()] || 'application/octet-stream' }).end(body)
  } catch { answer.writeHead(404).end() }
}).listen(0)
const home = `http://localhost:${server.address().port}/`
const browser = await chromium.launch()
let failed = 0
const check = (ok, what) => { console.log((ok ? 'ok    ' : 'ERROR ') + what); if (!ok) failed++ }

async function open(look, width = 390) {
  const page = await browser.newPage({ viewport: { width, height: 760 }, deviceScaleFactor: 2, colorScheme: look })
  page.on('pageerror', e => check(false, 'an error on the page: ' + e.message))
  await page.route(/plausible|panpan|api\.github/, route => route.abort())
  await page.route(/bubble-star\.js/, route => route.fulfill({ path: docs + '/../deps/bubble-star/bubble-star.js', contentType: 'text/javascript' }))
  await page.goto(home + 'devlog/a-memory-checker/')
  return page
}
const found = page => page.$$eval('.search-list li', all => all.map(li => [li.querySelector('.title').textContent, li.querySelector('.title').getAttribute('href')]))

const page = await open('light')
await page.click('button.tool.search')
check(await page.evaluate(() => document.activeElement.matches('.search-line input')), 'the field takes the cursor at once')
await page.waitForSelector('.search-said:has-text("posts")')
const took = await page.evaluate(() => performance.getEntriesByType('resource').filter(r => /search\./.test(r.name)).map(r => r.name.split('/').pop().split('?')[0] + ' ' + r.decodedBodySize).join(', '))
console.log('      asked for when the window opens: ' + took)

// what is typed, and what must be the first result
for (const [typed, first] of [
  ['lengi', 'devlog/a-memory-checker/'], ['langhi', 'devlog/a-memory-checker/'], ['svd', 'api/#narry-decompositions.svd'], ['uniqueValues', 'api/#narry-functions.uniqueValues'],
  ['unique_values', 'api/#narry-functions.uniqueValues'], ['0098', 'decisions/#0098'], ['side.19', 'devlog/'], ['american spelling', 'decisions/#0151'],
  ['roadmap', 'roadmap/'], ['snow crystals', 'devlog/'], ['leak nimony', 'devlog/a-memory-checker/'], ['strides', ''], ['benchmark', 'benchmark/'], ['game of life', 'devlog/'], ['+', 'api/#narry-'], ['∙', 'api/#narry-operators.'], ['complex product', ''], ['how do i install', ''], ['user guide', 'guide/'], ['matirx', ''], ['decem', ''], ['zzqqxx', null]]) {
  await page.fill('.search-line input', '')
  const t = await page.evaluate(typed => {
    const field = document.querySelector('.search-line input'), start = performance.now()
    field.value = typed
    field.dispatchEvent(new Event('input'))
    return performance.now() - start
  }, typed)
  const results = await found(page), said = await page.textContent('.search-said')
  check(first === null ? results.length === 0 : results.length > 0 && results[0][1].replace('../../', '').startsWith(first),
    `${typed}: ${said} [${t.toFixed(0)} ms] ${results.slice(0, 4).map(r => r[0]).join(' | ')}`)
}
await page.fill('.search-line input', 'decem')
check(!(await page.textContent('.search-said')).includes('No page'), 'the beginning of a common word is not called missing')
await page.fill('.search-line input', 'strides')
await page.click('[data-only="post"]')
check((await found(page)).every(r => r[1].includes('devlog/')), 'only posts after Posts is pressed')
await page.keyboard.press('Escape')
check(await page.$eval('.search-sheet', s => !s.open), 'Escape closes it')
await page.keyboard.press('/')
check(await page.$eval('.search-sheet', s => s.open), 'the key / opens it')
check(await page.$eval('[data-only="all"]', b => b.getAttribute('aria-pressed') === 'true'), 'opened again, it shows everything')
const before = (await found(page)).length
await page.click('[data-more]')
check((await found(page)).length > before, 'Show more shows more')
await page.click('.search-line button')
check(await page.$eval('.search-sheet', s => !s.open), 'the × closes it')
await page.keyboard.press('/')
await page.fill('.search-line input', 'lengi')
await page.keyboard.press('ArrowDown')
check(await page.evaluate(() => document.activeElement.matches('.search-list a')), 'an arrow goes to the first result')
await page.keyboard.press('ArrowUp')
await page.fill('.search-line input', 'uniqueValues')
await page.keyboard.press('Enter')
await page.waitForURL(/api\//, { timeout: 5000 })
await page.waitForTimeout(2000)   // the page glides there
check(await page.evaluate(() => { const at = document.getElementById(location.hash.slice(1))?.getBoundingClientRect().top; return at > 0 && at < 760 }), 'Enter leads to the name in the Reference: ' + new URL(page.url()).hash)
check(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth), 'the page is as wide as the screen')

// the search shares no name with the figures of a page, which are programs written by `nim js` too: on the home page it once replaced their functions
await page.goto(home)
await page.waitForTimeout(1000)
await page.evaluate(() => { window.before = new Map(Object.getOwnPropertyNames(window).map(name => [name, window[name]])) })
await page.click('button.tool.search')
await page.waitForSelector('.search-said:has-text("posts")')
const changed = await page.evaluate(() => Object.getOwnPropertyNames(window).filter(name => /^nim|^NTI|_u\d|^framePtr|^excHandler/.test(name) && window.before.get(name) !== window[name]))
check(changed.length === 0, `the search leaves the figures of the home page alone (${changed.length} names changed)`)
await page.waitForTimeout(1500)   // the band of the home page moves: an error of its program is an error here

// the longest name of a page, beside five icons
await page.goto(home + 'two-compilers/')
await page.waitForSelector('button.tool.review:not([hidden])')
check(await page.evaluate(() => { const name = document.querySelector('.masthead .section'); return name.scrollWidth <= name.clientWidth && document.documentElement.scrollWidth <= innerWidth }), 'the bar has room for ' + await page.textContent('.masthead .section'))

if (pictures) for (const look of ['light', 'dark']) {
  const p = await open(look)
  await p.waitForSelector('button.tool.review:not([hidden])')
  await p.screenshot({ path: `${pictures}/bar-${look}.png` })
  await p.click('button.tool.search')
  await p.waitForSelector('.search-said:has-text("posts")')
  for (const typed of ['langhi', 'lengi', 'svd']) {
    await p.fill('.search-line input', typed)
    check(await p.$eval('.search-sheet', s => s.scrollWidth <= s.clientWidth), `${typed}, ${look}: nothing wider than the window`)
    await p.screenshot({ path: `${pictures}/${typed}-${look}.png` })
  }
}
await browser.close()
server.close()
console.log(failed ? `${failed} failed` : 'all as expected')
process.exit(failed ? 1 : 0)
