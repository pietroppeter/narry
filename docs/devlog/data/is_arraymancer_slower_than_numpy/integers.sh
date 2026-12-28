#!/bin/sh
# Builds integers.nim, on one thread and on several: sh .../integers.sh. The product of two tables of int64 does not compile in Arraymancer
# 0.7.33 with Nim 2.4, so this makes a copy of it in build/am/patched and changes two lines there, neither of which computes anything:
# the hook that gives back the memory of the tiles (a few megabytes stay behind after each product), and an assertion.
cd "$(dirname "$0")/../../../.."
from=deps/arraymancer
lib=build/am/patched/arraymancer/laser
rm -rf build/am/patched
mkdir -p build/am
cp -r $from/Arraymancer/src build/am/patched
sed -i 's/new result, deallocTiles\[T\]/new result/' $lib/primitives/matrix_multiplication/gemm_tiling.nim
sed -i 's/static: assert T is KnownSupportsCopyMem/discard/' $lib/private/memory.nim
for threads in "" -d:openmp; do
  nim c --hints:off --warnings:off --path:build/am/patched --path:$from/nimblas --path:$from/nimlapack --path:src -d:danger -d:avx512 $threads \
    --gemm_ukernel_sse.always:-msse --gemm_ukernel_sse2.always:-msse2 --gemm_ukernel_sse4_1.always:-msse4.1 --gemm_ukernel_avx.always:-mavx \
    "--gemm_ukernel_avx_fma.always:-mavx -mfma" --gemm_ukernel_avx2.always:-mavx2 "--gemm_ukernel_avx512.always:-mavx512f -mavx512dq" \
    --nimcache:build/am/integers${threads#-d:}_c -o:build/am/integers${threads#-d:} docs/devlog/data/is_arraymancer_slower_than_numpy/integers.nim &
done
wait
