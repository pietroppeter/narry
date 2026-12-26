// The page of waits.nim: put after page.js, waits.js and `const narryWasm = "<the module, in base 64>"` (memory.sh does).
(async () => {
  await narryGpu.open();
  const [how, items, turns] = narryHow.split(' ');
  const module = await WebAssembly.compile(Uint8Array.from(atob(narryWasm), c => c.charCodeAt(0)));
  const p = narryProgram(module, how === 'sleeps');
  let ticks = 0;
  if (how === 'sleeps') setInterval(() => ticks++, 1);       // the page's own work, which goes on while the program sleeps
  if (items === 'bell') { console.log('bell | ' + await p.bell(1000)); console.log('over'); return; }
  const before = narryGpu.counts[3], start = performance.now();
  const x = await p.loop(+items, +turns);
  const ms = Math.round(performance.now() - start);
  console.log(`WebAssembly, ${how} | ${items} | ${turns} | ${narryGpu.counts[3] - before} | ${(narryMade / 1e6).toFixed(1)} | ${ms} | the page ran ${ticks} times meanwhile`);
  console.log('over');
})();
