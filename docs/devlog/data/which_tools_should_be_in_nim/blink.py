"""How much a film of the home page's band blinks: python3 tools/clips/blink.py FILM.mp4 ...

After WCAG 2.3.1 (https://www.w3.org/WAI/WCAG22/Understanding/three-flashes-or-below-threshold.html): a flash is a change of
relative luminance of 0.1 or more and one back, where the darker of the two is below 0.8. It is dangerous above three in a second.
For each film: `share`, the largest part of the picture that flashes more than three times in one second; `flicker`, how much
an average pixel changes in a second, back and forth included. `limit` is for the first; the second finds what is only restless."""
import subprocess, sys
import numpy as np

side = 105            # a film has 420 pixels; four become one
limit = 0.10          # the part of a film that may; the rule allows a quarter of the middle of the view, and more films play at once


def frames(film):
    rate = subprocess.run(["ffprobe", "-v", "error", "-select_streams", "v", "-show_entries", "stream=r_frame_rate", "-of", "csv=p=0", film],
                          capture_output=True, text=True, check=True).stdout.strip().rstrip(",")
    top, bottom = rate.split("/")
    raw = subprocess.run(["ffmpeg", "-v", "error", "-i", film, "-vf", f"scale={side}:{side}:flags=area", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"],
                         capture_output=True, check=True).stdout
    rgb = np.frombuffer(raw, np.uint8).reshape(-1, side, side, 3) / 255.0
    line = np.where(rgb <= 0.04045, rgb / 12.92, ((rgb + 0.055) / 1.055) ** 2.4)
    return line @ [0.2126, 0.7152, 0.0722], int(top) / int(bottom)


def turns(light):
    """For each picture and pixel, whether a change of 0.1 from the last turning point ends there, the other way from the change before."""
    out = np.zeros(light.shape, bool)
    low, high, way = light[0].copy(), light[0].copy(), np.zeros(light[0].shape, int)
    for i in range(1, len(light)):
        now = light[i]
        low, high = np.minimum(low, now), np.maximum(high, now)
        up = (way <= 0) & (now - low >= 0.1) & (low < 0.8)
        down = (way >= 0) & (high - now >= 0.1) & (now < 0.8) & ~up
        out[i] = up | down
        high, low = np.where(up, now, high), np.where(down, now, low)       # the next change is counted from the far end of this one
        way = np.where(up, 1, np.where(down, -1, way))
    return out


def measure(film):
    light, rate = frames(film)
    changes = turns(light)
    second = max(1, round(rate))
    share = 0.0
    for i in range(0, max(1, len(changes) - second + 1)):
        share = max(share, float((changes[i:i + second].sum(0) >= 7).mean()))   # more than three pairs
    flicker = float(np.abs(np.diff(light, axis=0)).mean() * rate)
    return share, flicker, rate, len(light) / rate


if __name__ == "__main__":
    # the rule against itself: a picture that goes from dark to light and back four times a second blinks, one that does it twice does not
    beats = lambda times: 0.4 + 0.3 * np.sin(2 * np.pi * times * np.arange(60) / 30).reshape(-1, 1, 1)
    assert turns(beats(4))[:30].sum(0).max() >= 7 and turns(beats(2))[:30].sum(0).max() < 7
    bad = []
    for film in sys.argv[1:]:
        share, flicker, rate, long = measure(film)
        if share > limit: bad.append(film)
        print(f"{film.split('/')[-1]:16} blinks {100 * share:5.1f}%  flicker {flicker:5.2f}  {rate:g} a second, {long:.1f} s{'  TOO MUCH' if share > limit else ''}")
    sys.exit("ERROR these blink: " + " ".join(bad) if bad else 0)
