# Weighs the films and the pictures of the band, and writes weights.json: python3 weigh.py, from the root of the repository.
import json, os, re, subprocess
band = "docs/assets/band/"
tiles = re.findall(r'Tile\(name: "(\w+)", title: "([^"]*)".*?(moves: true)?,\n', open("docs/index.nim").read())
films = []
for name, title, moves in tiles:
    if moves:
        seconds = float(subprocess.check_output(["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0", band + name + ".mp4"]))
        films.append({"name": name, "title": title, "kB": round(os.path.getsize(band + name + ".mp4") / 1000, 1), "seconds": round(seconds, 1)})
json.dump({"about": "The films of the band on 29 December 2026, written by weigh.py", "squares": len(tiles),
           "pictures_kB": round(sum(os.path.getsize(band + t[0] + ".webp") for t in tiles) / 1000, 1), "films": films},
          open("docs/devlog/data/a_square_for_every_side_quest/weights.json", "w"), indent=1, ensure_ascii=False)
