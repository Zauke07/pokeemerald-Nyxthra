"""Nyxthra: draws the big southern island - beach on Route 135, Route 138 (land) and Perlhafen (city).
Layouts only; maps/scripts are wired up by build_perlhafen_maps.py. Re-runnable."""
import json, struct, os, random

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
os.chdir(R)
LAY = {l["id"]: l for l in json.load(open("data/layouts/layouts.json"))["layouts"] if "id" in l}

def rbin(p): d = open(p, "rb").read(); return list(struct.unpack("<%dH" % (len(d) // 2), d))
def wbin(p, m): os.makedirs(os.path.dirname(p), exist_ok=True); open(p, "wb").write(struct.pack("<%dH" % len(m), *m))
def T(mt, elev=3, coll=0): return (elev << 12) | (coll << 10) | mt

WATER = T(368, 1)
# rock-in-water set (General)
R_ROCK, R_TOP, R_BOT, R_WL, R_WR = T(113, 0, 1), T(379, 0, 1), T(121, 0, 1), T(378, 0, 1), T(380, 0, 1)
R_TL, R_TR, R_BL, R_BR = T(370, 0, 1), T(372, 0, 1), T(386, 0, 1), T(388, 0, 1)
# sand beach 3x3 autotile (General); edges are shallow ocean water
SAND = T(292, 3)
SH = {"TL": T(283, 1), "T": T(284, 1), "TR": T(285, 1), "L": T(291, 1), "R": T(293, 1),
      "BL": T(299, 1), "B": T(300, 1), "BR": T(301, 1)}
GRASS, FLOWER, TALL, SIGN = T(1, 3), T(4, 3), T(13, 3), T(3, 3, 1)
# Mossdeep secondary: round tree 2x2, stone path
TREE = [[T(798, 3), T(799, 3)], [T(802, 3, 1), T(803, 3, 1)]]
PATH = {"TL": 707, "T": 708, "TR": 709, "L": 715, "C": 716, "R": 717, "BL": 723, "B": 724, "BR": 725}

class Canvas:
    def __init__(s, w, h, fill): s.w, s.h, s.m = w, h, [fill] * (w * h)
    def set(s, x, y, v):
        if 0 <= x < s.w and 0 <= y < s.h: s.m[y * s.w + x] = v
    def get(s, x, y): return s.m[y * s.w + x]
    def rect(s, x0, y0, w, h, v):
        for y in range(y0, y0 + h):
            for x in range(x0, x0 + w): s.set(x, y, v)
    def tree(s, x, y):
        for dy in range(2):
            for dx in range(2): s.set(x + dx, y + dy, TREE[dy][dx])
    def path(s, x0, y0, w, h):
        for y in range(y0, y0 + h):
            for x in range(x0, x0 + w):
                top, bot, left, right = y == y0, y == y0 + h - 1, x == x0, x == x0 + w - 1
                k = ("T" if top else "B" if bot else "") + ("L" if left else "R" if right else "")
                k = {"": "C", "T": "T", "B": "B", "L": "L", "R": "R"}.get(k, k)
                s.set(x, y, T(PATH[k], 3))
    def stamp(s, block, x0, y0):
        for dy, row in enumerate(block):
            for dx, v in enumerate(row):
                s.set(x0 + dx, y0 + dy, (3 << 12) | (v & 0x0FFF))   # keep metatile+collision, ground level 3
    def beach_south(s, y_sand, y_edge, x0=0, x1=None):
        x1 = s.w if x1 is None else x1
        for x in range(x0, x1):
            for y in range(y_sand, y_edge): s.set(x, y, SAND)
            s.set(x, y_edge, SH["B"])
            for y in range(y_edge + 1, s.h): s.set(x, y, WATER)

def grab(layout_id, x0, y0, w, h):
    L = LAY[layout_id]; m = rbin(L["blockdata_filepath"])
    return [[m[(y0 + y) * L["width"] + x0 + x] for x in range(w)] for y in range(h)]

PC = grab("LAYOUT_MOSSDEEP_CITY", 27, 13, 4, 4)      # door at (1,3)
MART = grab("LAYOUT_MOSSDEEP_CITY", 36, 15, 4, 4)    # door at (1,3)
HOUSE = grab("LAYOUT_MOSSDEEP_CITY", 18, 7, 4, 4)    # door at (1,3)
for blk, door in ((PC, 97), (MART, 65), (HOUSE, 673)):
    assert blk[3][1] & 0x3FF == door, (blk[3][1] & 0x3FF, door)

# ------------------------------------------------------------------ Route 135: landing beach on the island
L135 = LAY["LAYOUT_ROUTE135"]; m135 = rbin(L135["blockdata_filepath"]); W135 = L135["width"]
def s135(x, y, v): m135[y * W135 + x] = v
BEACH_Y0, BEACH_Y1 = 52, 60          # sand rows (inclusive) on Route 135, x 25..39
s135(24, 51, R_BL)
for x in range(25, 40): s135(x, 51, R_BOT)
s135(24, BEACH_Y0, SH["TL"])
for x in range(25, 40): s135(x, BEACH_Y0, SH["T"])
for y in range(BEACH_Y0 + 1, BEACH_Y1):
    s135(24, y, SH["L"])
    for x in range(25, 40): s135(x, y, SAND)
s135(24, BEACH_Y1, SH["BL"])
for x in range(25, 40): s135(x, BEACH_Y1, SH["B"])
s135(24, BEACH_Y1 + 1, R_TL)
for x in range(25, 40): s135(x, BEACH_Y1 + 1, R_TOP)
wbin(L135["blockdata_filepath"], m135)
R135_TO_138_OFFSET = 40              # Route 138 row 0 == Route 135 row 40

# ------------------------------------------------------------------ Route 138 (48x30), west -> east over the island
W, H = 48, 30
c = Canvas(W, H, GRASS)
b0, b1 = BEACH_Y0 - R135_TO_138_OFFSET, BEACH_Y1 - R135_TO_138_OFFSET    # beach rows 12..20
# west edge continues Route 135's rock above/below the beach
for y in range(0, b0 - 1):
    for x in range(0, 6): c.set(x, y, R_ROCK)
for y in range(0, b0 - 1): c.set(6, y, R_WR)
c.set(6, b0 - 1, R_BR)
for x in range(0, 6): c.set(x, b0 - 1, R_BOT)
for y in range(b1 + 2, H):
    for x in range(0, 6): c.set(x, y, R_ROCK)
    c.set(6, y, R_WR)
c.set(6, b1 + 1, R_TR)
for x in range(0, 6): c.set(x, b1 + 1, R_TOP)
for y in (b0 - 1, b1 + 1):            # little water strip between cliff and beach, like on Route 135
    pass
for x in range(0, 10):
    c.set(x, b0, SH["T"]); c.set(x, b1, SH["B"])
    for y in range(b0 + 1, b1): c.set(x, y, SAND)
c.set(10, b0, SH["TR"]); c.set(10, b1, SH["BR"])
for y in range(b0 + 1, b1): c.set(10, y, SAND)
# forest rim top and bottom
for x in range(7, W, 2):
    c.tree(x, 0); c.tree(x, 2) if x % 4 == 1 else None
    c.tree(x, H - 2); c.tree(x, H - 4) if x % 4 == 3 else None
# sandy trail from the beach to the east edge
for x in range(10, W): c.set(x, 15, SAND); c.set(x, 16, SAND)
# tall grass patches + groves
rnd = random.Random(138)
for (x0, y0, w, h) in ((13, 5, 8, 6), (27, 8, 7, 5), (14, 19, 9, 5), (33, 18, 8, 6), (40, 5, 5, 6)):
    c.rect(x0, y0, w, h, TALL)
for (x, y) in ((24, 5), (36, 4), (25, 20), (11, 22), (43, 13), (23, 12)):
    c.tree(x, y)
for _ in range(40):
    x, y = rnd.randrange(11, W), rnd.randrange(4, H - 4)
    if c.get(x, y) == GRASS: c.set(x, y, FLOWER)
EXIT_138 = (13, 18)   # rows of the east edge that stay open towards Perlhafen
for y in range(0, H):
    if not (EXIT_138[0] <= y <= EXIT_138[1]) and c.get(W - 1, y) in (GRASS, FLOWER, TALL):
        c.set(W - 1, y, T(802, 3, 1) if y % 2 else T(798, 3))
c.set(12, 14, SIGN)
wbin("data/layouts/Route138/map.bin", c.m)

# ------------------------------------------------------------------ Perlhafen (40x36)
W, H = 40, 36
p = Canvas(W, H, GRASS)
for x in range(0, W, 2):
    p.tree(x, 0); p.tree(x, 2) if x % 6 == 0 else None
for y in range(4, 28, 2):
    if not (13 <= y <= 18): p.tree(0, y)
    p.tree(W - 2, y)
p.beach_south(29, 31)
p.path(0, 15, 32, 3)                 # main street from the west entrance
p.path(18, 8, 3, 21)                 # north-south street down to the harbour
p.path(15, 25, 9, 4)                 # small square at the harbour
for (blk, x, y) in ((PC, 9, 11), (MART, 23, 11), (HOUSE, 4, 6), (HOUSE, 27, 5), (HOUSE, 27, 20), (HOUSE, 8, 21)):
    p.stamp(blk, x, y)
for (x, y) in ((14, 5), (33, 13), (3, 21), (13, 20), (24, 20), (34, 24), (6, 11)):
    p.tree(x, y)
for _ in range(45):
    x, y = rnd.randrange(2, W - 2), rnd.randrange(4, 28)
    if p.get(x, y) == GRASS: p.set(x, y, FLOWER)
p.set(16, 14, SIGN)
wbin("data/layouts/Perlhafen/map.bin", p.m)

open("data/layouts/Route138/border.bin", "wb").write(struct.pack("<4H", TREE[0][0], TREE[0][1], TREE[1][0], TREE[1][1]))
open("data/layouts/Perlhafen/border.bin", "wb").write(struct.pack("<4H", *[WATER] * 4))   # island town: open sea around it
print("Layouts gezeichnet")
