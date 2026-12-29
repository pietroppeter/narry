// How long each part takes in a page, with narry's arrays and with NumPy's: writes speed.json. Under Node, beside an installed pyodide@314.0.8:
//   node docs/devlog/data/guess_the_digit_you_draw/speed.mjs path/to/node_modules/pyodide/pyodide.mjs
import { readdirSync, readFileSync, writeFileSync } from "node:fs";
import { dirname, resolve } from "node:path";
import { fileURLToPath } from "node:url";
const here = dirname(fileURLToPath(import.meta.url)), files = resolve(here, "../../../assets/pyodide") + "/";
const { loadPyodide } = await import(resolve(process.argv[2]));
const laps = {}; let then = performance.now();
const lap = name => { const now = performance.now(); laps[name] = now - then; then = now; };
const wheels = readFileSync(files + "packages.sha256", "utf8").trim().split("\n").map(l => files + l.split("  ")[1]);
const python = await loadPyodide(); lap("python");
await python.loadPackage([...wheels, files + readdirSync(files).find(f => f.startsWith("narry-"))], { messageCallback() {}, checkIntegrity: false }); lap("packages");
python.runPython(readFileSync(here + "/guess.py", "utf8")); lap("imports");
python.globals.set("text", readFileSync(here + "/drawings.txt", "utf8"));
python.runPython("X, y = read(text)"); lap("read");
python.runPython("model = learn(X, y)"); lap("learn");
python.runPython("import numpy as np\nA, b = np.asarray(X).copy(), np.asarray(y).copy()"); lap("copy");
python.runPython("learn(A, b)"); lap("learnFromNumPy");
python.globals.set("drawing", JSON.stringify(JSON.parse(readFileSync(here + "/examples.json", "utf8")).three.strokes));
python.runPython("answer(drawing)"); lap("firstAnswer");
python.runPython("for _ in range(20): answer(drawing)"); lap("twentyAnswers");
laps.megabytesOfMemory = python._module.HEAPU8.length / 1e6;
for (const k in laps) laps[k] = Math.round(laps[k]);
writeFileSync(here + "/speed.json", JSON.stringify(laps) + "\n");
console.log(laps);
