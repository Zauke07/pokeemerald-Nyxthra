"""Nyxthra: Herzsperre-Allianz (Team Plasma / Flare / Galactic) - story arc before the League.

Unlocks after the 8th badge. A police guard blocks Victory Road until the alliance is beaten.
  Kapitel Plasma   : Perlhafen beach        (3 grunts + G-Cis)
  Kapitel Flare    : Brandungsgrotte         (3 grunts + Flordelis)
  Kapitel Galactic : Sternenhoehle           (3 grunts + Saturn + Mars)
  Finale           : Nebelriff (new sea map north of Route 137) -> Allianzbasis (3 floors)
                     grunts, Jupiter, Flordelis+G-Cis back to back, Zyrus with the caged Latias.
Re-runnable: generated map content is replaced, trainers are only added once
(see nyx_trainers.add_trainers). Run build_nebelriff_layout.py first."""
import json, os, re, random, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pool, nyx_trainers as NT
from walkmap import grid as wgrid, behaviors, symbol
R = pool.R; os.chdir(R)

def jl(p): return json.load(open(p))
def js(p, d): open(p, "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")
def sub1(path, old, new):
    s = open(path).read()
    if new in s: return
    assert s.count(old) == 1, (path, old[:70]); open(path, "w").write(s.replace(old, new))

# ======================================================================= C: trainer classes
sub1("include/constants/trainers.h", "    TRAINER_CLASS_DOCKARBEITER, // Nyxthra: Dockarbeiter\n",
     "    TRAINER_CLASS_DOCKARBEITER, // Nyxthra: Dockarbeiter\n"
     "    TRAINER_CLASS_GALACTIC_ADMIN, // Nyxthra: Galactic-Commander\n"
     "    TRAINER_CLASS_TEAM_PLASMA,    // Nyxthra: Herzsperre-Allianz\n"
     "    TRAINER_CLASS_PLASMA_BOSS,\n"
     "    TRAINER_CLASS_TEAM_FLARE,\n"
     "    TRAINER_CLASS_FLARE_BOSS,\n")
sub1("src/battle_main.c", '    [TRAINER_CLASS_ROCKET_LEADER] = { _("Rocket Boss"), 20, BALL_MASTER },\n',
     '    [TRAINER_CLASS_ROCKET_LEADER] = { _("Rocket Boss"), 20, BALL_MASTER },\n'
     '    [TRAINER_CLASS_TEAM_GALACTIC_LEADER] = { _("Galactic-Boss"), 20, BALL_ULTRA },\n'
     '    [TRAINER_CLASS_GALACTIC_ADMIN] = { _("Commander"), 15, BALL_ULTRA },\n'
     '    [TRAINER_CLASS_TEAM_PLASMA] = { _("Team Plasma"), 10, BALL_ULTRA },\n'
     '    [TRAINER_CLASS_PLASMA_BOSS] = { _("Plasma-Boss"), 20, BALL_ULTRA },\n'
     '    [TRAINER_CLASS_TEAM_FLARE] = { _("Team Flare"), 10, BALL_ULTRA },\n'
     '    [TRAINER_CLASS_FLARE_BOSS] = { _("Flare-Boss"), 20, BALL_ULTRA },\n')
sub1("src/battle_setup.c", "    if (trainerClass == TRAINER_CLASS_TEAM_GALACTIC)\n",
     "    if (trainerClass == TRAINER_CLASS_TEAM_GALACTIC\n"
     "        || trainerClass == TRAINER_CLASS_TEAM_GALACTIC_LEADER\n"
     "        || trainerClass == TRAINER_CLASS_GALACTIC_ADMIN)\n")
sub1("src/pokemon.c", "        case TRAINER_CLASS_TEAM_GALACTIC:\n            return MUS_DP_VS_GALACTIC;\n",
     "        case TRAINER_CLASS_TEAM_GALACTIC:\n            return MUS_DP_VS_GALACTIC;\n"
     "        case TRAINER_CLASS_TEAM_GALACTIC_LEADER:\n            return MUS_DP_VS_GALACTIC_BOSS;\n"
     "        case TRAINER_CLASS_GALACTIC_ADMIN:\n            return MUS_DP_VS_GALACTIC_COMMANDER;\n"
     "        case TRAINER_CLASS_PLASMA_BOSS:\n        case TRAINER_CLASS_FLARE_BOSS:\n            return MUS_VS_AQUA_MAGMA_LEADER;\n"
     "        case TRAINER_CLASS_TEAM_PLASMA:\n        case TRAINER_CLASS_TEAM_FLARE:\n            return MUS_VS_AQUA_MAGMA;\n")
s = open("src/battle_setup.c").read()
# the old line kept a dangling comment block "//|| ...LEADER //|| ...ADMIN)" - drop it
s = s.replace("        || trainerClass == TRAINER_CLASS_GALACTIC_ADMIN)\n        //|| trainerClass == TRAINER_CLASS_GALACTIC_LEADER\n        //|| trainerClass == TRAINER_CLASS_GALACTIC_ADMIN)\n",
              "        || trainerClass == TRAINER_CLASS_GALACTIC_ADMIN)\n")
open("src/battle_setup.c", "w").write(s)

# ======================================================================= flags
FLAGS = ["FLAG_ALLIANZ_PLASMA_DONE", "FLAG_ALLIANZ_FLARE_DONE", "FLAG_ALLIANZ_GALACTIC_DONE", "FLAG_ALLIANZ_BESIEGT",
         "FLAG_HIDE_ALLIANZ_PLASMA", "FLAG_HIDE_ALLIANZ_FLARE", "FLAG_HIDE_ALLIANZ_GALACTIC", "FLAG_HIDE_LIGA_WACHE",
         "FLAG_HIDE_ALLIANZ_JUPITER", "FLAG_HIDE_ALLIANZ_GCIS",
         "FLAG_ITEM_ALLIANZBASIS_EXPERT_BELT", "FLAG_ITEM_ALLIANZBASIS_WEAKNESS_POLICY"]
fl = open("include/constants/flags.h").read()
for i, f in enumerate(FLAGS):
    if re.search(rf"#define {f}\b", fl): continue
    v = 0x2A3 + i
    fl, n = re.subn(rf"#define FLAG_UNUSED_0x{v:03X}\s+0x{v:03X}\s*// Unused Flag", f"#define {f} 0x{v:03X} // Nyxthra: Herzsperre-Allianz", fl)
    assert n == 1, f
open("include/constants/flags.h", "w").write(fl)

