"""Print a layout as an ASCII walkability grid (for placing warps / NPCs).

    python3 tools/nyxthra_dev/walkmap.py LAYOUT_ID [x0 y0 x1 y1]

Legend:  . walkable   # blocked   ~ surfable water   ^ v < > arrow/stair warps
         T warp pad   D door      L ladder   S other warp-ish behavior   c counter
Coordinates are printed on the axes (x mod 10 / y).
"""
import sys, re, struct, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render_map import R, ts_dir, layout

def behaviors():
    src = open(f"{R}/include/constants/metatile_behaviors.h").read()
    body = src[src.index("enum"):]
    names, val = {}, 0
    for line in body.split("\n"):
        m = re.match(r"\s*(MB_[A-Z0-9_]+)\s*(?:=\s*(\w+))?\s*,", line)
        if m:
            if m.group(2): val = int(m.group(2), 0)
            names[val] = m.group(1); val += 1
        if "}" in line and names: break
    return names

def attrs(sym):
    d = open(f"{ts_dir(sym)}/metatile_attributes.bin", "rb").read()
    return struct.unpack("<%dH" % (len(d) // 2), d)

def grid(layout_id):
    lay = layout(layout_id); w, h = lay["width"], lay["height"]
    d = open(f"{R}/{lay['blockdata_filepath']}", "rb").read()
    g = struct.unpack("<%dH" % (len(d) // 2), d)
    P, S = attrs(lay["primary_tileset"]), attrs(lay["secondary_tileset"])
    def beh(mid):
        a = P[mid] if mid < 512 else (S[mid - 512] if mid - 512 < len(S) else 0)
        return a & 0xFF
    return w, h, g, beh

def symbol(name, coll):
    if name is None: return "#" if coll else "."
    if "AQUA_HIDEOUT_WARP" in name or "GYM_WARP" in name or "B1F_WARP" in name: return "T"
    if "NORTH_ARROW_WARP" in name: return "^"
    if "SOUTH_ARROW_WARP" in name or "DEEP_SOUTH" in name: return "v"
    if "EAST_ARROW_WARP" in name: return ">"
    if "WEST_ARROW_WARP" in name: return "<"
    if "DOOR" in name: return "D"
    if "LADDER" in name: return "L"
    if "STAIR_WARP" in name or "ESCALATOR" in name or name.endswith("_WARP"): return "S"
    if "COUNTER" in name: return "c"
    if any(k in name for k in ("WATER", "OCEAN", "POND", "DEEP", "CURRENT", "SEAWEED")) and "PUDDLE" not in name:
        return "~"
    return "#" if coll else "."

def main():
    lid = sys.argv[1]; names = behaviors()
    w, h, g, beh = grid(lid)
    x0, y0, x1, y1 = (int(a) for a in sys.argv[2:6]) if len(sys.argv) >= 6 else (0, 0, w - 1, h - 1)
    print("    " + "".join(str(x % 10) for x in range(x0, x1 + 1)))
    for y in range(y0, y1 + 1):
        row = ""
        for x in range(x0, x1 + 1):
            e = g[y * w + x]; coll = (e >> 10) & 3
            n = names.get(beh(e & 0x3FF))
            row += symbol(None if n in (None, "MB_NORMAL") else n, coll)
        print(f"{y:3d} {row}")

if __name__ == "__main__":
    main()
