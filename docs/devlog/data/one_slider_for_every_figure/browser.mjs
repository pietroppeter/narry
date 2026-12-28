// Opens the built pages in a headless Chromium of a phone's width, for the post One slider for every figure.
//   node browser.mjs count DOCS                 how many figures, sliders and buttons there are
//   node browser.mjs press DOCS                 presses every control of every figure, and says what did not answer
//   node browser.mjs photograph DOCS OUT WHICH  the pictures of the post; WHICH is before or after
// DOCS is the folder docs/ of a checkout whose pages are built.
import { createRequire } from 'module'
import fs from 'fs'
import http from 'http'
import path from 'path'
const { chromium } = createRequire(import.meta.url)('playwright')
const [, , what, docs, out, which] = process.argv
const types = { '.html': 'text/html', '.css': 'text/css', '.js': 'text/javascript', '.woff2': 'font/woff2', '.wasm': 'application/wasm' }
const server = http.createServer((q, r) => {
  let file = path.join(docs, decodeURIComponent(q.url.split('?')[0]))
  if (file.endsWith('/')) file += 'index.html'
  if (!fs.existsSync(file) || fs.statSync(file).isDirectory()) { r.writeHead(404); return r.end() }
  r.writeHead(200, { 'content-type': types[path.extname(file)] || 'application/octet-stream' })
  fs.createReadStream(file).pipe(r)
})
await new Promise(done => server.listen(0, done))
const home = `http://localhost:${server.address().port}/`
const browser = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan', '--use-vulkan=swiftshader', '--use-angle=vulkan'] })
const open = async (address, scale, scheme = 'light') => {
  const context = await browser.newContext({ viewport: { width: 390, height: 844 }, deviceScaleFactor: scale, colorScheme: scheme, reducedMotion: 'reduce' })
  const page = await context.newPage()
  page.wrong = []
  page.on('pageerror', e => page.wrong.push(e.message))
  await page.goto(home + address, { waitUntil: 'load' })
  await page.waitForTimeout(600)
  return page
}
const only = what === 'press' ? out : undefined       // press DOCS WORD: only the pages whose address has the word
const pages = () => ['', 'look/', 'playground/', 'guide/', ...fs.readdirSync(docs + '/devlog').map(d => `devlog/${d}/`)].filter(p => !only || p.includes(only))
  .filter(p => fs.existsSync(`${docs}/${p}index.html`) && /class="app[ "]/.test(fs.readFileSync(`${docs}/${p}index.html`, 'utf8')))
const forEach = async (list, work) => { const rest = [...list]; await Promise.all([0, 1, 2, 3].map(async () => { while (rest.length) await work(rest.shift()) })) }