# ======================================================================= text helper
def box(*paras, width=33):
    """Paragraphs -> message lines with \\n / \\p breaks (2 lines per box)."""
    out = []
    for pi, para in enumerate(paras):
        words, rows, cur = para.split(), [], ""
        for w in words:
            ln = len(cur.replace("{PLAYER}", "xxxxxxx")) + len(w.replace("{PLAYER}", "xxxxxxx")) + (1 if cur else 0)
            if ln > width and cur: rows.append(cur); cur = w
            else: cur = (cur + " " + w) if cur else w
        rows.append(cur)
        last_para = pi == len(paras) - 1
        for ri, r in enumerate(rows):
            last = ri == len(rows) - 1
            if last: out.append(r if last_para else r + "\\p")
            else: out.append(r + ("\\n" if ri % 2 == 0 else "\\p"))
    return out

# ======================================================================= trainers
P = pool.build()
def check(mons):
    for m in mons:
        sp, lv = m[0], m[1]
        assert sp in P, f"{sp} nicht im Pool"
        pr = pool.level_problems(P, sp, lv, lv)
        assert not pr, (sp, lv, pr)
GRUNT = {"Plasma": ("Team Plasma", "Plasma Grunt", "Suspicious", "OBJ_EVENT_GFX_TEAM_PLASMA_GRUNT_"),
         "Flare": ("Team Flare", "Flare Grunt", "Suspicious", "OBJ_EVENT_GFX_TEAM_FLARE_GRUNT_"),
         "Galactic": ("Team Galactic", "Galactic Grunt", "Galactic", "OBJ_EVENT_GFX_TEAM_GALACTIC_GRUNT_")}
TR = []          # trainer dicts for nyx_trainers
def grunt(key, team, sex, mons):
    cls, pic, music, _ = GRUNT[team]; check(mons)
    TR.append({"const": f"TRAINER_NYX_ALLIANZ_{key}", "name": "Rüpel", "cls": cls, "pic": f"{pic} {sex}",
               "gender": "Male" if sex == "M" else "Female", "music": music, "mons": mons, "ivs": 20})
def boss(key, name, cls, pic, gender, music, mons, ivs, items):
    check(mons)
    TR.append({"const": f"TRAINER_NYX_ALLIANZ_{key}", "name": name, "cls": cls, "pic": pic, "gender": gender,
               "music": music, "mons": mons, "ivs": ivs, "items": items})
# Kapitel Plasma (Perlhafen) Lv 44-49
grunt("PLASMA_1", "Plasma", "M", [("LIEPARD", 44), ("WATCHOG", 44), ("SEISMITOAD", 45)])
grunt("PLASMA_2", "Plasma", "F", [("GARBODOR", 45), ("SCRAFTY", 45)])
grunt("PLASMA_3", "Plasma", "M", [("KROOKODILE", 46), ("COFAGRIGUS", 45), ("LIEPARD", 45)])
boss("GCIS_1", "G-Cis", "Plasma Boss", "Plasma Ghetsis", "Male", "Intense",
     [("COFAGRIGUS", 47, "Sitrus Berry"), ("SEISMITOAD", 47), ("EELEKTROSS", 48, "Leftovers"), ("ZWEILOUS", 50, "Life Orb")],
     25, "Hyper Potion / Hyper Potion")
# Kapitel Flare (Brandungsgrotte) Lv 45-49
grunt("FLARE_1", "Flare", "M", [("HOUNDOOM", 45), ("PYROAR", 45)])
grunt("FLARE_2", "Flare", "F", [("MALAMAR", 46), ("SWALOT", 46), ("MANECTRIC", 46)])
grunt("FLARE_3", "Flare", "M", [("MIGHTYENA", 46), ("TOXICROAK", 46), ("HOUNDOOM", 47)])
boss("FLORDELIS_1", "Flordelis", "Flare Boss", "Flare Lysandre", "Male", "Intense",
     [("PYROAR", 48, "Charcoal"), ("TALONFLAME", 48), ("HONCHKROW", 48, "Sitrus Berry"), ("GYARADOS", 49, "Leftovers")],
     25, "Hyper Potion / Hyper Potion")
# Kapitel Galactic (Sternenhoehle) Lv 46-50
grunt("GALACTIC_1", "Galactic", "M", [("SKUNTANK", 46), ("GOLBAT", 46)])
grunt("GALACTIC_2", "Galactic", "F", [("PURUGLY", 47), ("BRONZONG", 47)])
grunt("GALACTIC_3", "Galactic", "M", [("TOXICROAK", 47), ("CROBAT", 47), ("SKUNTANK", 48)])
boss("SATURN", "Saturn", "Galactic Admin", "DP Saturn", "Male", "Galactic",
     [("ALAKAZAM", 49), ("BRONZONG", 49), ("TOXICROAK", 50, "Black Sludge")], 24, None)
boss("MARS", "Mars", "Galactic Admin", "DP Mars", "Female", "Galactic",
     [("BRONZONG", 49), ("CROBAT", 50, "Sitrus Berry"), ("PURUGLY", 50), ("MISMAGIUS", 50, "Spell Tag")],
     25, "Hyper Potion / Hyper Potion")
# Finale (Allianzbasis) Lv 48-55
grunt("BASIS_1", "Plasma", "M", [("KROOKODILE", 48), ("SCRAFTY", 48), ("GARBODOR", 48)])
grunt("BASIS_2", "Galactic", "F", [("PURUGLY", 48), ("SKUNTANK", 49)])
grunt("BASIS_3", "Flare", "M", [("PYROAR", 48), ("HOUNDOOM", 49), ("MIGHTYENA", 48)])
grunt("BASIS_4", "Flare", "F", [("MALAMAR", 49), ("MANECTRIC", 49)])
grunt("BASIS_5", "Plasma", "F", [("LIEPARD", 49), ("SEISMITOAD", 49), ("COFAGRIGUS", 49)])
grunt("BASIS_6", "Galactic", "M", [("CROBAT", 49), ("BRONZONG", 49), ("TOXICROAK", 49)])
grunt("BASIS_7", "Flare", "M", [("SWALOT", 49), ("TOXICROAK", 50)])
grunt("BASIS_8", "Galactic", "F", [("BRONZONG", 50), ("PURUGLY", 50)])
grunt("BASIS_9", "Plasma", "M", [("EELEKTROSS", 50), ("WATCHOG", 49), ("KROOKODILE", 50)])
grunt("BASIS_10", "Galactic", "M", [("SKUNTANK", 50), ("GOLBAT", 50), ("HONCHKROW", 50)])
grunt("BASIS_11", "Plasma", "F", [("GARBODOR", 50), ("LIEPARD", 50), ("SCRAFTY", 50)])
boss("JUPITER", "Jupiter", "Galactic Admin", "DP Jupiter", "Female", "Galactic",
     [("BANETTE", 51), ("SKUNTANK", 52, "Black Sludge"), ("BRONZONG", 52), ("CROBAT", 53, "Sitrus Berry")],
     27, "Hyper Potion / Hyper Potion")
