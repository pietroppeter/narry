# Rewrites a pattern that Golly saved for a rule with several states (.mc) for the ordinary game of life: python3 plain.py IN.mc OUT.mc
# Golly 3.3 reads only the second with its fast ways. The smallest squares are 2 by 2 cells in the first and 8 by 8 in the second.
import sys

nodes = [None]
for line in open(sys.argv[1]):
    if line[0] not in "[#\n":
        nodes.append(line.strip() if line[0] in ".*$" else tuple(map(int, line.split())))

def cells(i, level):
    if i == 0:
        return [[0] * (1 << level) for _ in range(1 << level)]
    n = nodes[i]
    if n[0] == 1:
        return [[n[1], n[2]], [n[3], n[4]]]
    a, b, c, d = (cells(k, level - 1) for k in n[1:])
    return [x + y for x, y in zip(a, b)] + [x + y for x, y in zip(c, d)]

out, place = ["[M2] (golly 2.7)", "#R B3/S23"], [0] * len(nodes)
for i, n in enumerate(nodes):
    if n is None or (not isinstance(n, str) and n[0] < 3):
        continue
    if isinstance(n, str):
        out.append(n)
    elif n[0] == 3:
        out.append("".join("".join(".*"[x] for x in row) + "$" for row in cells(i, 3)))
    else:
        out.append(" ".join(map(str, [n[0]] + [place[k] for k in n[1:]])))
    place[i] = len(out) - 2
open(sys.argv[2], "w").write("\n".join(out) + "\n")
