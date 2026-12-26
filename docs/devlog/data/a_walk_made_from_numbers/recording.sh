#!/bin/sh
# Fetches the walk of silentseason from Freesound (its preview, MP3; CC0), turns it into 24,000 samples a second for study.nim, and cuts the
# ten seconds the page plays (8 bits a sample), from the second that study.nim chose.
#   sh docs/devlog/data/a_walk_made_from_numbers/recording.sh FOLDER [SECOND]      (needs curl and ffmpeg)
set -eu
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$1" && cd "$1"
[ -f walk.mp3 ] || curl -sSfL -o walk.mp3 https://cdn.freesound.org/previews/410/410236_1575560-hq.mp3
ffmpeg -v error -y -i walk.mp3 -ac 1 -ar 24000 -f f32le walk.f32
[ $# -lt 2 ] || ffmpeg -v error -y -ss "$2" -t 10 -i walk.mp3 -ac 1 -ar 24000 -c:a pcm_mulaw "$here/real.wav"