boss("FLORDELIS_2", "Flordelis", "Flare Boss", "Flare Lysandre", "Male", "Intense",
     [("PYROAR", 52, "Charcoal"), ("MIENSHAO", 52), ("HONCHKROW", 52, "Sitrus Berry"), ("TYRANTRUM", 53), ("GYARADOS", 53, "Leftovers")],
     28, "Full Restore / Full Restore")
boss("GCIS_2", "G-Cis", "Plasma Boss", "Plasma Ghetsis", "Male", "Intense",
     [("COFAGRIGUS", 52), ("SEISMITOAD", 52, "Sitrus Berry"), ("EELEKTROSS", 53, "Leftovers"), ("BISHARP", 53), ("ZWEILOUS", 54, "Life Orb")],
     28, "Full Restore / Full Restore")
boss("ZYRUS", "Zyrus", "Team Galactic Leader", "Galactic Cyrus", "Male", "Galactic",
     [("HOUNDOOM", 53), ("HONCHKROW", 54, "Sitrus Berry"), ("CROBAT", 54), ("GYARADOS", 54, "Leftovers"), ("WEAVILE", 55, "Life Orb")],
     31, "Full Restore / Full Restore / Full Restore")
count = NT.add_trainers(TR)
print("Nyx-Trainer belegt:", count, "/", NT.NYX_CAPACITY)
C = lambda k: f"TRAINER_NYX_ALLIANZ_{k}"

# ======================================================================= map helpers
NAMES = behaviors()
def walkable(layout, x, y):
    w, h, g, beh = wgrid(layout); e = g[y * w + x]
    n = NAMES.get(beh(e & 0x3FF))
    return symbol(None if n in (None, "MB_NORMAL") else n, (e >> 10) & 3) in ".T"
def obj(gfx, x, y, script, face="DOWN", trainer=0, flag="0", local_id=None, item=None, layout=None):
    if layout: assert walkable(layout, x, y), (layout, x, y, script)
    o = {"graphics_id": gfx, "x": x, "y": y, "elevation": 3, "movement_type": f"MOVEMENT_TYPE_FACE_{face}",
         "movement_range_x": 0, "movement_range_y": 0,
         "trainer_type": "TRAINER_TYPE_NORMAL" if trainer else "TRAINER_TYPE_NONE",
         "trainer_sight_or_berry_tree_id": item or str(trainer), "script": script, "flag": flag}
    return {"local_id": local_id, **o} if local_id else o
def warp(x, y, dest, wid, elev=3): return {"x": x, "y": y, "elevation": elev, "dest_map": dest, "dest_warp_id": str(wid)}
def header(mid, name, layout, sec, mtype, music, weather="WEATHER_NONE", scene="MAP_BATTLE_SCENE_NORMAL", **kw):
    d = {"id": mid, "name": name, "layout": layout, "music": music, "region_map_section": sec, "requires_flash": False,
         "weather": weather, "map_type": mtype, "allow_cycling": False, "allow_escaping": mtype == "MAP_TYPE_UNDERGROUND",
         "allow_running": True, "show_map_name": True, "battle_scene": scene, "connections": None,
         "object_events": [], "warp_events": [], "coord_events": [], "bg_events": [], "region": "REGION_HOENN"}
    d.update(kw); return d

TXT = {}         # map -> list of (label, lines)
SCR = {}         # map -> script text
def say(mapname, label, *paras): TXT.setdefault(mapname, []).append((f"{mapname}_Text_{label}", box(*paras)))
def sight_trainer(mapname, label, key, intro, defeat, after):
    SCR[mapname] = SCR.get(mapname, "") + (
        f"{mapname}_EventScript_{label}::\n\ttrainerbattle_single {C(key)}, {mapname}_Text_{label}Intro, {mapname}_Text_{label}Defeat\n"
        f"\tmsgbox {mapname}_Text_{label}After, MSGBOX_AUTOCLOSE\n\tend\n\n")
    say(mapname, f"{label}Intro", intro); say(mapname, f"{label}Defeat", defeat); say(mapname, f"{label}After", after)

def patch_existing_map(name, new_objs, on_transition=True):
    """Replace previously generated Allianz objects/scripts in an existing map."""
    p = f"data/maps/{name}/map.json"; d = jl(p)
    d["object_events"] = [o for o in d["object_events"] if "_EventScript_Allianz" not in o["script"]] + new_objs
    js(p, d)
    sp = f"data/maps/{name}/scripts.inc"; s = open(sp).read()
    s = s.split("\n@ === Allianz (generiert: build_allianz.py) ===\n")[0].rstrip("\n") + "\n"
    if on_transition and f"{name}_OnTransitionAllianz" not in s:
        s = s.replace(f"{name}_MapScripts::\n\t.byte 0\n",
                      f"{name}_MapScripts::\n\tmap_script MAP_SCRIPT_ON_TRANSITION, {name}_OnTransitionAllianz\n\t.byte 0\n\n"
                      f"{name}_OnTransitionAllianz:\n\tcall Allianz_EventScript_SetzeFlags\n\tend\n", 1)
        assert f"{name}_OnTransitionAllianz" in s, name
    s += "\n@ === Allianz (generiert: build_allianz.py) ===\n" + SCR.get(name, "") + NT.texts("", TXT.get(name, []))
    open(sp, "w").write(s)

def boss_scene(mapname, label, key, done_flag, hide_flag, locals_, intro, defeat, after, gone):
    SCR[mapname] = SCR.get(mapname, "") + (
        f"{mapname}_EventScript_{label}::\n\tlock\n\tfaceplayer\n\tmsgbox {mapname}_Text_{label}Intro, MSGBOX_DEFAULT\n"
        f"\ttrainerbattle_no_intro {C(key)}, {mapname}_Text_{label}Defeat\n"
        f"\tmsgbox {mapname}_Text_{label}After, MSGBOX_DEFAULT\n\tclosemessage\n\tsetflag {done_flag}\n"
        f"\tfadescreen FADE_TO_BLACK\n" + "".join(f"\tremoveobject {l}\n" for l in locals_) +
        f"\tsetflag {hide_flag}\n\tfadescreen FADE_FROM_BLACK\n\tmsgbox {mapname}_Text_{label}Weg, MSGBOX_DEFAULT\n"
        f"\tcall Allianz_EventScript_Fortschritt\n\trelease\n\tend\n\n")
    say(mapname, f"{label}Intro", *intro); say(mapname, f"{label}Defeat", *defeat)
    say(mapname, f"{label}After", *after); say(mapname, f"{label}Weg", *gone)

