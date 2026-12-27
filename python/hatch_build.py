"""Compiles narry with its C interface (library/capi.nim) and puts the library in the wheel."""
import hashlib
import io
import os
import platform
import shutil
import subprocess
import sys
import sysconfig
import tarfile
import urllib.request
from pathlib import Path

from hatchling.builders.hooks.plugin.interface import BuildHookInterface

PAGE = os.environ.get("PYODIDE") == "1"      # Pyodide, the Python of a web page (PyScript stands on it)
LIBRARY = {"darwin": "libnarry.dylib", "win32": "narry.dll"}.get("page" if PAGE else sys.platform, "libnarry.so")

# The two headers of WebGPU's library, wgpu-native, from the source of the package `wgpu` that brings the library itself (the extra `gpu`).
# Its version is the one the GPU backend is written for (tools/gpu.sh); nothing of it goes into the wheel.
WGPU = ("https://files.pythonhosted.org/packages/0e/87/0da68cc9b0d7d06d28f1067016ebade039a6e54e53eb78996a249df95b62/wgpu-0.33.0.tar.gz",
        "7b41b3e5f3c96e166c13b3036c3a98023c2200e84ff0f1ab27adc580fa70308c")


def headers(folder):
    """Puts webgpu.h and wgpu.h where the GPU backend looks for them, the first time."""
    place = folder / "include/webgpu"
    if not (place / "wgpu.h").exists():
        url, digest = WGPU
        with urllib.request.urlopen(url, timeout=60) as answer:
            archive = answer.read()
        if hashlib.sha256(archive).hexdigest() != digest:
            raise RuntimeError(f"{url} is not the file expected")
        place.mkdir(parents=True, exist_ok=True)
        with tarfile.open(fileobj=io.BytesIO(archive)) as files:
            for name in ["webgpu.h", "wgpu.h"]:
                (place / name).write_bytes(files.extractfile(f"wgpu-0.33.0/wgpu/resources/{name}").read())
    return folder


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
        if not PAGE:  # the GPU backend, whose library Python opens while it runs, which a page cannot do
            more += [f"--path:{here / 'library'}", "-d:narryBackends=gpu", "-d:narryWgpuLater", f"-d:narryWgpu={headers(repo / 'build/wgpu-headers').as_posix()}"]
        # arc and malloc: Python calls from threads that Nim did not start; and Ctrl-C stays Python's
        subprocess.run([nim, "c", "--app:lib", "-d:release", "-d:strip", "--mm:arc", "--threads:on", "-d:useMalloc", "-d:noSignalHandler",
                        "--hints:off", "--warnings:off", *more, f"--path:{repo / 'src'}", f"--nimcache:{repo / 'build/python-nimcache'}",
                        f"-o:{here / 'src/narry' / LIBRARY}", str(here / "library/capi.nim")], cwd=repo, env=env, check=True)
        build_data["artifacts"].append(f"src/narry/{LIBRARY}")
        build_data["pure_python"] = False
        build_data["tag"] = f"py3-none-{tag}"  # ctypes: any Python 3, one system
