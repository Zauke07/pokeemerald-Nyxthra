"""Nyxthra: which species may appear as wild Pokémon, with types and realistic levels.

    import sys; sys.path.insert(0, "tools/nyxthra_dev"); import pool
    P = pool.build()                      # {species: {types, min_level, evo_at, parent, children}}
    pool.level_problems(P, "TYRANTRUM", 20, 24)

Excluded from the wild: legendary/mythical/UB/paradox/totem/mega/primal/gmax/tera,
every starter line (matched by name prefix, so SAMUROTT_HISUI etc. count too),
Rotom (house rule) and battle-only / event forms.
"""
import re, glob, os

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
EXCL = ["isRestrictedLegendary", "isSubLegendary", "isMythical", "isUltraBeast", "isParadox",
        "isTotem", "isMegaEvolution", "isPrimalReversion", "isGigantamax", "isTeraForm"]
STARTERS = set("""BULBASAUR IVYSAUR VENUSAUR CHARMANDER CHARMELEON CHARIZARD SQUIRTLE WARTORTLE BLASTOISE
CHIKORITA BAYLEEF MEGANIUM CYNDAQUIL QUILAVA TYPHLOSION TOTODILE CROCONAW FERALIGATR
TREECKO GROVYLE SCEPTILE TORCHIC COMBUSKEN BLAZIKEN MUDKIP MARSHTOMP SWAMPERT
TURTWIG GROTLE TORTERRA CHIMCHAR MONFERNO INFERNAPE PIPLUP PRINPLUP EMPOLEON
SNIVY SERVINE SERPERIOR TEPIG PIGNITE EMBOAR OSHAWOTT DEWOTT SAMUROTT
CHESPIN QUILLADIN CHESNAUGHT FENNEKIN BRAIXEN DELPHOX FROAKIE FROGADIER GRENINJA
ROWLET DARTRIX DECIDUEYE LITTEN TORRACAT INCINEROAR POPPLIO BRIONNE PRIMARINA
GROOKEY THWACKEY RILLABOOM SCORBUNNY RABOOT CINDERACE SOBBLE DRIZZILE INTELEON
SPRIGATITO FLORAGATO MEOWSCARADA FUECOCO CROCALOR SKELEDIRGE QUAXLY QUAXWELL QUAQUAVAL""".split())
BATTLE_OR_EVENT_FORM = re.compile(r"GULPING|GORGING|_ZEN\b|_SCHOOL\b|_HERO\b|_BUSTED|NOICE|_HANGRY|_COMPLETE|"
                                  r"_ETERNAL\b|CASTFORM_(SUNNY|RAINY|SNOWY)")

def is_starter(n):
    return any(n == b or n.startswith(b + "_") for b in STARTERS)