# ======================================================================= Kapitel Plasma: Perlhafen
M = "Perlhafen"; LY = "LAYOUT_PERLHAFEN"; HF = "FLAG_HIDE_ALLIANZ_PLASMA"
G = GRUNT["Plasma"][3]
objs = [obj(G + "M", 15, 27, f"{M}_EventScript_AllianzRuepel1", "RIGHT", 4, HF, "LOCALID_PERLHAFEN_PLASMA_1", layout=LY),
        obj(G + "F", 30, 28, f"{M}_EventScript_AllianzRuepel2", "LEFT", 4, HF, "LOCALID_PERLHAFEN_PLASMA_2", layout=LY),
        obj(G + "M", 18, 29, f"{M}_EventScript_AllianzRuepel3", "UP", 2, HF, "LOCALID_PERLHAFEN_PLASMA_3", layout=LY),
        obj("OBJ_EVENT_GFX_TEAM_PLASMA_GHETSIS", 22, 29, f"{M}_EventScript_AllianzGCis", "LEFT", 0, HF, "LOCALID_PERLHAFEN_GCIS", layout=LY)]
sight_trainer(M, "AllianzRuepel1", "PLASMA_1", "Team PLASMA befreit die Pokémon dieser Stadt! Deine sind auch gleich dran!",
              "Was?! Wie kann das sein?", "Die befreiten Pokémon kommen alle aufs Schiff. So hat es G-CIS befohlen.")
sight_trainer(M, "AllianzRuepel2", "PLASMA_2", "Halt! Hier wird gerade befreit. Zuschauer stören nur!",
              "Uff… befreit wurde hier nur ich.", "Ohne genug Pokémon kann die HERZSPERRE nicht getestet werden…")
sight_trainer(M, "AllianzRuepel3", "PLASMA_3", "Ein Trainer! Deine Pokémon gehören bald Team PLASMA!",
              "Unmöglich!", "G-CIS wartet am Steg. Geh da lieber nicht hin!")
boss_scene(M, "AllianzGCis", "GCIS_1", "FLAG_ALLIANZ_PLASMA_DONE", HF,
           [o["local_id"] for o in objs],
           ["Ah… der Trainer, von dem alle reden.",
            "Team PLASMA befreit die Pokémon. Und zwar von ihren eigenen Herzen.",
            "Mit der HERZSPERRE gehorcht jedes Pokémon nur noch uns. Keine Gefühle, kein Widerstand.",
            "Du stehst im Weg. Das wird nicht lange dauern!"],
           ["Unmöglich! Wie kann ein Kind…"],
           ["Hmpf… Perlhafen ist ohnehin unwichtig.",
            "Unsere Partner sind längst weiter: FLORDELIS in der BRANDUNGSGROTTE, die Leute von ZYRUS in der STERNENHÖHLE.",
            "Wenn alles bereit ist, versiegeln wir das Herz eines legendären Pokémon. Dann gehört Hoenn uns!",
            "Team PLASMA, Rückzug!"],
           ["Team PLASMA ist geflohen. Die gestohlenen Pokémon sind zu ihren Trainern zurückgekehrt!"])
patch_existing_map(M, objs)

# ======================================================================= Kapitel Flare: Brandungsgrotte
M = "Brandungsgrotte"; LY = "LAYOUT_BRANDUNGSGROTTE"; HF = "FLAG_HIDE_ALLIANZ_FLARE"; G = GRUNT["Flare"][3]
objs = [obj(G + "M", 18, 18, f"{M}_EventScript_AllianzRuepel1", "DOWN", 3, HF, "LOCALID_BRANDUNGSGROTTE_FLARE_1", layout=LY),
        obj(G + "F", 26, 15, f"{M}_EventScript_AllianzRuepel2", "LEFT", 4, HF, "LOCALID_BRANDUNGSGROTTE_FLARE_2", layout=LY),
        obj(G + "M", 8, 13, f"{M}_EventScript_AllianzRuepel3", "DOWN", 3, HF, "LOCALID_BRANDUNGSGROTTE_FLARE_3", layout=LY),
        obj("OBJ_EVENT_GFX_TEAM_FLARE_LYSANDER", 12, 7, f"{M}_EventScript_AllianzFlordelis", "RIGHT", 0, HF,
            "LOCALID_BRANDUNGSGROTTE_FLORDELIS", layout=LY)]
sight_trainer(M, "AllianzRuepel1", "FLARE_1", "Team FLARE sorgt für eine schöne Zukunft. Nur leider nicht für dich!",
              "Das ist überhaupt nicht stylisch!", "Die Maschine tief in der Grotte gehört FLORDELIS.")
sight_trainer(M, "AllianzRuepel2", "FLARE_2", "Schick, dass du hier bist. Leider bist du gleich wieder weg!",
              "Wie uncool…", "Die Kraft der Brandung speist die HERZSPERRE. Genial, oder?")
sight_trainer(M, "AllianzRuepel3", "FLARE_3", "Hier kommt keiner durch, der nicht in Rot gekleidet ist!",
              "Mein Outfit ist ruiniert!", "FLORDELIS ist weiter oben. Er hasst Störungen.")
boss_scene(M, "AllianzFlordelis", "FLORDELIS_1", "FLAG_ALLIANZ_FLARE_DONE", HF, [o["local_id"] for o in objs],
           ["Willkommen, junger Trainer.",
            "Diese Maschine sammelt die Kraft der Brandung. Sie wird die HERZSPERRE antreiben.",
            "Eine Welt, in der Pokémon nur gehorchen. Ist das nicht wunderschön?",
            "Zeig mir, ob deine Welt schöner ist!"],
           ["Wie… betrüblich."],
           ["Du bist stark. Doch die Maschine hat längst genug Energie gesammelt.",
            "Team GALACTIC holt Meteoritenkraft aus der STERNENHÖHLE. G-CIS sammelt Pokémon in PERLHAFEN.",
            "Wir treffen uns im NEBELRIFF, nördlich der Insel im Süden. Dort wird alles vollendet.",
            "Team FLARE, Abmarsch!"],
           ["Team FLARE ist verschwunden. Die Maschine ist verstummt."])
patch_existing_map(M, objs)

# ======================================================================= Kapitel Galactic: Sternenhoehle
M = "Sternenhoehle"; LY = "LAYOUT_STERNENHOEHLE"; HF = "FLAG_HIDE_ALLIANZ_GALACTIC"; G = GRUNT["Galactic"][3]
objs = [obj(G + "M", 14, 27, f"{M}_EventScript_AllianzRuepel1", "LEFT", 4, HF, "LOCALID_STERNENHOEHLE_GALACTIC_1", layout=LY),
        obj(G + "F", 17, 20, f"{M}_EventScript_AllianzRuepel2", "DOWN", 3, HF, "LOCALID_STERNENHOEHLE_GALACTIC_2", layout=LY),
        obj(G + "M", 16, 14, f"{M}_EventScript_AllianzRuepel3", "DOWN", 2, HF, "LOCALID_STERNENHOEHLE_GALACTIC_3", layout=LY),
        obj("OBJ_EVENT_GFX_DP_SATURN", 12, 8, f"{M}_EventScript_AllianzSaturn", "DOWN", 3, HF, "LOCALID_STERNENHOEHLE_SATURN", layout=LY),
        obj("OBJ_EVENT_GFX_DP_MARS", 18, 7, f"{M}_EventScript_AllianzMars", "DOWN", 0, HF, "LOCALID_STERNENHOEHLE_MARS", layout=LY)]
