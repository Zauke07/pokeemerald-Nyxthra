"""Nyxthra: layout of the Nebelriff (foggy sea north of Southern Island, above Route 137).

48x40 ocean (same width as Route 137, connected below it), a big rock island in the middle with
the sea-cave entrance copied from the Lilycove Aqua cave (surf into it), plus scattered rocks.
Writes data/layouts/Nebelriff/{map,border}.bin and registers LAYOUT_NEBELRIFF."""
import json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render_map import R
os.chdir(R)

def rbin(p): d = open(p, "rb").read(); return list(struct.unpack("<%dH" % (len(d) // 2), d))
def wbin(p, m): os.makedirs(os.path.dirname(p), exist_ok=True); open(p, "wb").write(struct.pack("<%dH" % len(m), *m))
def T(mt, elev, coll): return (elev << 12) | (coll << 10) | mt

LJ = json.load(open("data/layouts/layouts.json"))
LAY = {l["id"]: l for l in LJ["layouts"] if "id" in l}
W, H = 48, 40
WATER = T(368, 1, 0)
m = [WATER] * (W * H)
def put(x, y, v): m[y * W + x] = v

# --- rock island: Lilycove cave front (x67..74, rows 0..5) + taller body above it
lil = LAY["LAYOUT_LILYCOVE_CITY"]; lm = rbin(lil["blockdata_filepath"]); lw = lil["width"]
def L(x, y): return lm[y * lw + x]
X0, Y0 = 20, 12                 # top-left of the island body on the Nebelriff
BODY = 4                        # extra rows of rock above the copied front
COLS = range(67, 75)            # 8 columns, door at x=70 -> Nebelriff x = X0 + 3
for i, lx in enumerate(COLS):
    # top cap + body: reuse Lilycove rows 0..2 (rock body) repeated
    for r in range(BODY):
        put(X0 + i, Y0 + r, L(lx, r % 3))
    for r in range(6):          # rows 0..5 of the front (row 5 holds the door)
        put(X0 + i, Y0 + BODY + r, L(lx, r))
# cap the top with the rock-in-water top edge so the mound does not end abruptly
put(X0 - 1, Y0 - 1, T(370, 0, 1)); put(X0 + len(COLS), Y0 - 1, T(372, 0, 1))
for i in range(len(COLS)): put(X0 + i, Y0 - 1, T(379, 0, 1))
for r in range(BODY + 5):
    put(X0 - 1, Y0 + r, T(378, 0, 1)); put(X0 + len(COLS), Y0 + r, T(380, 0, 1))
put(X0 - 1, Y0 + BODY + 5, T(386, 0, 1)); put(X0 + len(COLS), Y0 + BODY + 5, T(388, 0, 1))
# Lilycove's left front column carries a shallow-water corner; use plain rock bottom there
put(X0, Y0 + BODY + 4, L(68, 4)); put(X0, Y0 + BODY + 5, L(72, 5)); put(X0, Y0 + BODY + 3, L(68, 3))
put(X0 + 7, Y0 + BODY + 5, L(73, 5))
DOOR = (X0 + 3, Y0 + BODY + 5)
assert m[DOOR[1] * W + DOOR[0]] & 0x3FF == 689, m[DOOR[1] * W + DOOR[0]] & 0x3FF
# everything copied that is Lilycove "shallow" water becomes ocean
for k, v in enumerate(m):
    if v & 0x3FF == 414: m[k] = WATER

# --- scattered 2x2 rocks (same as Route 137)
ROCK = [[T(373, 0, 1), T(374, 0, 1)], [T(381, 0, 1), T(382, 0, 1)]]
for rx, ry in ((6, 5), (38, 4), (10, 26), (33, 30), (42, 18), (4, 16), (16, 34), (27, 2)):
    for dy in range(2):
        for dx in range(2): put(rx + dx, ry + dy, ROCK[dy][dx])

wbin("data/layouts/Nebelriff/map.bin", m)
wbin("data/layouts/Nebelriff/border.bin", [WATER] * 4)
entry = {"id": "LAYOUT_NEBELRIFF", "name": "Nebelriff_Layout", "width": W, "height": H,
         "primary_tileset": "gTileset_General", "secondary_tileset": "gTileset_Lilycove",
         "border_filepath": "data/layouts/Nebelriff/border.bin", "blockdata_filepath": "data/layouts/Nebelriff/map.bin",
         "layout_version": "emerald"}
LJ["layouts"] = [l for l in LJ["layouts"] if l.get("id") != "LAYOUT_NEBELRIFF"] + [entry]
open("data/layouts/layouts.json", "w").write(json.dumps(LJ, indent=2, ensure_ascii=False) + "\n")
print("Tür bei", DOOR)
