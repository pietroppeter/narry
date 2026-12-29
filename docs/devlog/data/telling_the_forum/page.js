// Films narry's home page for the forum, and takes its pictures, on a phone's width:
//   node page.js FOLDER shots|flake|built     SITE is the site to film, the published one by default
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
const site = process.env.SITE || 'https://pietroppeter.github.io/narry/';
const [out, what] = process.argv.slice(2);
const open = async (b, width, scale) => {
  const p = await b.newPage({ viewport: { width, height: 844 }, deviceScaleFactor: scale, colorScheme: 'light' });
  p.on('pageerror', e => console.log('ERROR ' + e.message.slice(0, 200)));
  return p;
};
const does = {
  // the top of the page, the same with the contents open, and the two halves of that one side by side
  shots: async b => {
    const p = await open(b, 390, 2);
    await p.goto(site); await p.waitForTimeout(2500);
    const bottom = s => p.evaluate(s => Math.ceil(document.querySelector(s).getBoundingClientRect().bottom + scrollY), s);
    const hint = await bottom('.band-hint');
    await p.click('.band-hint button');                       // the band stands still
    await p.click('.toc summary'); await p.waitForTimeout(800);
    const toc = await bottom('.toc');
    const cut = (name, y, height) => p.screenshot({ path: path.join(out, name + '.png'), fullPage: true, clip: { x: 0, y, width: 390, height } });
    await cut('home-top', 0, hint + 14);
    await cut('home-long', 0, toc + 16);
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
  // the phases of How it was built, from the first step to release 0.3.0: a square appears when its step was done (when.json)
  built: async b => {
    const p = await open(b, 480, 1.25);
    await p.goto(site); await p.waitForTimeout(1500);
    const when = JSON.parse(fs.readFileSync(path.join(__dirname, 'when.json')));
    const minutes = when.phases.flatMap(p => [...p.steps, ...p.quests]).sort((a, b) => a - b);
    const clip = await p.evaluate(when => {
      const phases = [...document.querySelectorAll('.phases > li')], line = [...document.querySelectorAll('p')].find(e => e.textContent.startsWith('So far, '));
      phases.slice(when.phases.length).forEach(e => e.remove());
      document.querySelector('.phase-kinds li:last-child').remove();                  // nothing here is still to do
      document.head.insertAdjacentHTML('beforeend', '<style>.phases > li{transition:none} .phases .name::after{content:none!important}</style>');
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
    const moments = [-1, ...new Set(minutes)];
    for (let i = 0; i < moments.length; i++) {
      await p.evaluate(m => at(m), moments[i]);
      await p.screenshot({ path: path.join(out, String(i).padStart(4, '0') + '.png'), clip: { x: 0, y, width: clip.width, height: clip.height } });
    }
    console.log(moments.length + ' frames', clip);
  },
};
(async () => { const b = await chromium.launch(); await does[what](b); await b.close(); })();