sight_trainer(M, "AllianzRuepel1", "GALACTIC_1", "Team GALACTIC erforscht diese Höhle. Verschwinde!",
              "Uaaah!", "Die Meteoriten hier speichern Energie aus dem All.")
sight_trainer(M, "AllianzRuepel2", "GALACTIC_2", "Halt! Commander SATURN sagt, hier kommt niemand durch!",
              "SATURN wird sauer sein…", "Mit den Meteoriten wird die HERZSPERRE unaufhaltsam!")
sight_trainer(M, "AllianzRuepel3", "GALACTIC_3", "Für eine neue Welt ohne Gefühle!",
              "Gefühle… sind lästig.", "Commander MARS ist ganz oben. Viel Glück. Nicht.")
sight_trainer(M, "AllianzSaturn", "SATURN", "Ich bin SATURN, Commander von Team GALACTIC. Bis hierher und nicht weiter.",
              "Hm. Bemerkenswert.", "MARS wird dich aufhalten. Oder auch nicht. Mir ist das gleich.")
boss_scene(M, "AllianzMars", "MARS", "FLAG_ALLIANZ_GALACTIC_DONE", HF, [o["local_id"] for o in objs],
           ["Ach, du bist das! Die anderen haben schon von dir erzählt.",
            "Wir holen die Energie der Meteoriten für die HERZSPERRE. ZYRUS will ein Herz ohne Gefühle erschaffen!",
            "Du störst! Ich mache das ganz schnell!"],
           ["Neeein! Ich hab verloren?!"],
           ["Na gut, die Meteoritenproben sind sowieso schon unterwegs.",
            "ZYRUS erwartet uns im NEBELRIFF, nördlich der Insel im Süden.",
            "Dort steht unsere gemeinsame Basis… und dort wartet LATIAS. Team GALACTIC, Rückzug!"],
           ["Team GALACTIC hat die Höhle verlassen."])
patch_existing_map(M, objs)

# ======================================================================= Ever Grande: police guard
d = jl("data/maps/EverGrandeCity/map.json")
d["object_events"] = [o for o in d["object_events"] if o["script"] != "EverGrandeCity_EventScript_AllianzWache"]
d["object_events"].append(obj("OBJ_EVENT_GFX_POLICEMAN", 18, 42, "EverGrandeCity_EventScript_AllianzWache", "DOWN", 0,
                              "FLAG_HIDE_LIGA_WACHE", layout="LAYOUT_EVER_GRANDE_CITY"))
js("data/maps/EverGrandeCity/map.json", d)
sub1("data/maps/EverGrandeCity/scripts.inc",
     "EverGrandeCity_OnTransition:\n\tcall_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather\n",
     "EverGrandeCity_OnTransition:\n\tcall Allianz_EventScript_SetzeFlags\n\tcall_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather\n")

# ======================================================================= new maps: Nebelriff + Allianzbasis
NEW = {}
NEW["Nebelriff"] = header("MAP_NEBELRIFF", "Nebelriff", "LAYOUT_NEBELRIFF", "MAPSEC_NEBELRIFF", "MAP_TYPE_OCEAN_ROUTE",
                          "MUS_ROUTE122", weather="WEATHER_FOG_HORIZONTAL",
                          connections=[{"map": "MAP_ROUTE137", "offset": 0, "direction": "down"}])
NEW["Nebelriff"]["warp_events"] = [warp(23, 21, "MAP_ALLIANZBASIS_EINGANG", 0, 1)]
NEW["Nebelriff"]["coord_events"] = [{"type": "trigger", "x": 23, "y": 22, "elevation": 1, "var": "VAR_TEMP_1",
                                     "var_value": "0", "script": "Nebelriff_EventScript_Sperre"}]
r137 = jl("data/maps/Route137/map.json")
r137["connections"] = [c for c in r137["connections"] if c["map"] != "MAP_NEBELRIFF"] + \
                      [{"map": "MAP_NEBELRIFF", "offset": 0, "direction": "up"}]
js("data/maps/Route137/map.json", r137)

E, LB, MH = "Allianzbasis_Eingang", "Allianzbasis_Labor", "Allianzbasis_Maschinenhalle"
LE, LL, LM = ("LAYOUT_AQUA_HIDEOUT_UNUSED_RUBY_MAP1", "LAYOUT_AQUA_HIDEOUT_UNUSED_RUBY_MAP2", "LAYOUT_AQUA_HIDEOUT_UNUSED_RUBY_MAP3")
for n, lay in ((E, LE), (LB, LL), (MH, LM)):
    NEW[n] = header("MAP_" + n.upper(), n, lay, "MAPSEC_NEBELRIFF", "MAP_TYPE_UNDERGROUND", "MUS_DP_GALACTIC_HQ",
                    scene="MAP_BATTLE_SCENE_AQUA", allow_escaping=False)
NEW[E]["warp_events"] = [warp(13, 27, "MAP_NEBELRIFF", 0, 1), warp(13, 1, "MAP_ALLIANZBASIS_LABOR", 0)]
# teleport pads come in pairs (same map); doors: (23,1) back to entrance, (29,1) on to the machine hall
NEW[LB]["warp_events"] = [warp(23, 1, "MAP_ALLIANZBASIS_EINGANG", 1), warp(29, 1, "MAP_ALLIANZBASIS_MASCHINENHALLE", 0),
                          warp(23, 5, "MAP_ALLIANZBASIS_LABOR", 3), warp(21, 14, "MAP_ALLIANZBASIS_LABOR", 2),
                          warp(21, 20, "MAP_ALLIANZBASIS_LABOR", 5), warp(16, 16, "MAP_ALLIANZBASIS_LABOR", 4),
                          warp(43, 19, "MAP_ALLIANZBASIS_LABOR", 7), warp(38, 11, "MAP_ALLIANZBASIS_LABOR", 6),
                          warp(41, 11, "MAP_ALLIANZBASIS_LABOR", 9), warp(39, 5, "MAP_ALLIANZBASIS_LABOR", 8)]
