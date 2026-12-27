// Asks the function `land` of land.wgsl, run as a kernel on a GPU, for the distances of the points that check.nim wrote:
//   nim r check.nim points > points.txt && node check.js points.txt
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path');
(async () => {
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--use-webgpu-adapter=swiftshader', '--enable-features=Vulkan'] });
  const p = await b.newPage();
  await p.route('**/*', r => r.fulfill({ contentType: 'text/html', body: '' }));
  await p.goto('http://localhost/');
  const rows = fs.readFileSync(process.argv[2], 'utf8').trim().split('\n').map(l => l.split(' ').map(Number));
  const code = fs.readFileSync(path.join(__dirname, 'land.wgsl'), 'utf8') +
    `\n@group(0) @binding(1) var<storage, read_write> all: array<vec4f>;
    @compute @workgroup_size(64) fn item(@builtin(global_invocation_id) id: vec3u) { all[id.x].w = land(all[id.x].xyz, 0.25) + 0.0 * frame.sun; }`;
  const got = await p.evaluate(async ({ code, rows }) => {
    const d = await (await navigator.gpu.requestAdapter()).requestDevice(), m = d.createShaderModule({ code });
    const pipe = await d.createComputePipelineAsync({ layout: 'auto', compute: { module: m, entryPoint: 'item' } });
    const size = rows.length * 16, a = d.createBuffer({ size, usage: 0x8C }), u = d.createBuffer({ size: 64, usage: 0x48 }), back = d.createBuffer({ size, usage: 9 });
    d.queue.writeBuffer(a, 0, new Float32Array(rows.flatMap(r => [r[0], r[1], r[2], 0])));
    const e = d.createCommandEncoder(), s = e.beginComputePass();
    s.setPipeline(pipe);
    s.setBindGroup(0, d.createBindGroup({ layout: pipe.getBindGroupLayout(0), entries: [{ binding: 0, resource: { buffer: u } }, { binding: 1, resource: { buffer: a } }] }));
    s.dispatchWorkgroups(Math.ceil(rows.length / 64)); s.end();
    e.copyBufferToBuffer(a, 0, back, 0, size); d.queue.submit([e.finish()]);
    await back.mapAsync(1);
    return Array.from(new Float32Array(back.getMappedRange())).filter((_, i) => i % 4 === 3);
  }, { code, rows });
  const off = got.map((v, i) => Math.abs(v - rows[i][3])).sort((a, b) => a - b);
  console.log(`the GPU's distances | ${off.length} points | half within ${off[off.length >> 1].toExponential(1)} | all within ${off[off.length - 1].toExponential(1)}`);
  await b.close();
})();
