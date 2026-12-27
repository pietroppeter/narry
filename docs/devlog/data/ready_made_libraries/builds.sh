#!/usr/bin/env bash
# How long a small program takes to build, from source and with the library, the first time and after a line has changed; and how large it is.
#   bash builds.sh FOLDER_WITH_LIBNARRY > builds.txt
set -eu
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../../.." && pwd); library=$(cd "$1" && pwd)/libnarry.a
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT; cd "$work"
seconds() { local from=$EPOCHREALTIME; "$@" >/dev/null 2>&1; awk "BEGIN { printf \"%.1f\", $EPOCHREALTIME - $from }"; }
echo "way build first again kilobytes"
for way in source library; do
  for build in debug release; do
    printf 'import narry\nlet x = asarray([[2.0, 1.0], [1.0, 3.0]])\necho solve(x, asarray([4.0, 7.0])), " ", sum(x ∙ x.T)\n' > small.nim
    flags="--hints:off --path:$root/src --nimcache:$work/cache-$way-$build"
    [ $build = release ] && flags="$flags -d:release"
    [ $way = library ] && flags="$flags -d:narryLibrary=$library"
    first=$(seconds nim c $flags small.nim)
    echo 'echo "one more line"' >> small.nim
    again=$(seconds nim c $flags small.nim)
    [ "$(./small | head -1)" = "[1.0, 2.0] 25.0" ]
    echo "$way $build $first $again $(($(stat -c %s small) / 1000))"
  done
done