NEW[MH]["warp_events"] = [warp(18, 1, "MAP_ALLIANZBASIS_LABOR", 1),
                          warp(17, 13, "MAP_ALLIANZBASIS_MASCHINENHALLE", 2), warp(12, 13, "MAP_ALLIANZBASIS_MASCHINENHALLE", 1),
                          warp(2, 14, "MAP_ALLIANZBASIS_MASCHINENHALLE", 4), warp(31, 16, "MAP_ALLIANZBASIS_MASCHINENHALLE", 3)]

def gobj(team, sex, x, y, mapname, label, face, sight, lay):
    return obj(GRUNT[team][3] + sex, x, y, f"{mapname}_EventScript_{label}", face, sight, layout=lay)
GTXT = {"Plasma": ("Für die Befreiung aller Pokémon! Du kommst hier nicht weiter!", "Befreit… von meinem Sieg.",
                   "G-CIS sagt, die HERZSPERRE ist fast fertig."),
        "Flare": ("Team FLARE bewacht diesen Gang. Stylisch und gnadenlos!", "Total unschick!",
                  "FLORDELIS wird dich in der Maschinenhalle erwarten."),
        "Galactic": ("Team GALACTIC duldet keine Eindringlinge!", "Ich… habe verloren.",
                     "ZYRUS ist ganz hinten bei LATIAS. Du wirst ihn nie aufhalten.")}
def base_grunt(mapname, idx, team, sex, x, y, face, sight, lay):
    sight_trainer(mapname, f"Ruepel{idx}", f"BASIS_{idx}", *GTXT[team])
    return gobj(team, sex, x, y, mapname, f"Ruepel{idx}", face, sight, lay)

NEW[E]["object_events"] = [base_grunt(E, 1, "Plasma", "M", 8, 17, "RIGHT", 6, LE),
                           base_grunt(E, 2, "Galactic", "F", 19, 13, "LEFT", 6, LE),
                           base_grunt(E, 3, "Flare", "M", 8, 9, "RIGHT", 6, LE),
                           obj("OBJ_EVENT_GFX_ITEM_BALL", 3, 3, "Common_EventScript_FindItem", "DOWN", 0,
                               "FLAG_ITEM_ALLIANZBASIS_EXPERT_BELT", item="ITEM_EXPERT_BELT", layout=LE)]
NEW[LB]["object_events"] = [base_grunt(LB, 4, "Flare", "F", 19, 8, "RIGHT", 4, LL),
                            base_grunt(LB, 5, "Plasma", "F", 28, 16, "DOWN", 3, LL),
                            base_grunt(LB, 6, "Galactic", "M", 38, 19, "LEFT", 5, LL),
                            base_grunt(LB, 7, "Flare", "M", 41, 15, "DOWN", 3, LL),
                            base_grunt(LB, 8, "Galactic", "F", 36, 10, "RIGHT", 3, LL),
                            base_grunt(LB, 9, "Plasma", "M", 33, 3, "DOWN", 3, LL),
                            obj("OBJ_EVENT_GFX_ITEM_BALL", 13, 18, "Common_EventScript_FindItem", "DOWN", 0,
                                "FLAG_ITEM_ALLIANZBASIS_WEAKNESS_POLICY", item="ITEM_WEAKNESS_POLICY", layout=LL)]
NEW[MH]["object_events"] = [base_grunt(MH, 10, "Galactic", "M", 24, 7, "DOWN", 4, LM),
                            base_grunt(MH, 11, "Plasma", "F", 28, 11, "LEFT", 4, LM),
                            obj("OBJ_EVENT_GFX_DP_JUPITER", 17, 13, f"{MH}_EventScript_Jupiter", "UP", 0,
                                "FLAG_HIDE_ALLIANZ_JUPITER", "LOCALID_ALLIANZ_JUPITER", layout=LM),
                            obj("OBJ_EVENT_GFX_TEAM_PLASMA_GHETSIS", 2, 14, f"{MH}_EventScript_Duo", "DOWN", 0,
                                "FLAG_HIDE_ALLIANZ_GCIS", "LOCALID_ALLIANZ_GCIS", layout=LM),
                            obj("OBJ_EVENT_GFX_TEAM_FLARE_LYSANDER", 1, 15, f"{MH}_EventScript_Duo", "RIGHT", 0,
                                "FLAG_HIDE_ALLIANZ_GCIS", "LOCALID_ALLIANZ_FLORDELIS", layout=LM),
                            obj("OBJ_EVENT_GFX_TEAM_GALACTIC_CYRUS", 31, 18, f"{MH}_EventScript_Zyrus", "UP", 0,
                                "FLAG_ALLIANZ_BESIEGT", "LOCALID_ALLIANZ_ZYRUS", layout=LM),
                            obj("OBJ_EVENT_GFX_LATIAS", 30, 20, "0x0", "UP", 0, "FLAG_ALLIANZ_BESIEGT", "LOCALID_ALLIANZ_LATIAS", layout=LM)]

# --- Nebelriff barrier
SCR["Nebelriff"] = ("Nebelriff_EventScript_Sperre::\n"
    "\tgoto_if_unset FLAG_ALLIANZ_PLASMA_DONE, Nebelriff_EventScript_Blockiert\n"
    "\tgoto_if_unset FLAG_ALLIANZ_FLARE_DONE, Nebelriff_EventScript_Blockiert\n"
    "\tgoto_if_unset FLAG_ALLIANZ_GALACTIC_DONE, Nebelriff_EventScript_Blockiert\n\tend\n\n"
    "Nebelriff_EventScript_Blockiert::\n\tlockall\n\tmsgbox Nebelriff_Text_Kraftfeld, MSGBOX_DEFAULT\n\tclosemessage\n"
    "\tapplymovement LOCALID_PLAYER, Allianz_Movement_Zurueck\n\twaitmovement 0\n\treleaseall\n\tend\n\n")
say("Nebelriff", "Kraftfeld", "Ein seltsames Kraftfeld versperrt die Höhle…",
    "Es wird von woanders gespeist. Vielleicht aus PERLHAFEN, der BRANDUNGSGROTTE und der STERNENHÖHLE?")

