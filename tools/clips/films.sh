#!/bin/bash
# Makes the short films of the home page's band, band/*.mp4 of narry-media, and the pictures under them, docs/assets/band/*.webp: figures of the built pages, filmed by film.js, which reads what to do with
# each from films.js. It needs every page built (nim r docs/all.nim). All of them take about seven minutes on four cores.
# `valley`, the snowman, is painted by snowman.js, without a page: about ten minutes, so it is made only when named.
# Needs Playwright with Chromium, and ffmpeg with WebP. How they were chosen is on the page docs/hero.nim.
#   bash tools/clips/films.sh [NAME ...]         all the films of films.js, or those named
#   bash tools/clips/films.sh valley [FOLDER]    FOLDER keeps the pictures, and those already there are not painted again
# MEDIA=FOLDER is a checkout of narry-media, ../narry-media when it is not given: push the films there, then nim r tools/media.nim (decision 0135).
# FILMED=FOLDER takes the frames that are already in FOLDER/NAME/, and films nothing.
set -eu
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
O=$root/docs/assets/band; F=${MEDIA:-$root/../narry-media}/band; [ -d "$F" ] || { echo "no checkout of narry-media: git clone https://github.com/pietroppeter/narry-media, or MEDIA=FOLDER"; exit 1; }
write(){ ffmpeg -v error -y -threads 1 -framerate "$2" -i "$1/%04d.$5" -vf "$3,format=yuv420p" -an -c:v libx264 -preset slow -crf "$4" -movflags +faststart "$F/$(basename "$1").mp4"; }
last(){ ffmpeg -v error -y -sseof -0.3 -i "$F/$1.mp4" -update 1 -vf "scale=360:360:flags=lanczos" -c:v libwebp -quality 74 "$O/$1.webp"; }
still(){ ffmpeg -v error -y -i "$F/$1.mp4" -frames:v 1 -vf "crop=ih:ih,scale=360:360:flags=lanczos" -c:v libwebp -quality 74 "$O/$1.webp"; }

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

W=${FILMED:-$(mktemp -d)}
list=$(node "$here/film.js" --list)
names=${*:-$(cut -d' ' -f1 <<< "$list")}
[ -n "${FILMED:-}" ] || node "$here/film.js" "$root/docs" "$W" $names
for k in $names; do
  # a film heavier than 200 kB is made again, a little rougher
  # one with few pictures a second gets others in between, mixed from its neighbours
  ( fps=$(sed -n "s/^$k //p" <<< "$list"); slow=; [ "$fps" -ge 6 ] || slow="framerate=fps=15:interp_start=0:interp_end=255:scene=100,"
    for rough in 27 30 33 36; do
      write "$W/$k" "$fps" "${slow}scale=420:420:flags=lanczos" $rough jpg
      [ "$(wc -c < "$F/$k.mp4")" -gt 200000 ] || break
    done ) &
  [ "$(jobs -r | wc -l)" -lt 4 ] || wait -n
done
wait
# the picture under a film is its last moment, so that nothing jumps when it ends: only these have a picture of their own
for k in $names; do case $k in life|roots|globe|missing|julia) ;; town) still town ;; *) last "$k" ;; esac; done
# a film may not blink: a big part of it that goes from dark to light and back more than three times in a second
python3 "$here/blink.py" $(for k in $names; do echo "$F/$k.mp4"; done)