if (what === 'count') {
  const sum = { pages: 0, figures: 0, sliders: 0, buttons: 0 }
  await forEach(pages(), async address => {
    const page = await open(address, 1)
    const n = await page.evaluate(() => ['.app', '.app input[type=range]', '.app button'].map(s => document.querySelectorAll(s).length))
    sum.pages++; sum.figures += n[0]; sum.sliders += n[1]; sum.buttons += n[2]
    await page.context().close()
  })
  console.log(JSON.stringify(sum))
} else if (what === 'press') {
  const did = { pages: 0, marks: 0, steps: 0, choices: 0, switches: 0, lines: 0, wrong: 0 }
  await forEach(pages(), async address => {
    const page = await open(address, 1)
    const found = await page.evaluate(async () => {
      const wrong = [], did = { marks: 0, steps: 0, choices: 0, switches: 0, lines: 0 }
      const rest = () => new Promise(done => setTimeout(done, 30))
      for (let k = 0; k < document.querySelectorAll('.app').length; k++) {
        const figure = () => document.querySelectorAll('.app')[k]        // asked each time: some are put in the page anew
        figure().scrollIntoView({ block: 'center', behavior: 'instant' })  // and some start only when they are seen
        await new Promise(done => setTimeout(done, figure().querySelector('canvas') || figure().dataset.app === 'layers' ? 6000 : 300))
        const all = what => [...figure().querySelectorAll(what)]
        for (let i = 0; i < all('[data-slide-to]').length; i++) {
          const b = all('[data-slide-to]')[i]; if (!b) break
          b.querySelector('span').click(); await rest()
          const then = all('[data-slide-to]')[i], slide = then.closest('.app-scale').querySelector('input')
          if (Math.abs(+slide.value - +then.dataset.slideTo) > 1e-6 + +slide.step / 2 || then.getAttribute('aria-pressed') !== 'true') wrong.push(`figure ${k}: mark ${then.textContent} (${slide.value})`)
          const line = then.getBoundingClientRect(), name = then.querySelector('span').getBoundingClientRect(), text = document.createRange()
          text.selectNodeContents(then.querySelector('span'))
          if (line.left < name.left - 1 || line.left > name.right + 1) wrong.push(`figure ${k}: the line of ${then.textContent} misses its name`)
          if (text.getBoundingClientRect().width > name.width) wrong.push(`figure ${k}: ${then.textContent} is wider than its frame`)
          if (name.right > innerWidth || name.left < 0) wrong.push(`figure ${k}: ${then.textContent} leaves the screen`)
          did.marks++
        }
        const names = all('.app-marks span').map(s => [s.textContent, s.getBoundingClientRect()])
        for (const [a, p] of names) for (const [b, q] of names)
          if (a < b && p.left < q.right && q.left < p.right && p.top < q.bottom && q.top < p.bottom) wrong.push(`figure ${k}: ${a} covers ${b}`)
        for (let i = 0; i < all('[data-slide-by]').length; i++) {
          const b = all('[data-slide-by]')[i], slide = b.closest('.app-scale').querySelector('input'), before = +slide.value, by = +b.dataset.slideBy
          b.click(); await rest()
          const want = Math.min(+slide.max, Math.max(+slide.min, before + by)), then = all('[data-slide-by]')[i].closest('.app-scale').querySelector('input')
          if (Math.abs(+then.value - want) > 1e-6) wrong.push(`figure ${k}: a step of ${by} from ${before} gave ${then.value}`)
          did.steps++
        }
        for (let i = 0; i < all('.app-choice button').length; i++) {
          const b = all('.app-choice button')[i]; if (!b || b.disabled) continue
          b.click(); await rest()
          const then = all('.app-choice button')[i]
          if (!then || then.getAttribute('aria-pressed') !== 'true') wrong.push(`figure ${k}: choice ${b.textContent}`)
          else if (then.closest('.app-choice').querySelectorAll('[aria-pressed=true]').length !== 1) wrong.push(`figure ${k}: two chosen beside ${b.textContent}`)
          did.choices++
        }
        for (let i = 0; i < all('.app-switch').length; i++) {
          const b = all('.app-switch')[i], before = b.getAttribute('aria-pressed'); if (b.disabled) continue
          b.click(); await rest()
          const then = all('.app-switch')[i]
          if (then.getAttribute('aria-pressed') === before) wrong.push(`figure ${k}: switch ${b.textContent}`)
          else { then.click(); await rest() }
          did.switches++
        }
        did.lines += all('.app-line-slider').length
        const wide = figure().getBoundingClientRect().right
        for (const e of all('.app-choice, .app-scale, .app-line-slider, .app-buttons')) if (e.getBoundingClientRect().right > wide + 1) wrong.push(`figure ${k}: ${e.className} is wider than the figure`)
      }
      return { wrong, did }
    })
    did.pages++
    for (const k in found.did) did[k] += found.did[k]
    for (const w of [...found.wrong, ...page.wrong]) { did.wrong++; console.log('ERROR', address, w) }
    await page.context().close()
  })
  console.log(JSON.stringify(did))
} else {
  // only what is under the picture of a figure: from the title of its slider, or its first row of buttons, to its end
  for (const [name, address, from] of [['ball', 'devlog/rays-through-a-glass-ball/', '.app-slide, .app-scale'], ['line', 'devlog/watch-a-line-learn/', '.app-buttons'],
    ['replay', 'devlog/the-build-up-replayed/', 'input[type=range]']]) {
    const page = await open(address, 2)
    const app = page.locator('.app').first()
    await app.scrollIntoViewIfNeeded()
    await page.waitForTimeout(1500)
    const box = await app.evaluate((e, [from, name]) => {
      const b = e.getBoundingClientRect(), f = e.querySelector(from).getBoundingClientRect()
      const under = name === 'replay' ? [...e.querySelectorAll('button')].pop().getBoundingClientRect().bottom + 8 : b.bottom
      return { x: b.left - 14, y: f.top - 8 + scrollY, width: b.width + 28, height: under - f.top + (name === 'replay' ? 0 : 16) }
    }, [from, name])
    await page.screenshot({ path: `${out}/${name}_${which}.jpg`, type: 'jpeg', quality: 82, clip: box, fullPage: true })
    console.log(name, Math.round(box.width), Math.round(box.height))
    await page.context().close()
  }
}
await browser.close()
server.close()
