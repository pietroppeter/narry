// Films narry's home page for the forum, and takes its pictures, on a phone's width:
//   node page.js FOLDER shots|flake|built|home     SITE is the site to film, the published one by default
// `home` needs BAND, the folder docs/assets/band of a built site, and keeps the frames of its films in REELS, when given
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process');
const site = process.env.SITE || 'https://pietroppeter.github.io/narry/';
const [out, what] = process.argv.slice(2);
const open = async (b, width, scale) => {
  const p = await b.newPage({ viewport: { width, height: 844 }, deviceScaleFactor: scale, colorScheme: 'light' });
  p.on('pageerror', e => console.log('ERROR ' + e.message.slice(0, 200)));
  return p;
};
const does = {
  // the contents of the page, open. The top of the page is a picture of the film `home`
  shots: async b => {
    const p = await open(b, 390, 2);
    await p.goto(site); await p.waitForTimeout(2500);
    const bottom = s => p.evaluate(s => Math.ceil(document.querySelector(s).getBoundingClientRect().bottom + scrollY), s);
    const hint = await bottom('.band-hint');
    await p.click('.band-hint button');                       // the band stands still
    await p.click('.toc summary'); await p.waitForTimeout(800);
    const toc = await bottom('.toc');
    const cut = (name, y, height) => p.screenshot({ path: path.join(out, name + '.png'), fullPage: true, clip: { x: 0, y, width: 390, height } });
    await cut('home-contents', hint + 10, toc - hint + 6);
    console.log({ hint, toc });
  },
  // the app that grows a snowflake: a name typed, and its crystal
  flake: async b => {
    const p = await open(b, 390, 1.25);
    await p.clock.install();
    await p.goto(site);
    await p.clock.runFor(500);
    const app = p.locator('[data-app=flake]').first();
    await app.evaluate(e => e.scrollIntoView({ behavior: 'instant' }));
    await app.locator('svg').first().waitFor();
    for (let i = 0; i < 40 && !(await app.locator('[data-ready], svg').count()); i++) await p.waitForTimeout(100);
    await p.waitForTimeout(2500);                             // its script comes late
    await p.addStyleTag({ content: '.app-flakes, [data-app=flake] canvas { visibility: hidden }' });
    const input = app.locator('input').first();
    const form = await input.boundingBox();
    const y0 = await p.evaluate(() => scrollY);
    let n = 0;
    const shot = async () => {
      const f = await input.boundingBox(), s = await app.locator('svg').first().boundingBox();
      if (n === 0) shot.clip = { x: s.x - 6, y: f.y - 8, width: s.width + 12, height: s.y + s.height + 40 - f.y };
      await p.screenshot({ path: path.join(out, String(n++).padStart(4, '0') + '.png'), clip: shot.clip });
    };
    await p.evaluate(top => window.scrollBy(0, top), form.y - 60);
    for (const text of ['', 'n', 'ni', 'nim', 'nim', 'nim ', 'nim f', 'nim fo', 'nim for', 'nim foru', 'nim forum', 'nim forum']) { await input.fill(text); await p.clock.runFor(50); await shot(); }
    await app.locator('button[type=submit]').click();
    for (let i = 0, before = '', same = 0; i < 400 && same < 3; i++) {
      await p.clock.runFor(+process.env.STEP || 45);
      await shot();
      const words = (await app.innerText()).match(/step \d+/)[0];
      same = words === before ? same + 1 : 0; before = words;
    }
    console.log(n + ' frames, ' + (await app.innerText()).slice(-160).replace(/\n/g, ' | '));
  },
  // the top of the page, with its band of pictures that moves. The page's own clock is turned by hand. Chromium here plays no MP4, so the
  // films get their turns from the page and their pictures from us: BAND is the folder with their files (docs/assets/band). The page draws
  // the order of the squares at random at every visit: here the ones of `first` change places with whatever came first
  home: async b => {
    const p = await open(b, 390, 2), fps = 25, seconds = 9.6, pace = 2;      // the band goes at twice its speed on the page
    await p.addInitScript(() => {
      Object.assign(HTMLMediaElement.prototype, { play() { this.runs = true; return Promise.resolve(); }, pause() { this.runs = false; } });
      Object.defineProperty(HTMLMediaElement.prototype, 'currentTime', { set(t) { this.at = 0; }, get() { return 0; } });
    });
    await p.clock.install();
    const first = ['mandelbrot', 'julia', 'town', 'valley', 'life', 'ball', 'roots', 'rainbow', 'formula', 'crystal', 'globe', 'shader'];
    await p.goto(site); await p.clock.runFor(200); await p.waitForTimeout(300);
    const films = {};
    for (const name of await p.evaluate(() => [...document.querySelectorAll('.band ul video')].map(v => v.getAttribute('src').match(/(\w+)\.mp4/)[1]))) {
      const at = path.join(process.env.REELS || out, name);
      if (!fs.existsSync(at)) {
        fs.mkdirSync(at, { recursive: true });
        execFileSync('ffmpeg', ['-v', 'error', '-y', '-i', path.join(process.env.BAND, name + '.mp4'), '-r', fps, '-vf', 'scale=340:-1', '-q:v', '2', path.join(at, '%04d.jpg')]);
      }
      films[name] = fs.readdirSync(at).length;
    }
    await p.route('**/reel/**', r => r.fulfill({ path: path.join(process.env.REELS || out, ...new URL(r.request().url()).pathname.split('/').slice(-2)) }));
    await p.evaluate(([films, first]) => {
      const reels = [...document.querySelectorAll('.band ul video')].map(v => {
        const c = document.createElement('canvas');
        c.style.cssText = 'position:absolute;inset:0;width:100%;height:100%;object-fit:cover;opacity:0;pointer-events:none';
        v.parentNode.style.position = 'relative'; v.style.visibility = 'hidden'; v.after(c);
        return { v, c, name: v.getAttribute('src').match(/(\w+)\.mp4/)[1], seen: 0 };
      });
      first.forEach((name, i) => {
        const a = reels[i], b = reels.find(r => r.name === name), [x, y] = [a, b].map(r => r.v.parentNode.querySelector('img'));
        [a.name, b.name] = [b.name, a.name]; [x.src, y.src] = [y.src, x.src];
      });
      window.reel = () => Promise.all(reels.map(async r => {
        const on = r.v.runs && r.v.classList.contains('on');
        r.seen = Math.min(1, Math.max(0, r.seen + (on ? 0.12 : -0.12)));
        r.c.style.opacity = r.seen;
        if (!on) { if (!r.seen) r.v.at = 0; return; }
        const i = new Image(); i.src = 'reel/' + r.name + '/' + String((r.v.at || 0) + 1).padStart(4, '0') + '.jpg'; await i.decode();
        if (r.c.width !== i.width) { r.c.width = i.width; r.c.height = i.height; }
        r.c.getContext('2d').drawImage(i, 0, 0);
        r.v.at = (r.v.at || 0) + 1;
        if (r.v.at >= films[r.name]) r.v.dispatchEvent(new Event('ended'));
      }));
    }, [films, first]);
    const height = await p.evaluate(() => Math.ceil(document.querySelector('.band-hint').getBoundingClientRect().bottom)) + 14;
    await p.clock.runFor(3000);                                              // the band has found its speed
    for (let n = 0; n < fps * seconds; n++) {
      await p.evaluate(() => reel());
      await p.clock.runFor(1000 / fps * pace);
      await p.screenshot({ path: path.join(out, String(n).padStart(4, '0') + '.png'), clip: { x: 0, y: 0, width: 390, height } });
    }
    console.log(height);
  },
  // the phases of How it was built, from the first step to the announcement: a square appears when its step was done (when.json)
  built: async b => {
    const p = await open(b, 480, 1.25);
    await p.goto(site); await p.waitForTimeout(1500);
    const when = JSON.parse(fs.readFileSync(path.join(__dirname, 'when.json')));
    const minutes = when.phases.flatMap(p => [...p.steps, ...p.quests]).sort((a, b) => a - b);
    const clip = await p.evaluate(when => {
      const phases = [...document.querySelectorAll('.phases > li')], line = [...document.querySelectorAll('p')].find(e => e.textContent.startsWith('So far, '));
      phases.slice(when.phases.length).forEach(e => e.remove());
      document.querySelector('.phase-kinds li:last-child').remove();                  // nothing here is still to do
      // the header would stay over the first phase. The steps under way while this is filmed, the announcement and its release, are done when it is seen
      document.head.insertAdjacentHTML('beforeend', '<style>.phases > li{transition:none} header{display:none!important}</style>');
      document.querySelectorAll('.phases .started').forEach(e => e.classList.replace('started', 'done'));
      document.querySelectorAll('.phases .now').forEach(e => e.remove());
      const rows = when.phases.map((w, k) => {
        const sheet = phases[k].querySelector('summary') || phases[k];
        const [a, b] = [...sheet.querySelectorAll('.steps')].map(r => [[...r.querySelectorAll('i')], r.querySelector('.count')]);
        if (a[0].length !== w.steps.length || (b ? b[0].length : 0) !== w.quests.length) throw Error('phase ' + k + ' has other squares');
        return { li: phases[k], parts: [[a, w.steps, 'step'], [b, w.quests, 'side quest']].filter(x => x[0]) };
      });
      window.at = minute => {
        const all = [0, 0];
        for (const r of rows) {
          let any = false;
          r.parts.forEach(([[tiles, count], times, word], j) => {
            let n = 0;
            tiles.forEach((t, i) => { const on = times[i] <= minute; t.style.visibility = on ? '' : 'hidden'; n += on; });
            count.textContent = n + ' ' + word + (n === 1 ? '' : 's'); count.style.visibility = n ? '' : 'hidden';
            all[j] += n; any = any || n > 0;
          });
          r.li.style.opacity = any ? 1 : 0.28;
        }
        const day = new Date(Date.parse(when.start + 'Z') + minute * 60000).toLocaleDateString('en-GB', { day: 'numeric', month: 'long', timeZone: 'UTC' });
        line.innerHTML = '<strong>' + day + '</strong>: ' + all[0] + ' step' + (all[0] === 1 ? '' : 's') + ' and ' + all[1] + ' side quest' + (all[1] === 1 ? '' : 's');
      };
      const top = line.getBoundingClientRect().top + scrollY, end = phases[when.phases.length - 1].getBoundingClientRect().bottom + scrollY;
      return { x: 0, y: top - 10, width: innerWidth, height: end - top + 20 };
    }, when);
    await p.setViewportSize({ width: 480, height: Math.ceil(clip.height) + 40 });
    await p.evaluate(y => window.scrollTo({ top: y, behavior: 'instant' }), clip.y);
    const y = clip.y - await p.evaluate(() => scrollY);
    // a large date over the squares each time the day changes: it comes up, stays about a second and fades
    await p.evaluate(({ x, y, w, h }) => {
      document.body.insertAdjacentHTML('beforeend', `<div id="day" style="position:fixed;z-index:9;left:${x}px;top:${y}px;width:${w}px;height:${h}px;display:grid;place-items:center;pointer-events:none;opacity:0">
        <span style="font:700 3.1rem/1 var(--display);color:var(--ink);background:color-mix(in srgb,var(--paper) 90%,transparent);padding:1.5rem 2rem;border-radius:4px;white-space:nowrap"></span></div>
        <div id="tap" style="position:fixed;z-index:9;width:44px;height:44px;margin:-22px;border-radius:50%;background:#1e1f22;opacity:0;pointer-events:none"></div>`);
      window.day = (text, seen) => { const d = document.getElementById('day'); d.firstElementChild.textContent = text; d.style.opacity = seen; d.firstElementChild.style.transform = `translateY(${(1 - seen) * 14}px)`; };
      window.tap = (x, y, seen, size) => Object.assign(document.getElementById('tap').style, { left: x + 'px', top: y + 'px', opacity: seen, transform: `scale(${size})` });
    }, { x: 0, y, w: clip.width, h: Math.min(clip.height, 1100) });
    let n = 0;
    const shot = () => p.screenshot({ path: path.join(out, String(n++).padStart(4, '0') + '.png'), clip: { x: 0, y, width: clip.width, height: clip.height } });
    const dayOf = m => new Date(Date.parse(when.start + 'Z') + Math.max(m, 0) * 60000).toLocaleDateString('en-GB', { day: 'numeric', month: 'long', timeZone: 'UTC' });
    const seen = [.5, 1, 1, 1, 1, 1, 1, 1, 1, 1, .8, .6, .4, .2, 0];
    const moments = [-1, ...new Set(minutes)];
    let shown = '', since = 99;
    for (const m of moments) {
      const today = dayOf(m), fresh = today !== shown;
      if (fresh) { shown = today; since = 0; }
      await p.evaluate(m => at(m), m);
      // the squares wait while a new date comes up, and go on under it
      for (let k = 0; k < (fresh ? 6 : 1); k++) { await p.evaluate(([t, o]) => day(t, o), [shown, seen[since] ?? 0]); since++; await shot(); }
    }
    for (let k = 0; k < 16; k++) { await p.evaluate(([t, o]) => day(t, o), [shown, seen[since] ?? 0]); since++; await shot(); }
    // a press on a phase, and its squares fly to their rows; then a press on one of the rows
    const press = async el => {
      const r = await el.boundingBox(), [x, t] = [r.x + Math.min(r.width * .55, 260), r.y + Math.min(r.height / 2, 40)];
      for (const [o, z] of [[.15, 1.5], [.3, 1.2], [.4, 1], [.4, .8], [.4, .8]]) { await p.evaluate(a => tap(...a), [x, t, o, z]); await shot(); }
      await p.evaluate(() => tap(0, 0, 0, 1));
      await el.evaluate(e => { e.click(); document.getAnimations().forEach(a => a.pause()); });
    };
    const phase = p.locator('.phases > li').nth(1);
    await press(phase.locator('> details > summary'));
    for (let t = 0; t <= 1500; t += 1000 / 12) { await p.evaluate(t => document.getAnimations().forEach(a => { a.currentTime = Math.min(t, a.effect.getComputedTiming().endTime - 1); }), t); await shot(); }
    await p.evaluate(() => document.getAnimations().forEach(a => a.finish()));
    for (let k = 0; k < 14; k++) await shot();
    await press(phase.locator('.posts summary').nth(+process.env.ROW || 3));
    await p.evaluate(() => document.getAnimations().forEach(a => a.finish()));
    await shot();
    console.log(n + ' frames', clip);
  },
};
(async () => { const b = await chromium.launch(); await does[what](b); await b.close(); })();
