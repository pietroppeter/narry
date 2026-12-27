// Runs a Python program in Pyodide under Node, with the wheels it needs: npm install pyodide@314.0.8, then
//   node run.mjs speed.py numpy-....whl narry-....whl
// The wheels for Pyodide of NumPy, SciPy and scikit-learn are in the file of its release on GitHub, pyodide-314.0.8.tar.bz2.
import { loadPyodide } from "pyodide";
import { readFileSync } from "node:fs";
const [, , program, ...wheels] = process.argv;
const python = await loadPyodide();
await python.loadPackage(wheels, { messageCallback() {}, checkIntegrity: false });
await python.runPythonAsync(readFileSync(program, "utf8"));
