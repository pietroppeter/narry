#!/bin/bash
# Makes the short films of the home page, docs/assets/hero/: films each figure (film.js, on the built pages) or draws it (valley.nim),
# then writes an MP4 and a still for each. Needs the pages built, Playwright with Chromium, and ffmpeg. About three minutes.
#   bash tools/clips/films.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
O=$root/docs/assets/hero; W=$(mktemp -d); mkdir -p "$O" "$W/valley"; cd "$W"
nim c -d:release --hints:off --warnings:off -o:"$W/draw" "$here/valley.nim"
for k in 0 1 2 3; do ./draw valley 108 $k 4 & done; wait
for k in globe town life drums roots grow; do node "$here/film.js" $k "$W"; done      # one at a time: the crystal is filmed in real time
e(){ k=$1;fps=$2;vf=$3; ffmpeg -v error -y -framerate $fps -i $k/%04d.${5:-jpg} -vf "$vf,format=yuv420p" -an -c:v libx264 -preset slow -crf ${4:-27} -movflags +faststart "$O"/$k.mp4; }
# the crystal: the same picture twice is one frame
mkdir crystal; n=0; p=; for f in grow/*.jpg; do m=$(md5sum <$f); [ "$m" = "$p" ] || { cp $f crystal/$(printf %04d $n).jpg; n=$((n+1)); }; p=$m; done;
e globe 24 "scale=640:-2,crop=640:584:0:46" 30 &
e crystal 12 "scale=480:360:force_original_aspect_ratio=increase,crop=480:360,tpad=stop_mode=clone:stop_duration=2.5" 28 &
wait
e town 24 "scale=480:360:force_original_aspect_ratio=increase,crop=480:360,split[a][b];[b]reverse[r];[a][r]concat" 28 &
e life 12 "scale=480:-2,crop=480:360:0:0" 26 & wait
e drums 20 "scale=480:360:force_original_aspect_ratio=decrease,pad=480:360:(ow-iw)/2:(oh-ih)/2:color=0xfbfbf9" 26 & e roots 24 "scale=480:360:force_original_aspect_ratio=decrease,pad=480:360:(ow-iw)/2:(oh-ih)/2:color=0xfbfbf9" 26 &
e valley 12 "scale=480:360:flags=lanczos" 28 ppm & wait
for k in globe:1.2 crystal:3 town:3 life:6 drums:1 roots:5 valley:0.7; do n=${k%:*}; ffmpeg -v error -y -ss ${k#*:} -i "$O"/$n.mp4 -frames:v 1 -q:v 5 "$O"/$n.jpg || echo no $n; done
