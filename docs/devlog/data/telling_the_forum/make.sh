#!/bin/bash
# Makes the pictures and the GIFs of the post: films them (page.js, atlas.js, and tools/clips/snowman.js, which the home page uses too) into a folder and joins the frames.
# Needs Playwright with Chromium, ffmpeg, and BAND, the folder with the films of the page's band (band/ of narry-media). A quarter of an hour, nearly all for the last two, which wait for a GPU that is not there.
#   bash docs/devlog/data/telling_the_forum/make.sh FOLDER [join]     join: the frames are there already
# They go in telling_the_forum/ of a checkout of narry-media: MEDIA, or ../narry-media beside this repository.
set -eu
here=$(cd "$(dirname "$0")" && pwd); out=${MEDIA:-$here/../../../../../narry-media}/telling_the_forum; W=$1; mkdir -p "$W"/{shots,flake,built,home,atlas,snowman}
if [ "${2:-}" != join ]; then
  for k in shots flake built home; do node "$here/page.js" "$W/$k" $k & done; wait
  node "$here/atlas.js" "$W/atlas"
  node "$here/../../../../tools/clips/snowman.js" "$W/snowman" 600 400 48 4
fi
# a GIF has 256 colours: they are chosen for the whole film, and only what changes is written in each frame
gif() { ffmpeg -v error -y -framerate $2 -i "$W/$1/%04d.$3" -vf "$4,split[a][b];[a]palettegen=max_colors=$5:stats_mode=full[p];[b][p]paletteuse=dither=$6:diff_mode=rectangle" -loop 0 "$out/$1.gif"; }
gif flake 14 png "tpad=stop_mode=clone:stop_duration=2" 96 none &
gif built 12 png "tpad=stop_mode=clone:stop_duration=3" 64 none &
# the ones that only the page of the post shows are MP4s: nobody clones ten megabytes of GIFs for them
mp4() { ffmpeg -v error -y -framerate $2 -i "$W/$1/%04d.png" -vf "$3,format=yuv420p" -c:v libx264 -crf $4 -preset slow -movflags +faststart "$out/$5.mp4"; ffmpeg -v error -y -i "$out/$5.mp4" -frames:v 1 -q:v 4 "$out/$5.jpg"; }
mp4 atlas 15 "tpad=stop_mode=clone:stop_duration=2" 24 atlas &
# the snowman's day: from noon to the night, back to the morning, and to noon again
( i=0; mkdir -p "$W/day"; for k in $(seq 23 47) $(seq 46 -1 1) $(seq 0 22); do cp "$W/snowman/$(printf %04d $k).png" "$W/day/$(printf %04d $i).png"; i=$((i+1)); done
  mp4 day 14 null 24 snowman ) &
# the top of the home page: its end fades into its beginning, so that it goes round without a jump. The GIF is for the forum, and has half a phone's pixels
( ffmpeg -v error -y -framerate 25 -i "$W/home/%04d.png" -filter_complex "[0]split=3[a][b][c];[a]trim=start_frame=15:end_frame=225,setpts=PTS-STARTPTS[m];[b]trim=start_frame=225:end_frame=240,setpts=PTS-STARTPTS[e];[c]trim=start_frame=0:end_frame=15,setpts=PTS-STARTPTS[s];[e][s]xfade=transition=fade:duration=0.56:offset=0[x];[m][x]concat=n=2,format=yuv420p[o]" \
    -map "[o]" -c:v libx264 -crf 24 -preset slow -movflags +faststart "$out/home.mp4"
  ffmpeg -v error -y -i "$out/home.mp4" -frames:v 1 -q:v 4 "$out/home.jpg"
  ffmpeg -v error -y -i "$out/home.mp4" -vf "fps=10,scale=360:-1:flags=lanczos,split[a][b];[a]palettegen=max_colors=224:stats_mode=diff[p];[b][p]paletteuse=dither=none:diff_mode=rectangle" -loop 0 "$out/home.gif" ) &
wait
cp "$W/home/0015.png" "$out/home-top.png"
ffmpeg -v error -y -i "$W/home/0015.png" -i "$W/shots/home-contents.png" -filter_complex "[1]crop=iw:ih-8:0:8[c];[0][c]vstack" -frames:v 1 "$out/home-long.png"
# the top of the page and its contents beside each other, in one picture
ffmpeg -v error -y -i "$out/home-top.png" -i "$W/shots/home-contents.png" -filter_complex "[1]pad=iw:max(ih\,1530):0:0:color=0xf3f2ee[r];[0]pad=iw:max(ih\,1530):0:0:color=0xf3f2ee[l];[l][r]hstack" -frames:v 1 "$out/home-side-by-side.png"
# 256 colours are enough for a picture of a page, which is then four times lighter
for k in home-top home-long home-side-by-side; do ffmpeg -v error -y -i "$out/$k.png" -vf "split[a][b];[a]palettegen=max_colors=256[p];[b][p]paletteuse=dither=sierra2_4a" "$W/$k.png"; mv "$W/$k.png" "$out/$k.png"; done
ls -l "$out"/*.gif "$out"/*.png "$out"/*.mp4
