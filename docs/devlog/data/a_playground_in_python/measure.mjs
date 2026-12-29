// Runs the playground's programs in Pyodide under Node, 60 pictures of each at most, and writes measured.json: from the root of the repository,
//   sh docs/devlog/data/narry_in_pyscript/fetch.sh && node docs/devlog/data/a_playground_in_python/measure.mjs
import { readdirSync, readFileSync, writeFileSync } from "node:fs";
import { fileURLToPath } from "node:url";
const docs = fileURLToPath(new URL("../../../", import.meta.url));
const { loadPyodide } = await import(docs + "assets/pyodide/pyodide.mjs");
const python = await loadPyodide();
await python.loadPackage(docs + "assets/pyodide/" + readdirSync(docs + "assets/pyodide").find(f => f.startsWith("narry-")), { messageCallback() {}, checkIntegrity: false });
python.runPython(readFileSync(docs + "playground/playground.py", "utf8"));
const start = python.globals.get("start"), more = python.globals.get("more");
const rows = [];
for (const name of ["snow", "lace", "life", "mandelbrot", "drum", "magnet"]) {
  const program = readFileSync(docs + `playground/programs/${name}.py`, "utf8");
  let best = null;
  for (let round = 0; round < 3; round++) {                // the best of three: a busy machine only adds time
    const begun = performance.now();
    let answer = start(program).toJs(), pictures = 1;
    if (answer[8]) throw new Error(name + ": " + answer[1]);
    const first = performance.now() - begun, tiles = answer[4] * answer[5];
    while (answer[7] && pictures < 60) { answer = more().toJs(); pictures++; }
    const each = pictures > 1 ? (performance.now() - begun - first) / (pictures - 1) : first;
    if (!best || each < best.each) best = { program: name, tiles, first: +first.toFixed(1), each: +each.toFixed(1), pictures };
  }
  rows.push(best);
}
writeFileSync(new URL("measured.json", import.meta.url), JSON.stringify({ about: "Milliseconds of work for the first picture of each program and for each after it, in Pyodide 314.0.8 under Node " + process.version, rows }, null, 1) + "\n");
