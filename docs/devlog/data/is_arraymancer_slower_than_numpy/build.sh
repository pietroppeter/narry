#!/bin/sh
# Builds what ways.py and claims_of_then.py time, into build/am/ (not committed): sh docs/devlog/data/is_arraymancer_slower_than_numpy/build.sh
# It needs OpenBLAS and LAPACK (apt install libopenblas-dev liblapack-dev), uv, and four minutes. `bridge` is the backend of narry 0.3.0,
# built from its tag; `mended` is the one of this checkout.
cd "$(dirname "$0")/../../../.."
here=docs/devlog/data/is_arraymancer_slower_than_numpy
alone="sh tools/arraymancer.sh c --hints:off --warnings:off -d:danger -d:blas=openblas -d:lapack=lapack"
build() {
  name=$1; shift
  for file in native claims; do $alone "$@" --nimcache:build/am/${name}_${file}_c -o:build/am/${name}_$file $here/$file.nim; done
}
build plain & build cores -d:openmp & wait
build native -d:native & build fast -d:native --passC:-ffast-math & build threads -d:native --passC:-ffast-math -d:openmp & wait
ours="--hints:off --warnings:off -d:danger tools/bench/programs.nim"
nim c -o:build/am/narry --nimcache:build/am/narry_c $ours &
sh tools/arraymancer.sh c -d:onArraymancer -o:build/am/mended --nimcache:build/am/mended_c $ours &
sh tools/arraymancer.sh c -d:onArraymancer -d:openmp -o:build/am/mended_threads --nimcache:build/am/mended_threads_c $ours &
sh tools/arraymancer.sh c -d:onArraymancer -d:avx512 -o:build/am/mended_wide --nimcache:build/am/mended_wide_c $ours & wait
if [ ! -d build/am/before ]; then mkdir -p build/am/before && git archive v0.3.0 | tar -x -C build/am/before; fi
(cd build/am/before && for flag in "" -d:openmp; do
  sh tools/arraymancer.sh c --skipParentCfg:on -d:onArraymancer $flag -o:../bridge${flag#-d:} --nimcache:../bridge${flag#-d:}_c $ours; done)
[ -d build/am/py ] || { uv venv -q -p 3.12 build/am/py && uv pip install -q -p build/am/py numpy==2.5.5 scipy scikit-learn; }
for version in 1.17.3:3.8 1.19.5:3.8 1.21.6:3.9 1.22.4:3.9 1.25.2:3.11 2.0.2:3.11; do
  dir=build/am/np${version%:*}
  [ -d "$dir" ] || { uv venv -q -p ${version#*:} "$dir" && uv pip install -q -p "$dir" numpy==${version%:*}; }
done