# --- Maschinenhalle: Jupiter, Duo (Flordelis + G-Cis back to back), Zyrus + Latias
SCR[MH] = SCR.get(MH, "") + (
    f"{MH}_EventScript_Jupiter::\n\tlock\n\tfaceplayer\n\tmsgbox {MH}_Text_JupiterIntro, MSGBOX_DEFAULT\n"
    f"\ttrainerbattle_no_intro {C('JUPITER')}, {MH}_Text_JupiterDefeat\n\tmsgbox {MH}_Text_JupiterAfter, MSGBOX_DEFAULT\n"
    f"\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tremoveobject LOCALID_ALLIANZ_JUPITER\n\tsetflag FLAG_HIDE_ALLIANZ_JUPITER\n"
    f"\tfadescreen FADE_FROM_BLACK\n\trelease\n\tend\n\n"
    f"{MH}_EventScript_Duo::\n\tlock\n\tfaceplayer\n\tmsgbox {MH}_Text_DuoIntro, MSGBOX_DEFAULT\n"
    f"\tgoto_if_defeated {C('FLORDELIS_2')}, {MH}_EventScript_DuoGCis\n"
    f"\ttrainerbattle_no_intro {C('FLORDELIS_2')}, {MH}_Text_FlordelisDefeat\n"
    f"\tmsgbox {MH}_Text_DuoZwischen, MSGBOX_DEFAULT\n"
    f"{MH}_EventScript_DuoGCis::\n\ttrainerbattle_no_intro {C('GCIS_2')}, {MH}_Text_GCisDefeat\n"
    f"\tmsgbox {MH}_Text_DuoAfter, MSGBOX_DEFAULT\n\tclosemessage\n\tfadescreen FADE_TO_BLACK\n"
    f"\tremoveobject LOCALID_ALLIANZ_GCIS\n\tremoveobject LOCALID_ALLIANZ_FLORDELIS\n\tsetflag FLAG_HIDE_ALLIANZ_GCIS\n"
    f"\tfadescreen FADE_FROM_BLACK\n\trelease\n\tend\n\n"
    f"{MH}_EventScript_Zyrus::\n\tlock\n\tfaceplayer\n\tmsgbox {MH}_Text_ZyrusIntro, MSGBOX_DEFAULT\n"
    f"\ttrainerbattle_no_intro {C('ZYRUS')}, {MH}_Text_ZyrusDefeat\n\tmsgbox {MH}_Text_ZyrusAfter, MSGBOX_DEFAULT\n"
    f"\tclosemessage\n\tfadescreen FADE_TO_BLACK\n\tremoveobject LOCALID_ALLIANZ_ZYRUS\n\tfadescreen FADE_FROM_BLACK\n"
    f"\tmsgbox {MH}_Text_Frei, MSGBOX_DEFAULT\n\tplaymoncry SPECIES_LATIAS, CRY_MODE_NORMAL\n\twaitmoncry\n"
    f"\tmsgbox {MH}_Text_Dank, MSGBOX_DEFAULT\n\tgiveitem ITEM_SOUL_DEW\n\tclosemessage\n"
    f"\tapplymovement LOCALID_ALLIANZ_LATIAS, Allianz_Movement_LatiasFliegt\n\twaitmovement 0\n"
    f"\tremoveobject LOCALID_ALLIANZ_LATIAS\n\tsetflag FLAG_ALLIANZ_BESIEGT\n\tsetflag FLAG_HIDE_LIGA_WACHE\n"
    f"\tmsgbox {MH}_Text_Ende, MSGBOX_DEFAULT\n\tclosemessage\n"
    f"\twarp MAP_SOUTHERN_ISLAND_EXTERIOR, 15, 9\n\twaitstate\n\trelease\n\tend\n\n")
say(MH, "JupiterIntro", "Ich bin JUPITER, Commander von Team GALACTIC.",
    "Hinter mir liegt der Weg zur HERZSPERRE. Und du kommst hier nicht vorbei!")
say(MH, "JupiterDefeat", "Wie lästig…")
say(MH, "JupiterAfter", "Geh nur weiter. FLORDELIS und G-CIS werden dich zermalmen.")
say(MH, "DuoIntro", "FLORDELIS: Da bist du ja wieder.",
    "G-CIS: Diesmal gibt es keine Gnade! Wir kämpfen nacheinander gegen dich. Ohne Pause!")
say(MH, "FlordelisDefeat", "Schon wieder…?")
say(MH, "DuoZwischen", "G-CIS: Unfähiger Narr! Jetzt bin ich an der Reihe!")
say(MH, "GCisDefeat", "Neeeiiin! Nicht schon wieder!")
say(MH, "DuoAfter", "G-CIS: ZYRUS! Beende es! Versiegle das Herz von LATIAS!",
    "FLORDELIS: Unsere schöne Welt… sie zerbricht.")
say(MH, "ZyrusIntro", "Du bist also der Trainer, der unsere Pläne durchkreuzt.",
    "Sieh dir dieses LATIAS an. Sein Herz ist rein und voller Gefühle. Mit der HERZSPERRE versiegeln wir es.",
    "Ein Pokémon ohne Gefühle. Ein Werkzeug ohne Schwäche. Das ist die Welt, die ich erschaffe.",
    "Gefühle sind nur Hindernisse. Ich werde sie dir nehmen!")
say(MH, "ZyrusDefeat", "…Ich verstehe es nicht.")
say(MH, "ZyrusAfter", "Diese Kraft… sie kommt aus der Verbindung zu deinen Pokémon?",
    "Die Allianz ist am Ende. Doch eine Welt ohne Gefühle… die werde ich eines Tages erschaffen.")
say(MH, "Frei", "Die Maschine verstummt. Der Käfig öffnet sich. LATIAS ist frei!")
say(MH, "Dank", "LATIAS sieht dich dankbar an… Es lässt etwas Glänzendes zurück.")
say(MH, "Ende", "LATIAS ist davongeflogen.",
    "Die HERZSPERRE-Allianz ist zerschlagen! Die SIEGESSTRASSE ist wieder offen.")

