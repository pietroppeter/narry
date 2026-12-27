#!/bin/sh
# How long Golly's HashLife takes, on Ubuntu, for Paul Rendell's Turing machine (100 steps of 11,040 generations) and for one instruction
# of Nicolas Loizeau's computer (2,003,880 generations, as its document says). Both patterns are fetched, not kept here.
#   sh docs/devlog/data/the_game_of_life_on_a_gpu/golly.sh > golly.txt
# Prints: what | seconds | cells alive after it.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
work=$(mktemp -d)
cd "$work"
curl -sSfL --retry 3 -o golly.deb http://archive.ubuntu.com/ubuntu/pool/universe/g/golly/golly_3.3-1.1build3_amd64.deb
dpkg-deb -x golly.deb .
git clone -q --depth 1 https://github.com/nicolasloizeau/gol-computer computer
python3 -I "$here/plain.py" computer/computer.mc computer.mc
timed() {  # what, way, generations, file
  from=$(date +%s%N)
  alive=$(usr/bin/bgolly -a "$2" -M 9000 -m "$3" "$4" | tail -1 | sed 's/.*: //')
  echo "$1 | $(( ($(date +%s%N) - from) / 1000000 )) | $alive"
}
echo "# milliseconds, one core of $(grep -m1 'model name' /proc/cpuinfo | sed 's/.*: //')"
machine=usr/share/golly/Patterns/Life/Signal-Circuitry/Turing-Machine-3-state.rle
timed "Turing machine, 1 step, HashLife" HashLife 11040 $machine
timed "Turing machine, 1 step, QuickLife" QuickLife 11040 $machine
timed "Turing machine, 100 steps, HashLife" HashLife 1104000 $machine
timed "the computer, 1 instruction, HashLife" HashLife 2003880 computer.mc
rm -rf "$work"
