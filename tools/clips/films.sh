#!/bin/bash
# Makes the short films of the home page's band, docs/assets/band/*.mp4, and the picture each starts from (*.webp) where the film has one of its own.
# Three are figures of the built pages, filmed by film.js: they need the pages built, and take about a minute.
# `valley`, the snowman, is painted by snowman.js, without a page: about ten minutes on four cores, so it is made only when named.
# Needs Playwright with Chromium, and ffmpeg with WebP. How they were chosen is on the page docs/hero.nim.
#   bash tools/clips/films.sh                 town, life and roots
#   bash tools/clips/films.sh valley [FOLDER]    FOLDER keeps the pictures, and those already there are not painted again
set -eu
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
O=$root/docs/assets/band
write(){ ffmpeg -v error -y -framerate "$2" -i "$1/%04d.$5" -vf "$3,format=yuv420p" -an -c:v libx264 -preset slow -crf "$4" -movflags +faststart "$O/$(basename "$1").mp4"; }
still(){ ffmpeg -v error -y -i "$O/$1.mp4" -frames:v 1 -vf "crop=ih:ih,scale=360:360:flags=lanczos" -c:v libwebp -quality 74 "$O/$1.webp"; }

if [ "${1:-}" = valley ]; then
  W=${2:-$(mktemp -d)}/valley
  node "$here/snowman.js" "$W" 600 400 48 4
  # a square that slides from the sun's side to the cabin's; there and back; and it starts at noon, picture 23 of 48
  square="crop=ih:ih:'iw*(0.07+0.21*min(1,n/24))':0"
  back="split[a][b];[b]reverse,trim=start_frame=1:end_frame=47,setpts=N/14/TB[r];[a][r]concat"
  noon="split[c][d];[c]trim=start_frame=23,setpts=PTS-STARTPTS[e];[d]trim=end_frame=23,setpts=PTS-STARTPTS[f];[e][f]concat"
  write "$W" 14 "$square,$back,$noon,scale=480:480:flags=lanczos" 25 png
  still valley
  exit
fi

W=$(mktemp -d)
for k in town life roots; do node "$here/film.js" $k "$W"; done
write "$W/town" 15 "scale=-2:420,crop=420:420" 31 jpg &
write "$W/life" 12 "scale=480:-2,crop=480:360:0:0" 26 jpg &
write "$W/roots" 24 "scale=480:360:force_original_aspect_ratio=decrease,pad=480:360:(ow-iw)/2:(oh-ih)/2:color=0xfbfbf9" 26 jpg &
wait
still town
