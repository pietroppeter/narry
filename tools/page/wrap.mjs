// A test of narry knows nothing of promises: this has the page open the GPU before the test's first line. node wrap.mjs IN.js OUT.js
import fs from 'fs';
const [from, to] = process.argv.slice(2);
const mark = '// ---- the end of narryGpu';
const text = fs.readFileSync(from, 'utf8');
fs.writeFileSync(to, `(async () => { const start = performance.now(); let counts = '';
try { ${text.replace(mark, 'await narryGpu.open();').replace(/^"use strict";/m, '')}
  if (typeof narryTest !== 'undefined') await narryTest;           // a test of a page's own has promises
  if (typeof narryGpu !== 'undefined') counts = narryGpu.counts;
  console.log('passes, in ' + ((performance.now() - start) / 1000).toFixed(1) + ' s' + (counts ? '; the GPU ran ' + counts[0] + ' kernels, and was waited for ' + counts[2] + ' times' : ''));
} catch (e) { console.log('fails: ' + String(e.message || e).slice(0, 300)); }
console.log('over'); })();`);