# ======================================================================= shared script include
shared = ("@ Nyxthra: Herzsperre-Allianz - shared scripts (generated by tools/nyxthra_dev/build_allianz.py)\n\n"
    "Allianz_EventScript_SetzeFlags::\n"
    "\tsetflag FLAG_HIDE_ALLIANZ_PLASMA\n\tsetflag FLAG_HIDE_ALLIANZ_FLARE\n\tsetflag FLAG_HIDE_ALLIANZ_GALACTIC\n"
    "\tsetflag FLAG_HIDE_LIGA_WACHE\n"
    "\tgoto_if_unset FLAG_BADGE08_GET, Allianz_EventScript_Return\n"
    "\tgoto_if_set FLAG_ALLIANZ_BESIEGT, Allianz_EventScript_Return\n"
    "\tcall_if_unset FLAG_ALLIANZ_PLASMA_DONE, Allianz_EventScript_ZeigePlasma\n"
    "\tcall_if_unset FLAG_ALLIANZ_FLARE_DONE, Allianz_EventScript_ZeigeFlare\n"
    "\tcall_if_unset FLAG_ALLIANZ_GALACTIC_DONE, Allianz_EventScript_ZeigeGalactic\n"
    "\tgoto_if_set FLAG_SYS_GAME_CLEAR, Allianz_EventScript_Return\n"
    "\tclearflag FLAG_HIDE_LIGA_WACHE\n"
    "Allianz_EventScript_Return::\n\treturn\n\n"
    "Allianz_EventScript_ZeigePlasma::\n\tclearflag FLAG_HIDE_ALLIANZ_PLASMA\n\treturn\n\n"
    "Allianz_EventScript_ZeigeFlare::\n\tclearflag FLAG_HIDE_ALLIANZ_FLARE\n\treturn\n\n"
    "Allianz_EventScript_ZeigeGalactic::\n\tclearflag FLAG_HIDE_ALLIANZ_GALACTIC\n\treturn\n\n"
    "Allianz_EventScript_Fortschritt::\n"
    "\tgoto_if_unset FLAG_ALLIANZ_PLASMA_DONE, Allianz_EventScript_Return\n"
    "\tgoto_if_unset FLAG_ALLIANZ_FLARE_DONE, Allianz_EventScript_Return\n"
    "\tgoto_if_unset FLAG_ALLIANZ_GALACTIC_DONE, Allianz_EventScript_Return\n"
    "\tmsgbox Allianz_Text_AlleDrei, MSGBOX_DEFAULT\n\treturn\n\n"
    "EverGrandeCity_EventScript_AllianzWache::\n\tmsgbox Allianz_Text_Wache, MSGBOX_NPC\n\tend\n\n"
    "Allianz_Movement_Zurueck:\n\twalk_down\n\tstep_end\n\n"
    "Allianz_Movement_LatiasFliegt:\n\tface_up\n\tdelay_16\n\tfly_up\n\tstep_end\n\n"
    + NT.texts("", [("Allianz_Text_AlleDrei", box("Alle drei Teams wurden vertrieben!",
                        "Ihre Spuren führen ins NEBELRIFF, nördlich der Insel im Süden. Dort muss ihre Basis sein!")),
                    ("Allianz_Text_Wache", box("Halt! Die SIEGESSTRASSE ist vorerst gesperrt.",
                        "Im Süden, bei FLOSSBRUNN, sind Team PLASMA, Team FLARE und Team GALACTIC aufgetaucht.",
                        "Sie haben sich verbündet und arbeiten an etwas, das sie HERZSPERRE nennen.",
                        "Die Liga bittet alle starken Trainer um Hilfe. Man hat sie in PERLHAFEN, in der BRANDUNGSGROTTE "
                        "und in der STERNENHÖHLE gesehen."))]))
open("data/scripts/nyx_allianz.inc", "w").write(shared)

# ======================================================================= write new maps
for n, d in NEW.items():
    os.makedirs(f"data/maps/{n}", exist_ok=True); js(f"data/maps/{n}/map.json", d)
    open(f"data/maps/{n}/scripts.inc", "w").write(f"{n}_MapScripts::\n\t.byte 0\n\n" + SCR.get(n, "") + NT.texts("", TXT.get(n, [])))
mg = jl("data/maps/map_groups.json")
if "Nebelriff" not in mg["gMapGroup_TownsAndRoutes"]: mg["gMapGroup_TownsAndRoutes"].append("Nebelriff")
for n in (E, LB, MH):
    if n not in mg["gMapGroup_Dungeons"]: mg["gMapGroup_Dungeons"].append(n)
js("data/maps/map_groups.json", mg)
es = open("data/event_scripts.s").read()
anchor = '\t.include "data/maps/Route138/scripts.inc"\n'; assert anchor in es
add = "".join(f'\t.include "data/maps/{n}/scripts.inc"\n' for n in NEW if f"data/maps/{n}/scripts.inc" not in es)
es = es.replace(anchor, anchor + add)
if "data/scripts/nyx_allianz.inc" not in es:
    es = es.replace(anchor, anchor + '\t.include "data/scripts/nyx_allianz.inc"\n')
open("data/event_scripts.s", "w").write(es)

# ======================================================================= region map
rs = jl("src/data/region_map/region_map_sections.json")
if not any(s["id"] == "MAPSEC_NEBELRIFF" for s in rs["map_sections"]):
    i = next(k for k, s in enumerate(rs["map_sections"]) if s["id"] == "MAPSEC_PERLHAFEN")
    rs["map_sections"].insert(i + 1, {"id": "MAPSEC_NEBELRIFF", "name": "Nebelriff", "x": 12, "y": 12, "width": 3, "height": 2})
js("src/data/region_map/region_map_sections.json", rs)
lp = "src/data/region_map/region_map_layout.h"; lt = open(lp).read()
rows = re.findall(r"\{(MAPSEC_[^}]*)\}", lt); gridm = [[c.strip() for c in r.split(",")] for r in rows]
for y in (12, 13):
    for x in (12, 13, 14):
        assert gridm[y][x] in ("MAPSEC_NONE", "MAPSEC_NEBELRIFF"), (x, y, gridm[y][x]); gridm[y][x] = "MAPSEC_NEBELRIFF"
it = iter(gridm); open(lp, "w").write(re.sub(r"\{(MAPSEC_[^}]*)\}", lambda _m: "{" + ", ".join(next(it)) + "}", lt))

# ======================================================================= wild Pokemon on the Nebelriff (water only)
we = jl("src/data/wild_encounters.json"); encs = we["wild_encounter_groups"][0]["encounters"]
cnt = Counter(m["species"][8:] for g in we["wild_encounter_groups"] for e in g.get("encounters", [])
              for c in ("land_mons", "water_mons", "rock_smash_mons", "fishing_mons") for m in e.get(c, {}).get("mons", []))
rnd = random.Random(139)
def pick(levels):
    out = []
    for lo, hi in levels:
        c = [k for k, v in P.items() if "TYPE_WATER" in v["types"] and k not in out and not pool.level_problems(P, k, lo, hi)]
        c.sort(key=lambda k: (cnt[k], rnd.random())); out.append(c[0]); cnt[c[0]] += 1
    return [{"min_level": lo, "max_level": hi, "species": "SPECIES_" + s} for s, (lo, hi) in zip(out, levels)]
encs[:] = [e for e in encs if e["base_label"] != "gNebelriff"]
encs.append({"map": "MAP_NEBELRIFF", "base_label": "gNebelriff",
             "water_mons": {"encounter_rate": 4, "mons": pick([(40, 44), (42, 46), (42, 46), (44, 48), (45, 49)])},
             "fishing_mons": {"encounter_rate": 30, "mons": pick([(32, 36), (32, 36), (36, 40), (36, 40), (36, 40),
                                                                   (42, 46), (42, 46), (42, 46), (44, 48), (46, 50)])}})
js("src/data/wild_encounters.json", we)
for c in ("water_mons", "fishing_mons"):
    print("Nebelriff", c, [(m["species"][8:], m["min_level"], m["max_level"]) for m in encs[-1][c]["mons"]])
print("fertig")