def build():
    files = sorted(glob.glob(f"{R}/src/data/pokemon/species_info/gen_*_families.h"))
    type_macros = {}
    for p in files:
        for dm in re.finditer(r"#define\s+(\w+_TYPES?)\s+\{\s*(TYPE_[A-Z]+)\s*(?:,\s*(TYPE_[A-Z]+))?\s*\}", open(p).read()):
            type_macros[dm.group(1)] = [dm.group(2), dm.group(3) or dm.group(2)]
    ent, evo, prefix_evo, parent = {}, {}, {}, {}
    for p in files:
        t = open(p).read()
        ms = list(re.finditer(r"\[SPECIES_([A-Z0-9_]+)\]\s*=\s*\n\s*\{", t))
        mac = {dm.group(1): dm.group(2) for dm in re.finditer(r"#define\s+(\w+)\([^)]*\)((?:[^\n]*\\\n)+[^\n]*)", t)}
        for i, m in enumerate(ms):
            n = m.group(1)
            b = t[m.end():ms[i + 1].start() if i + 1 < len(ms) else len(t)]
            end = re.search(r"\n    \},", b)       # stop at the end of this species' own initializer
            if end: b = b[:end.start()]
            own = b
            for call in set(re.findall(r"\b([A-Z][A-Z0-9_]+)\(", own)):   # per-form data lives in macros
                if call in mac: b += "\n" + mac[call]
            own_lv = [int(x) for x in re.findall(r"EVO_LEVEL,\s*(\d+),\s*SPECIES_", own) if int(x) > 0]
            form_lv = [int(x) for x in re.findall(r"EVO_LEVEL,\s*(\d+),\s*SPECIES_[A-Z0-9_]+\s*##", b) if int(x) > 0]
            for em in re.finditer(r"\{\s*EVO_[A-Z_]+,\s*[^,{}]+,\s*SPECIES_([A-Z0-9_]+)\b(?!\s*##)", own):
                parent.setdefault(em.group(1), n)
            for em in re.finditer(r"EVO_LEVEL,\s*(\d+),\s*SPECIES_([A-Z0-9_]+)\s*##", b):
                prefix_evo[em.group(2)] = min(prefix_evo.get(em.group(2), 999), int(em.group(1)))
            excluded = (any(re.search(r"\." + f + r"\s*=\s*TRUE", b) for f in EXCL) or is_starter(n)
                        or n == "ROTOM" or n.startswith("ROTOM_") or bool(BATTLE_OR_EVENT_FORM.search(n)))
            tm = re.search(r"\.types\s*=\s*MON_TYPES\(\s*(TYPE_[A-Z]+)\s*(?:,\s*(TYPE_[A-Z]+))?\s*\)", b)
            if tm:
                ty = [tm.group(1), tm.group(2) or tm.group(1)]
            else:
                t2 = re.search(r"\.types\s*=\s*(\w+),", b)
                ty = type_macros.get(t2.group(1) if t2 else "", [None, None])
            lv = own_lv or form_lv
            ent.setdefault(n, {"excluded": excluded, "types": ty, "evo_at": min(lv) if lv else None})
            for em in re.finditer(r"EVO_LEVEL,\s*(\d+),\s*SPECIES_([A-Z0-9_]+)\b(?!\s*##)", own):
                l, tg = int(em.group(1)), em.group(2)
                if l > 0: evo[tg] = min(evo.get(tg, 999), l)

    def own_min(k):
        lv = evo.get(k, 999)
        for pre, l in prefix_evo.items():
            if k.startswith(pre): lv = min(lv, l)
        return 1 if lv == 999 else lv

    out = {k: {"types": v["types"], "min_level": own_min(k), "evo_at": v["evo_at"], "parent": parent.get(k)}
           for k, v in ent.items() if not v["excluded"]}
    for k, v in out.items():
        v["children"] = [c for c, pv in parent.items() if pv == k and c in out]

    def inherited(k, depth=0):   # item/trade evolutions can't exist below their parent's minimum
        own = out[k]["min_level"]; par = parent.get(k)
        if par and par in out and depth < 6: own = max(own, inherited(par, depth + 1))
        return own
    for k in out: out[k]["min_level"] = inherited(k)
    return out

def level_problems(P, species, lo, hi):
    """Unrealistic: an evolved form below the level it can exist at, or an
    unevolved form far (more than 10 levels) above its own evolution level."""
    v = P[species]; out = []
    if hi < v["min_level"]: out.append(f"{species} Lv{lo}-{hi} < Mindestlevel {v['min_level']}")
    if v["evo_at"] is not None and lo > v["evo_at"] + 10:
        out.append(f"{species} Lv{lo}-{hi} > Entwicklung bei {v['evo_at']}")
    return out

def base_stat_totals():
    """{species: base stat total}. 'A ? B : C' stat expressions use the newest value (B)."""
    out = {}
    for p in sorted(glob.glob(f"{R}/src/data/pokemon/species_info/gen_*_families.h")):
        t = open(p).read()
        ms = list(re.finditer(r"\[SPECIES_([A-Z0-9_]+)\]\s*=\s*\n\s*\{", t))
        mac = {dm.group(1): dm.group(2) for dm in re.finditer(r"#define\s+(\w+)\([^)]*\)((?:[^\n]*\\\n)+[^\n]*)", t)}
        for i, m in enumerate(ms):
            b = t[m.end():ms[i + 1].start() if i + 1 < len(ms) else len(t)]
            end = re.search(r"\n    \},", b)
            if end: b = b[:end.start()]
            for call in set(re.findall(r"\b([A-Z][A-Z0-9_]+)\(", b)):
                if call in mac: b += "\n" + mac[call]
            total = 0
            for st in ("baseHP", "baseAttack", "baseDefense", "baseSpeed", "baseSpAttack", "baseSpDefense"):
                sm = re.search(r"\." + st + r"\s*=\s*([^,\n]+)", b)
                if not sm: total = None; break
                expr = sm.group(1)
                if "?" in expr: expr = expr.split("?")[1].split(":")[0]
                num = re.search(r"\d+", expr)
                if not num: total = None; break
                total += int(num.group())
            if total: out.setdefault(m.group(1), total)
    return out
