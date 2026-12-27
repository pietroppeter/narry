#!/bin/sh
# Compiles waits.nim to WebAssembly, from the repository's root:  sh waits.sh OUT.wasm
# It needs clang with its linker for WebAssembly, and WASI's C library: apt install clang lld wasi-libc libclang-rt-18-dev-wasm32
set -e
nim c --hints:off --warnings:off --skipProjCfg:on --skipParentCfg:on --path:src --path:tests/gpu -d:danger -d:narryBackends=gpu \
  --cpu:wasm32 --os:linux --cc:clang --mm:orc --threads:off --exceptions:goto \
  -d:useMalloc -d:noSignalHandler --noMain:on --stackTrace:off --lineTrace:off \
  --passC:--target=wasm32-wasi --passL:--target=wasm32-wasi --passL:-mexec-model=reactor \
  --passL:-Wl,--export=loop,--export=bell,--export=rooms,--export=NimMain,--export=malloc,--allow-undefined,--strip-all \
  --nimcache:"$1.cache" -o:"$1" docs/devlog/data/a_gpu_in_a_page/waits.nim
