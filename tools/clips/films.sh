#!/bin/bash
# Makes the short films of the home page's band, docs/assets/band/*.mp4: films three figures of the built pages (film.js) and writes
# an MP4 for each. Needs the pages built, Playwright with Chromium, and ffmpeg. About a minute.
#   bash tools/clips/films.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
O=$root/docs/assets/band; W=$(mktemp -d); cd "$W"
for k in town life roots; do node "$here/film.js" $k "$W"; done
e(){ k=$1;fps=$2;vf=$3; ffmpeg -v error -y -framerate $fps -i $k/%04d.jpg -vf "$vf,format=yuv420p" -an -c:v libx264 -preset slow -crf $4 -movflags +faststart "$O"/$k.mp4; }
e town 24 "scale=480:360:force_original_aspect_ratio=increase,crop=480:360,split[a][b];[b]reverse[r];[a][r]concat" 28 &
e life 12 "scale=480:-2,crop=480:360:0:0" 26 &
e roots 24 "scale=480:360:force_original_aspect_ratio=decrease,pad=480:360:(ow-iw)/2:(oh-ih)/2:color=0xfbfbf9" 26 &
wait
