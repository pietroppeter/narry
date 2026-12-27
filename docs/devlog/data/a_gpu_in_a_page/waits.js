// What a page gives a program compiled to WebAssembly in place of `through_wgpu.c`: the calls of `src/narry/backends/gpu/page.js`, by handle.
// Reading numbers is the only call that waits. `WebAssembly.Suspending` puts the program to sleep until the promise is kept, and the page goes on.
function narryProgram(module, sleeps) {
  let wasm;
  const g = narryGpu, things = new Map(), kernels = new Map();
  let last = 1n;
  const kept = thing => { things.set(++last, thing); return last; };
  const bytes = (at, n) => new Uint8Array(wasm.memory.buffer, at, Number(n));
  const words = (at, n) => new Int32Array(wasm.memory.buffer.slice(at, at + 4 * Number(n)));
  let there = 0;                                   // the last text handed over
  const text = s => { const b = new TextEncoder().encode(s + '\0'), at = s ? wasm.malloc(b.length) : (there = there || wasm.malloc(1)); bytes(at, b.length).set(b); return at; };
  const get = async (room, at, numbers, n) => { const z = new Int32Array(Number(n) / 4); if (await g.later(things.get(room), Number(at), z)) return 0; new Int32Array(wasm.memory.buffer, numbers, z.length).set(z); return 1; };
  const getNow = (room, at, numbers, n) => { const z = new Int32Array(Number(n) / 4); g.now(things.get(room), Number(at), z); new Int32Array(wasm.memory.buffer, numbers, z.length).set(z); return 1; };
  const env = {
    narry_gpu_open: () => g.device ? 1 : 0,
    narry_gpu_problem: () => { const p = g.problem; g.problem = ''; return text(p); },
    narry_gpu_largest: () => BigInt(g.largest),
    narry_gpu_count: which => BigInt(g.counts[which]),
    narry_gpu_answered_by_processor: () => { g.counts[4]++; },
    narry_gpu_room: n => { const r = g.room(Number(n)); return r ? kept(r) : 0n; },
    narry_gpu_give_back: room => { g.giveBack(things.get(room)); things.delete(room); },
    narry_gpu_put: (room, at, numbers, n) => g.put(things.get(room), Number(at), words(numbers, n / 4n)),
    narry_gpu_get: sleeps ? new WebAssembly.Suspending(get) : getNow,
    narry_gpu_kernel: (name, n) => kernels.get(new TextDecoder().decode(bytes(name, n))) || 0n,
    narry_gpu_compile: (name, n, code, m) => {
      const called = new TextDecoder().decode(bytes(name, n)), k = kept(g.compile(called, new TextDecoder().decode(bytes(code, m))));
      kernels.set(called, k);
      return k;
    },
    narry_gpu_run: (kernel, rooms, n, told, m, x, y) => g.run(things.get(kernel), Array.from(new BigUint64Array(wasm.memory.buffer.slice(rooms, rooms + 8 * n)), r => things.get(r)), words(told, m), x, y),
  };
  const system = {
    fd_close: () => 8, fd_seek: () => 8, fd_fdstat_get: () => 8, proc_exit: n => { throw new Error('the program stopped with ' + n); },
    fd_write: (fd, parts, n, done) => {
      const w = words(parts, 2 * n);
      let all = '', count = 0;
      for (let k = 0; k < n; k++) { all += new TextDecoder().decode(bytes(w[2 * k], w[2 * k + 1])); count += w[2 * k + 1]; }
      console.log(all.trimEnd());
      new Int32Array(wasm.memory.buffer, done, 1)[0] = count;
      return 0;
    },
  };
  wasm = new WebAssembly.Instance(module, { env, wasi_snapshot_preview1: system }).exports;
  if (wasm._initialize) wasm._initialize();
  wasm.NimMain();
  const call = f => sleeps ? WebAssembly.promising(f) : f;
  return { loop: call(wasm.loop), bell: call(wasm.bell), rooms: wasm.rooms, memory: () => wasm.memory.buffer.byteLength };
}
