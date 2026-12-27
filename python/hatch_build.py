"""Compiles narry with its C interface (library/capi.nim) and puts the library in the wheel."""
import os
import platform
import shutil
import subprocess
import sys
import sysconfig
from pathlib import Path

from hatchling.builders.hooks.plugin.interface import BuildHookInterface

PAGE = os.environ.get("PYODIDE") == "1"      # Pyodide, the Python of a web page (PyScript stands on it)
LIBRARY = {"darwin": "libnarry.dylib", "win32": "narry.dll"}.get("page" if PAGE else sys.platform, "libnarry.so")


class NimLibrary(BuildHookInterface):
    def initialize(self, version, build_data):
        here = Path(self.root)
        repo = here.parent
        path = os.pathsep.join([os.environ["PATH"], str(Path(os.environ.get("NIM_HOME", Path.home() / ".local/nim"), "bin"))])
        nim = shutil.which("nim", path=path)
        if not nim or not (repo / "src/narry.nim").exists():
            raise RuntimeError("narry's Python package compiles from its repository, with Nim 2.4: run `sh tools/setup.sh` there first")
        env = {**os.environ, "PATH": path}
        tag, more = sysconfig.get_platform().replace("-", "_").replace(".", "_"), []
        if PAGE:  # Emscripten compiles, and a page has one thread
            tag = f"pyemscripten_{os.environ['PYODIDE_ABI_VERSION']}_wasm32"
            more = ["--os:linux", "--cpu:wasm32", "--cc:clang", "--clang.exe:emcc", "--clang.linkerexe:emcc", "--threads:off",
                    "--passC:-fPIC -msimd128", "--passL:-sSIDE_MODULE=2"]
        elif sys.platform == "darwin":
            env["MACOSX_DEPLOYMENT_TARGET"] = "11.0"
            tag = f"macosx_11_0_{platform.machine()}"
        elif sys.platform == "win32":
            more = ["--passL:-static"]  # else it looks for the C compiler's own libraries, and Python says only that it cannot load it
        # arc and malloc: Python calls from threads that Nim did not start; and Ctrl-C stays Python's
        subprocess.run([nim, "c", "--app:lib", "-d:release", "-d:strip", "--mm:arc", "--threads:on", "-d:useMalloc", "-d:noSignalHandler",
                        "--hints:off", "--warnings:off", *more, f"--path:{repo / 'src'}", f"--nimcache:{repo / 'build/python-nimcache'}",
                        f"-o:{here / 'src/narry' / LIBRARY}", str(here / "library/capi.nim")], cwd=repo, env=env, check=True)
        build_data["artifacts"].append(f"src/narry/{LIBRARY}")
        build_data["pure_python"] = False
        build_data["tag"] = f"py3-none-{tag}"  # ctypes: any Python 3, one system
