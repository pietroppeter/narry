#!/bin/bash
# Makes the pictures and the GIFs of the post: films them (page.js, atlas.js, and tools/clips/snowman.js, which the home page uses too) into a folder and joins the frames.
# Needs Playwright with Chromium, ffmpeg, and BAND, the folder with the films of the page's band (docs/assets/band). A quarter of an hour, nearly all for the last two, which wait for a GPU that is not there.
#   bash docs/devlog/data/telling_the_forum/make.sh FOLDER [join]     join: the frames are there already
set -eu
here=$(cd "$(dirname "$0")" && pwd); W=$1; mkdir -p "$W"/{shots,flake,built,home,atlas,snowman}
if [ "${2:-}" != join ]; then
  for k in shots flake built home; do node "$here/page.js" "$W/$k" $k & done; wait
  node "$here/atlas.js" "$W/atlas"
  node "$here/../../../../tools/clips/snowman.js" "$W/snowman" 600 400 48 4
fi
# a GIF has 256 colours: they are chosen for the whole film, and only what changes is written in each frame
gif() { ffmpeg -v error -y -framerate $2 -i "$W/$1/%04d.$3" -vf "$4,split[a][b];[a]palettegen=max_colors=$5:stats_mode=full[p];[b][p]paletteuse=dither=$6:diff_mode=rectangle" -loop 0 "$here/$1.gif"; }
gif flake 14 png "tpad=stop_mode=clone:stop_duration=2" 96 none &
gif built 12 png "tpad=stop_mode=clone:stop_duration=3" 64 none &
gif atlas 15 png "scale=360:-1:flags=lanczos,tpad=stop_mode=clone:stop_duration=2" 128 none &
# the top of the home page: its end fades into its beginning, so that it goes round without a jump. An MP4 is sharper and five times lighter than the GIF
( ffmpeg -v error -y -framerate 25 -i "$W/home/%04d.png" -filter_complex "[0]split=3[a][b][c];[a]trim=start_frame=15:end_frame=335,setpts=PTS-STARTPTS[m];[b]trim=start_frame=335:end_frame=350,setpts=PTS-STARTPTS[e];[c]trim=start_frame=0:end_frame=15,setpts=PTS-STARTPTS[s];[e][s]xfade=transition=fade:duration=0.56:offset=0[x];[m][x]concat=n=2,format=yuv420p[o]" \
    -map "[o]" -c:v libx264 -crf 22 -preset slow -movflags +faststart "$here/home.mp4"
  ffmpeg -v error -y -i "$here/home.mp4" -vf "fps=12,scale=390:-1:flags=lanczos,split[a][b];[a]palettegen=max_colors=128:stats_mode=full[p];[b][p]paletteuse=dither=none:diff_mode=rectangle" -loop 0 "$here/home.gif" ) &
# the snowman's day: from noon to the night, back to the morning, and to noon again. Its colours are chosen for each frame, or the lit windows lose theirs
( i=0; mkdir -p "$W/day"; for k in $(seq 23 47) $(seq 46 -1 1) $(seq 0 22); do cp "$W/snowman/$(printf %04d $k).png" "$W/day/$(printf %04d $i).png"; i=$((i+1)); done
  ffmpeg -v error -y -framerate 14 -i "$W/day/%04d.png" -vf "scale=480:-1:flags=lanczos,split[a][b];[a]palettegen=max_colors=200:stats_mode=single[p];[b][p]paletteuse=new=1:dither=none" -loop 0 "$here/snowman.gif" ) &
wait
for k in home-top home-long; do cp "$W/shots/$k.png" "$here/"; done
# the top of the page and its contents beside each other, in one picture
ffmpeg -v error -y -i "$W/shots/home-top.png" -i "$W/shots/home-contents.png" -filter_complex "[1]pad=iw:max(ih\,1488):0:0:color=0xf3f2ee[r];[0]pad=iw:max(ih\,1488):0:0:color=0xf3f2ee[l];[l][r]hstack" -frames:v 1 "$here/home-side-by-side.png"
ls -l "$here"/*.gif "$here"/*.png
