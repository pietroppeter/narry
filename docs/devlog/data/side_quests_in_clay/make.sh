#!/bin/bash
# Makes the film: each shot of scenes/ with `nim js`, then claymation's own command line, then the music, then one MP4.
#   NARRY=<narry checkout> CLAYMATION=<claymation checkout, npm install done in skills/claymation> bash make.sh
# Needs Nim 2.4, Node 22 and ffmpeg. The shots render at the same time: under a minute on an M3 Pro.
set -eu
cd "$(dirname "$0")"; here=$PWD; mkdir -p out
shots="a_waiting b_crystal c_life d_snowman e_home"
for s in $shots; do
  ( nim js --hints:off --warnings:off -d:release --path:"$NARRY/src" -o:out/$s.mjs scenes/$s.nim
    cd "$CLAYMATION/skills/claymation" && node scripts/render.mjs "$here/out/$s.mjs" --mp4 --out "$here/out/$s" ) &
done
for job in $(jobs -p); do wait "$job"; done
nim r --hints:off -d:release music.nim out/side_quests.wav
for s in $shots; do echo "file '$here/out/$s.mp4'"; done > out/shots.txt
ffmpeg -y -v error -f concat -safe 0 -i out/shots.txt -i out/side_quests.wav -c:v libx264 -crf 25 -preset slow -pix_fmt yuv420p \
  -vf scale=1280:720 -af volume=3dB,alimiter=limit=0.8:level=false -ar 44100 -c:a aac -b:a 160k -shortest -movflags +faststart side_quests.mp4
ffmpeg -y -v error -ss 25.5 -i side_quests.mp4 -frames:v 1 -q:v 3 side_quests.jpg
