"""Render a map layout to PNG (both tilesets, palettes as in the files).

    python3 tools/nyxthra_dev/render_map.py LAYOUT_ROUTE104 out.png [scale] [--grid]
"""
import sys, json, struct, re, os
from PIL import Image, ImageDraw

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))

def ts_dir(sym):
    name = sym.replace("gTileset_", "")
    snake = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).lower()
    for kind in ("primary", "secondary"):
        for cand in (snake, name.lower()):
            d = f"{R}/data/tilesets/{kind}/{cand}"
            if os.path.isdir(d): return d
    raise SystemExit("tileset dir not found for " + sym)

def load_ts(sym):
    d = ts_dir(sym); pals = []
    for i in range(16):
        f = f"{d}/palettes/{i:02d}.pal"
        pals.append([tuple(int(x) for x in open(f).read().split()[3:][j * 3:j * 3 + 3]) for j in range(16)]
                    if os.path.exists(f) else None)
    return Image.open(f"{d}/tiles.png"), pals, open(f"{d}/metatiles.bin", "rb").read()

class Renderer:
    def __init__(self, primary, secondary):
        self.P, self.S = load_ts(primary), load_ts(secondary)
        self.pal = [self.P[1][i] if i < 6 else self.S[1][i] for i in range(13)]
        self.cache = {}
    def tile8(self, tid, pal, hf, vf):
        img, base = (self.P[0], 0) if tid < 512 else (self.S[0], 512)
        t = tid - base; tpr = img.size[0] // 8; tx, ty = (t % tpr) * 8, (t // tpr) * 8
        im = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
        if ty >= img.size[1] or pal >= 13 or self.pal[pal] is None: return im
        px = img.load()
        for j in range(8):
            for i in range(8):
                c = px[tx + i, ty + j]
                if c: im.putpixel((7 - i if hf else i, 7 - j if vf else j), self.pal[pal][c] + (255,))
        return im
    def meta(self, mid):
        if mid in self.cache: return self.cache[mid]
        mt, base = (self.P[2], 0) if mid < 512 else (self.S[2], 512)
        o = (mid - base) * 16
        im = Image.new("RGBA", (16, 16), self.pal[0][0] + (255,))
        if o + 16 <= len(mt):
            e = struct.unpack_from("<8H", mt, o)
            for L in (0, 1):
                for q in range(4):
                    v = e[L * 4 + q]
                    im.alpha_composite(self.tile8(v & 0x3FF, v >> 12, v & 0x400, v & 0x800), ((q % 2) * 8, (q // 2) * 8))
        self.cache[mid] = im; return im
    def render(self, grid, w, h):
        out = Image.new("RGBA", (w * 16, h * 16))
        for y in range(h):
            for x in range(w):
                out.paste(self.meta(grid[y * w + x] & 0x3FF), (x * 16, y * 16))
        return out

def layout(layout_id):
    return [l for l in json.load(open(f"{R}/data/layouts/layouts.json"))["layouts"] if l.get("id") == layout_id][0]

def render_layout(layout_id, grid=False):
    lay = layout(layout_id); w, h = lay["width"], lay["height"]
    d = open(f"{R}/{lay['blockdata_filepath']}", "rb").read()
    out = Renderer(lay["primary_tileset"], lay["secondary_tileset"]).render(struct.unpack("<%dH" % (len(d) // 2), d), w, h)
    if grid:
        dr = ImageDraw.Draw(out)
        for x in range(0, w, 5): dr.text((x * 16 + 1, 1), str(x), fill=(255, 0, 0, 255))
        for y in range(0, h, 5): dr.text((1, y * 16 + 1), str(y), fill=(255, 0, 0, 255))
    return out

if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    img = render_layout(args[0], grid="--grid" in sys.argv)
    sc = float(args[2]) if len(args) > 2 else 1
    if sc != 1: img = img.resize((int(img.width * sc), int(img.height * sc)), Image.NEAREST)
    img.save(args[1]); print(args[1])
