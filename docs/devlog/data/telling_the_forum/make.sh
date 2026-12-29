#!/bin/bash
# Makes the pictures and the GIFs of the post: films them (page.js, atlas.js, snowman.js) into a folder and joins the frames.
# Needs Playwright with Chromium, and ffmpeg. A quarter of an hour, nearly all for the last two, which wait for a GPU that is not there.
#   bash docs/devlog/data/telling_the_forum/make.sh FOLDER [join]     join: the frames are there already
set -eu
here=$(cd "$(dirname "$0")" && pwd); W=$1; mkdir -p "$W"/{shots,flake,built,atlas,snowman}
if [ "${2:-}" != join ]; then
  for k in shots flake built; do node "$here/page.js" "$W/$k" $k & done; wait
  node "$here/atlas.js" "$W/atlas"
  node "$here/snowman.js" "$W/snowman"
fi
# a GIF has 256 colours: they are chosen for the whole film, and only what changes is written in each frame
gif() { ffmpeg -v error -y -framerate $2 -i "$W/$1/%04d.$3" -vf "$4,split[a][b];[a]palettegen=max_colors=$5:stats_mode=full[p];[b][p]paletteuse=dither=$6:diff_mode=rectangle" -loop 0 "$here/$1.gif"; }
gif flake 14 png "tpad=stop_mode=clone:stop_duration=2" 96 none &
gif built 12 png "tpad=stop_mode=clone:stop_duration=3" 64 none &
gif atlas 15 png "scale=360:-1:flags=lanczos,tpad=stop_mode=clone:stop_duration=2" 128 none &
gif snowman 12 png "null" 160 bayer:bayer_scale=5 &
wait
for k in home-top home-long; do cp "$W/shots/$k.png" "$here/"; done
# the top of the page and its contents beside each other, in one picture
ffmpeg -v error -y -i "$W/shots/home-top.png" -i "$W/shots/home-contents.png" -filter_complex "[1]pad=iw:max(ih\,1488):0:0:color=0xf3f2ee[r];[0]pad=iw:max(ih\,1488):0:0:color=0xf3f2ee[l];[l][r]hstack" -frames:v 1 "$here/home-side-by-side.png"
ls -l "$here"/*.gif "$here"/*.png
