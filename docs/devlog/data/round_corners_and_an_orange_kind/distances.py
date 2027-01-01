# How far apart the colours of the kinds of post are, in light and in dark: python3 distances.py > colours.json
# The colours are those of docs/theme.nim on 1 January 2027, with tooling in green, as it was that morning. A distance is measured in OKLab, a space of colours made so that
# equal distances look about equally large to an eye: 0 is the same colour, 1 is from black to white.
import json, math

KINDS = {
    "light": {"research": "#0E6E9E", "plan": "#777777", "build": "#8E3A93", "tooling": "#2F8A57", "prose": "#EE82B2", "side": "#D9A91E"},
    "dark": {"research": "#6FC3EC", "plan": "#808080", "build": "#D68BE0", "tooling": "#7FCF9B", "prose": "#FF86B8", "side": "#EBC44E"},
}  # performance is mixed below, from build and side; release is the colour of the text, with a gold tile, and is left out; plan's grey is a close guess
CANDIDATES = {
    "orange": {"light": "#E8590C", "dark": "#FF7733"}, "teal": {"light": "#12A5A0", "dark": "#2FD0C8"},
    "indigo": {"light": "#6558E8", "dark": "#8C83FF"}, "red": {"light": "#C4202B", "dark": "#FF5A4F"},
}
GROUND = {"light": "#FFFFFF", "dark": "#25262D"}  # what the squares lie on
TEAL = {"light": "#00A3AC", "dark": "#45E6D6"}  # what tooling was for an afternoon
LIME = {"light": "#86A800", "dark": "#A8D930"}  # what tooling is since that evening
TEXT = {"light": "#1F2024", "dark": "#ECEAE4"}


def linear(h):
    c = [int(h[i:i + 2], 16) / 255 for i in (1, 3, 5)]
    return [x / 12.92 if x <= 0.04045 else ((x + 0.055) / 1.055) ** 2.4 for x in c]


def lab(h):
    r, g, b = linear(h)
    l = (0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * b) ** (1 / 3)
    m = (0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * b) ** (1 / 3)
    s = (0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * b) ** (1 / 3)
    return (0.2104542553 * l + 0.793617785 * m - 0.0040720468 * s,
            1.9779984951 * l - 2.428592205 * m + 0.4505937099 * s,
            0.0259040371 * l + 0.7827717662 * m - 0.808675766 * s)


def hexa(c):
    L, a, b = c
    l, m, s = (L + 0.3963377774 * a + 0.2158037573 * b) ** 3, (L - 0.1055613458 * a - 0.0638541728 * b) ** 3, (L - 0.0894841775 * a - 1.291485548 * b) ** 3
    rgb = (4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s, -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s,
           -0.0041960863 * l - 0.7034186147 * m + 1.707614701 * s)
    return "#" + "".join("%02X" % round(255 * (12.92 * x if x <= 0.0031308 else 1.055 * x ** (1 / 2.4) - 0.055)) for x in (min(1, max(0, x)) for x in rgb))


def unseen_green(h):
    """The colour as somebody sees it whose eyes lack the cones for green (deuteranopia), by the matrix of Machado, Oliveira and Fernandes (2009)."""
    c = linear(h)
    rows = ((0.367322, 0.860646, -0.227968), (0.280085, 0.672501, 0.047413), (-0.011820, 0.042940, 0.968881))
    seen = [min(1, max(0, sum(m * x for m, x in zip(r, c)))) for r in rows]
    return "#" + "".join("%02X" % round(255 * (12.92 * x if x <= 0.0031308 else 1.055 * x ** (1 / 2.4) - 0.055)) for x in seen)


out = {"about": "The colours of the kinds of post on 1 January 2027, the four tried for the kind look, and for each of the four the nearest kind; then green, teal and lime for tooling, with the nearest kind for most eyes and for eyes that lack the cones for green. Written by distances.py."}
for mode, kinds in KINDS.items():
    kinds["performance"] = hexa([0.45 * x + 0.55 * y for x, y in zip(lab(kinds["build"]), lab(kinds["side"]))])
    near = {}
    for name, both in CANDIDATES.items():
        d, kind = min((math.dist(lab(both[mode]), lab(h)), k) for k, h in kinds.items())
        d2 = min(math.dist(lab(unseen_green(both[mode])), lab(unseen_green(h))) for h in kinds.values())
        near[name] = {"distance without green": round(d2, 4), "colour": both[mode], "nearest": kind, "distance": round(d, 4)}
    others = {k: h for k, h in kinds.items() if k != "tooling"} | {"look": CANDIDATES["orange"][mode]}
    tools = {}
    for name, h in (("green", kinds["tooling"]), ("teal", TEAL[mode]), ("lime", LIME[mode])):
        d, kind = min((math.dist(lab(h), lab(o)), k) for k, o in others.items())
        d2, kind2 = min((math.dist(lab(unseen_green(h)), lab(unseen_green(o))), k) for k, o in others.items())
        tools[name] = {"colour": h, "nearest": kind, "distance": round(d, 4), "nearest without green": kind2, "distance without green": round(d2, 4)}
    out[mode] = {"ground": GROUND[mode], "text": TEXT[mode], "kinds": kinds, "tried": near, "tools": tools}
print(json.dumps(out, indent=1))
