#!/bin/bash
# Makes the film: bash make.sh verify | still f600 | render
#   MOUNTAIN=First (or Hills, Domes, Slope, Peaks, Giant, Needles, Monviso) NARRY=<narry checkout> BLOODSHOT=<Bloodshot checkout, setup done, src/package.blood linking nimfilm> LIB=<folder of libnimfilm.a> BLOOD_CC=<clang 16 or later>
# Needs Nim 2.4 and, on a Mac, no FFmpeg for Bloodshot itself; ffmpeg only makes the small MP4 and the poster.
set -eu
cd "$(dirname "$0")"; here=$PWD; mkdir -p out
nim c --app:staticlib --noMain --mm:arc -d:release -d:Mountain="${MOUNTAIN:-First}" --hints:off --warnings:off --path:"$NARRY/src" --path:"$NARRY/docs/devlog/data" --nimcache:out/cache -o:"$LIB/libnimfilm.a" tiles.nim
cp nimfilm.blood "$BLOODSHOT/src/examples/flagship/nimfilm.blood"
cd "$BLOODSHOT"
rm -f target/nimfilm
case $1 in
  verify) ./scripts/bloodshot verify nimfilm ;;
  still) ./scripts/bloodshot build nimfilm && ./target/nimfilm --stills "$here/out" --at "$2" ;;
  render)
    ./scripts/bloodshot render nimfilm "$here/out/tiles.mp4" ${2:-}
    cd "$here"
    ffmpeg -y -v error -i out/tiles.mp4 -vf scale=1280:720 -c:v libx264 -crf 23 -preset medium -pix_fmt yuv420p -c:a aac -b:a 128k -movflags +faststart tiles.mp4
    ffmpeg -y -v error -sseof -0.4 -i tiles.mp4 -frames:v 1 -q:v 3 tiles.jpg ;;
esac
