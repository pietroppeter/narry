#!/bin/sh
# Computes the still pictures and writes them here as JPEG files (needs uv, for Pillow).
#   sh docs/devlog/data/a_map_of_julia_sets/pictures.sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
nim r -d:release --path:../../../../src --hints:off pictures.nim "$work"
uv run --quiet --with pillow python - "$work" <<'P'
import sys, glob, os
from PIL import Image
for f in sorted(glob.glob(sys.argv[1] + "/*.ppm")):
    name = os.path.basename(f)[:-4] + ".jpg"
    Image.open(f).save(name, quality=84, optimize=True)
    print(name, os.path.getsize(name))
P
rm -rf "$work"
