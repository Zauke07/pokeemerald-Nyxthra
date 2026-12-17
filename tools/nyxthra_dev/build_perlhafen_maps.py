"""Nyxthra: wires up Route 138 and Perlhafen (maps, interiors, warps, heal location, region map,
wild Pokémon, trainers, NPC scripts). Run after build_perlhafen_layouts.py. Re-runnable."""
import json, os, re, random, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pool, nyx_trainers as nt

R = nt.R; os.chdir(R)
def jl(p): return json.load(open(p))
def js(p, d): open(p, "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")
def obj(gfx, x, y, script, move="MOVEMENT_TYPE_FACE_DOWN", elev=3, trainer=None, sight="0", flag="0", local_id=None, rx=0, ry=0):
    o = {"graphics_id": gfx, "x": x, "y": y, "elevation": elev, "movement_type": move, "movement_range_x": rx,
         "movement_range_y": ry, "trainer_type": trainer or "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": sight,
         "script": script, "flag": flag}
    if local_id: o = {"local_id": local_id, **o}
    return o
def warp(x, y, dest, wid, elev=0): return {"x": x, "y": y, "elevation": elev, "dest_map": dest, "dest_warp_id": str(wid)}
def sign(x, y, script): return {"type": "sign", "x": x, "y": y, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY", "script": script}
def header(mid, name, layout, sec, mtype, music, **kw):
    d = {"id": mid, "name": name, "layout": layout, "music": music, "region_map_section": sec, "requires_flash": False,
         "weather": kw.get("weather", "WEATHER_NONE"), "map_type": mtype,
         "allow_cycling": mtype != "MAP_TYPE_INDOOR", "allow_escaping": False,
         "allow_running": mtype != "MAP_TYPE_INDOOR", "show_map_name": mtype != "MAP_TYPE_INDOOR",
         "battle_scene": "MAP_BATTLE_SCENE_NORMAL", "connections": kw.get("connections"),
         "object_events": kw.get("objects", []), "warp_events": kw.get("warps", []),
         "coord_events": [], "bg_events": kw.get("bgs", []), "region": "REGION_HOENN"}
    return d
T = lambda prefix, pairs: nt.texts(prefix, pairs)
def mid(name):   # Perlhafen_PokemonCenter_1F -> MAP_PERLHAFEN_POKEMON_CENTER_1F (vanilla naming)
    return "MAP_" + re.sub(r"(?<=[a-z])(?=[A-Z])", "_", name).upper()

# ----------------------------------------------------------------- doors in Perlhafen (stamp origin + (1,3))
DOORS = {"PC": (10, 14), "MART": (24, 14), "HAUS_FISCHER": (5, 9), "HAUS_PERLE": (28, 8),
         "HAUS_TAUCHER": (28, 23), "HAFENMEISTER": (9, 24)}
INTERIORS = [  # name, layout, exit warps, door key
    ("Perlhafen_PokemonCenter_1F", "LAYOUT_LAVARIDGE_TOWN_POKEMON_CENTER_1F", [(6, 8), (7, 8)], "PC"),
    ("Perlhafen_Mart", "LAYOUT_MART", [(3, 7), (4, 7)], "MART"),
    ("Perlhafen_Fischerhaus", "LAYOUT_HOUSE2", [(3, 7), (4, 7)], "HAUS_FISCHER"),
    ("Perlhafen_Perlenhaus", "LAYOUT_HOUSE_WITH_BED", [(3, 7), (4, 7)], "HAUS_PERLE"),
    ("Perlhafen_Taucherhaus", "LAYOUT_HOUSE2", [(3, 7), (4, 7)], "HAUS_TAUCHER"),
    ("Perlhafen_Hafenmeisterei", "LAYOUT_HOUSE2", [(3, 7), (4, 7)], "HAFENMEISTER"),
]
door_idx = {k: i for i, k in enumerate(DOORS)}
city_warps = [warp(x, y, mid(n), 0) for (n, _, _, key) in INTERIORS for (k, (x, y)) in [(key, DOORS[key])]]

# ----------------------------------------------------------------- trainers on Route 138 (Lv. 44-48)
TR = [
 ("Lina", "Picnicker", "Picnicker", "Female", "Girl", "OBJ_EVENT_GFX_PICNICKER", [("Tropius", 44), ("Lilligant", 44), ("Jumpluff", 45)], (20, 9),
  ["Picknick auf der Perleninsel!\\n", "Störst du etwa meine Ruhe?"], ["Na gut, iss halt mit."], ["Die Beeren hier sind süßer als\\n", "irgendwo sonst."]),
 ("Timo", "Camper", "Camper", "Male", "Male", "OBJ_EVENT_GFX_CAMPER", [("Leavanny", 45), ("Scolipede", 45)], (31, 12),
  ["Ich zelte seit Wochen hier.\\n", "Neue Gegner gibt's selten!"], ["Wow, das hat sich gelohnt!"], ["Nachts glitzert der Strand.\\n", "Daher hat Perlhafen seinen Namen."]),
 ("Selma", "Beauty", "Beauty", "Female", "Girl", "OBJ_EVENT_GFX_BEAUTY", [("Florges", 46), ("Comfey", 45)], (16, 23),
  ["Die Insel ist so schön wie ich.\\n", "Fast jedenfalls."], ["Selbst meine Blumen\\n", "lassen die Köpfe hängen…"], ["In Perlhafen gibt es echte\\n", "Perlen zu kaufen. Teuer, aber schön!"]),
 ("Ruben", "Bug Catcher", "Bug Catcher", "Male", "Male", "OBJ_EVENT_GFX_BUG_CATCHER", [("Vikavolt", 47), ("Volcarona", 48)], (39, 21),
  ["Auf dieser Insel krabbeln Käfer,\\n", "die es sonst nirgends gibt!"], ["Meine Käfer… alle k.o.!"], ["Ganz im Süden der Insel soll ein\\n", "riesiger Käfer leben. Ich such ihn!"]),
]
trainers = [{"const": f"TRAINER_NYX_ROUTE138_{n.upper()}", "name": n, "cls": c, "pic": p, "gender": g, "music": mu, "mons": mons}
            for n, c, p, g, mu, gfx, mons, pos, *_ in TR]
print("Nyx-Trainer:", nt.add_trainers(trainers))

r138_objs, r138_scr, r138_txt = [], "", ""
for n, c, p, g, mu, gfx, mons, (x, y), intro, defeat, after in TR:
    s, t = nt.trainer_script("Route138", n, f"TRAINER_NYX_ROUTE138_{n.upper()}", intro, defeat, after)
    r138_scr += s; r138_txt += t
    r138_objs.append(obj(gfx, x, y, f"Route138_EventScript_{n}", "MOVEMENT_TYPE_LOOK_AROUND", trainer="TRAINER_TYPE_NORMAL", sight="4"))
r138_objs.append(obj("OBJ_EVENT_GFX_ITEM_BALL", 44, 7, "Common_EventScript_FindItem", "MOVEMENT_TYPE_LOOK_AROUND",
                     sight="ITEM_PP_MAX", flag="FLAG_ITEM_ROUTE138_PP_MAX"))

# ----------------------------------------------------------------- maps
maps = {}
maps["Route138"] = header("MAP_ROUTE138", "Route138", "LAYOUT_ROUTE138", "MAPSEC_ROUTE_138", "MAP_TYPE_ROUTE", "MUS_ROUTE119",
    weather="WEATHER_SUNNY",
    connections=[{"map": "MAP_ROUTE135", "offset": -40, "direction": "left"},
                 {"map": "MAP_PERLHAFEN", "offset": 0, "direction": "right"}],
    objects=r138_objs, bgs=[sign(12, 14, "Route138_EventScript_Schild")])
city_objs = [
    obj("OBJ_EVENT_GFX_SAILOR", 20, 30, "Perlhafen_EventScript_Matrose"),
    obj("OBJ_EVENT_GFX_MR_BRINEYS_BOAT", 20, 33, "0x0", elev=1),
    obj("OBJ_EVENT_GFX_FISHERMAN", 6, 30, "Perlhafen_EventScript_Angler", "MOVEMENT_TYPE_FACE_DOWN"),
    obj("OBJ_EVENT_GFX_WOMAN_5", 14, 17, "Perlhafen_EventScript_Frau", "MOVEMENT_TYPE_WANDER_AROUND", rx=2, ry=1),
    obj("OBJ_EVENT_GFX_BOY_1", 25, 26, "Perlhafen_EventScript_Junge", "MOVEMENT_TYPE_WANDER_AROUND", rx=2, ry=1),
    obj("OBJ_EVENT_GFX_OLD_MAN", 31, 16, "Perlhafen_EventScript_AlterMann", "MOVEMENT_TYPE_FACE_LEFT"),
]
maps["Perlhafen"] = header("MAP_PERLHAFEN", "Perlhafen", "LAYOUT_PERLHAFEN", "MAPSEC_PERLHAFEN", "MAP_TYPE_TOWN", "MUS_SLATEPORT",
    weather="WEATHER_SUNNY",
    connections=[{"map": "MAP_ROUTE138", "offset": 0, "direction": "left"}],
    objects=city_objs, warps=city_warps,
    bgs=[sign(16, 14, "Perlhafen_EventScript_Stadtschild"),
         sign(DOORS["PC"][0] + 1, DOORS["PC"][1], "Common_EventScript_ShowPokemonCenterSign"),
         sign(DOORS["MART"][0] + 1, DOORS["MART"][1], "Common_EventScript_ShowPokemartSign")])
interior_objs = {
    "Perlhafen_PokemonCenter_1F": [
        obj("OBJ_EVENT_GFX_NURSE", 7, 2, "Perlhafen_PokemonCenter_1F_EventScript_Nurse", local_id="LOCALID_PERLHAFEN_NURSE"),
        obj("OBJ_EVENT_GFX_WORKER_M", 1, 6, "Perlhafen_PokemonCenter_1F_EventScript_Treppe", "MOVEMENT_TYPE_FACE_RIGHT", elev=0),
        obj("OBJ_EVENT_GFX_SAILOR", 10, 6, "Perlhafen_PokemonCenter_1F_EventScript_Seemann", "MOVEMENT_TYPE_FACE_LEFT", elev=0)],
    "Perlhafen_Mart": [
        obj("OBJ_EVENT_GFX_MART_EMPLOYEE", 1, 3, "Perlhafen_Mart_EventScript_Verkaeufer", "MOVEMENT_TYPE_FACE_RIGHT"),
        obj("OBJ_EVENT_GFX_WOMAN_5", 8, 4, "Perlhafen_Mart_EventScript_Kundin", "MOVEMENT_TYPE_FACE_LEFT")],
    "Perlhafen_Fischerhaus": [obj("OBJ_EVENT_GFX_FISHERMAN", 4, 4, "Perlhafen_Fischerhaus_EventScript_Fischer")],
    "Perlhafen_Perlenhaus": [obj("OBJ_EVENT_GFX_WOMAN_5", 3, 4, "Perlhafen_Perlenhaus_EventScript_Sammlerin")],
    "Perlhafen_Taucherhaus": [obj("OBJ_EVENT_GFX_SAILOR", 4, 4, "Perlhafen_Taucherhaus_EventScript_Taucher")],
    "Perlhafen_Hafenmeisterei": [obj("OBJ_EVENT_GFX_OLD_MAN", 4, 4, "Perlhafen_Hafenmeisterei_EventScript_Hafenmeister")],
}
for i, (n, lay, exits, key) in enumerate(INTERIORS):
    maps[n] = header(mid(n), n, lay, "MAPSEC_PERLHAFEN", "MAP_TYPE_INDOOR",
                     "MUS_POKE_CENTER" if "Pokemon" in n else "MUS_POKE_MART" if "Mart" in n else "MUS_SLATEPORT",
                     objects=interior_objs[n], warps=[warp(x, y, "MAP_PERLHAFEN", i, elev=3 if "Pokemon" in n else 0) for x, y in exits])
for n, d in maps.items():
    os.makedirs(f"data/maps/{n}", exist_ok=True); js(f"data/maps/{n}/map.json", d)

# Route 135 -> Route 138
p = "data/maps/Route135/map.json"; d = jl(p)
d["connections"] = [c for c in d["connections"] if c["map"] != "MAP_ROUTE138"] + [{"map": "MAP_ROUTE138", "offset": 40, "direction": "right"}]
js(p, d)

# ----------------------------------------------------------------- scripts & texts
SCR = {}
SCR["Route138"] = "Route138_MapScripts::\n\t.byte 0\n\nRoute138_EventScript_Schild::\n\tmsgbox Route138_Text_Schild, MSGBOX_SIGN\n\tend\n\n" + \
    T("Route138_Text_", [("Schild", ["ROUTE 138\\n", "{RIGHT_ARROW} PERLHAFEN"])]) + "@ --- Trainer ---\n" + r138_scr + r138_txt
npc = lambda m, label: f"{m}_EventScript_{label}::\n\tmsgbox {m}_Text_{label}, MSGBOX_NPC\n\tend\n\n"
SCR["Perlhafen"] = ("Perlhafen_MapScripts::\n\t.byte 0\n\n"
    "Perlhafen_EventScript_Stadtschild::\n\tmsgbox Perlhafen_Text_Stadtschild, MSGBOX_SIGN\n\tend\n\n"
    + npc("Perlhafen", "Matrose") + npc("Perlhafen", "Angler") + npc("Perlhafen", "Frau") + npc("Perlhafen", "Junge") + npc("Perlhafen", "AlterMann")
    + T("Perlhafen_Text_", [
        ("Stadtschild", ["PERLHAFEN\\n", "Die Stadt, in der das Meer glitzert"]),
        ("Matrose", ["Das hier ist mein Boot. Noch fährt\\n", "es nirgendwohin, der Motor streikt.\\p",
                     "Aber irgendwann bringe ich Gäste\\n", "zu den Inseln im Westen!"]),
        ("Angler", ["Im Hafenbecken beißt fast immer\\n", "etwas. Probier's mal mit der Angel!"]),
        ("Frau", ["Willkommen in Perlhafen!\\p", "Früher haben hier alle nach Perlen\\n", "getaucht. Heute machen das nur noch\\l", "die Mutigsten."]),
        ("Junge", ["Mein Opa sagt, im Süden der Insel\\n", "gab es mal einen Leuchtturm.\\p", "Ich hab ihn aber noch nie gesehen."]),
        ("AlterMann", ["Seit Flossbrunn einen Weg durch die\\n", "Felsen hat, kommen wieder mehr\\l", "Reisende zu uns. Schön ist das!"])]))
SCR["Perlhafen_PokemonCenter_1F"] = ("Perlhafen_PokemonCenter_1F_MapScripts::\n"
    "\tmap_script MAP_SCRIPT_ON_TRANSITION, Perlhafen_PokemonCenter_1F_OnTransition\n"
    "\tmap_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume\n\t.byte 0\n\n"
    "Perlhafen_PokemonCenter_1F_OnTransition:\n\tsetrespawn HEAL_LOCATION_PERLHAFEN\n\tend\n\n"
    "Perlhafen_PokemonCenter_1F_EventScript_Nurse::\n\tsetvar VAR_0x800B, LOCALID_PERLHAFEN_NURSE\n"
    "\tcall Common_EventScript_PkmnCenterNurse\n\twaitmessage\n\twaitbuttonpress\n\trelease\n\tend\n\n"
    + npc("Perlhafen_PokemonCenter_1F", "Treppe") + npc("Perlhafen_PokemonCenter_1F", "Seemann")
    + T("Perlhafen_PokemonCenter_1F_Text_", [
        ("Treppe", ["Oben wird noch gebaut.\\n", "Da kann ich dich leider nicht hochlassen."]),
        ("Seemann", ["Nach Wochen auf See tut so ein\\n", "POKéMON-CENTER richtig gut!"])]))
SCR["Perlhafen_Mart"] = ("Perlhafen_Mart_MapScripts::\n\t.byte 0\n\n"
    "Perlhafen_Mart_EventScript_Verkaeufer::\n\tlock\n\tfaceplayer\n\tmessage gText_HowMayIServeYou\n\twaitmessage\n"
    "\tpokemart Perlhafen_Mart_Pokemart\n\tmsgbox gText_PleaseComeAgain, MSGBOX_DEFAULT\n\trelease\n\tend\n\n"
    "\t.align 2\nPerlhafen_Mart_Pokemart:\n" + "".join(f"\t.2byte {i}\n" for i in (
        "ITEM_ULTRA_BALL", "ITEM_DIVE_BALL", "ITEM_NET_BALL", "ITEM_LURE_BALL", "ITEM_HYPER_POTION", "ITEM_MAX_POTION",
        "ITEM_FULL_HEAL", "ITEM_REVIVE", "ITEM_MAX_REPEL", "ITEM_PEARL", "ITEM_BIG_PEARL")) + "\tpokemartlistend\n\n"
    + npc("Perlhafen_Mart", "Kundin")
    + T("Perlhafen_Mart_Text_", [("Kundin", ["Echte Perlen im Laden! Die Leute\\n", "vom Festland zahlen viel Geld dafür."])]))
for n, label, lines in (
    ("Perlhafen_Fischerhaus", "Fischer", ["Mit einer guten Angel holst du hier\\n", "Pokémon raus, die du sonst nirgends\\l", "an der Küste findest."]),
    ("Perlhafen_Perlenhaus", "Sammlerin", ["Ich sammle Perlen, seit ich denken\\n", "kann. Die schönsten liegen tief\\l", "unten, wo kaum jemand hintaucht."]),
    ("Perlhafen_Taucherhaus", "Taucher", ["Unter Wasser rund um die Insel gibt\\n", "es Höhlen. Eine leuchtet nachts wie\\l", "ein Sternenhimmel!"]),
    ("Perlhafen_Hafenmeisterei", "Hafenmeister", ["Ich bin der Hafenmeister.\\p", "Westlich von hier liegt eine kleine\\n", "Insel mit einem alten Tempel.\\p",
                                                    "Schiffe fahren da nur mit einem\\n", "besonderen Ticket hin. Surfer\\l", "kommen aber auch so hin!"])):
    SCR[n] = f"{n}_MapScripts::\n\t.byte 0\n\n" + npc(n, label) + T(f"{n}_Text_", [(label, lines)])
for n, s in SCR.items():
    open(f"data/maps/{n}/scripts.inc", "w").write(s)

# ----------------------------------------------------------------- registries
mg = jl("data/maps/map_groups.json")
for n in ("Route138", "Perlhafen"):
    if n not in mg["gMapGroup_TownsAndRoutes"]: mg["gMapGroup_TownsAndRoutes"].append(n)
for n, *_ in INTERIORS:
    if n not in mg["gMapGroup_IndoorPacifidlog"]: mg["gMapGroup_IndoorPacifidlog"].append(n)
js("data/maps/map_groups.json", mg)

es = open("data/event_scripts.s").read()
anchor = '\t.include "data/maps/Sternenhoehle/scripts.inc"\n'; assert anchor in es
add = "".join(f'\t.include "data/maps/{n}/scripts.inc"\n' for n in SCR if f'data/maps/{n}/scripts.inc' not in es)
es = es.replace(anchor, anchor + add); open("data/event_scripts.s", "w").write(es)

rs = jl("src/data/region_map/region_map_sections.json")
for s in rs["map_sections"]:
    if s["id"] == "MAPSEC_ROUTE_135": s["width"] = 1
for sid, nm, x, y, w, h in (("MAPSEC_ROUTE_138", "Route 138", 18, 12, 2, 1), ("MAPSEC_PERLHAFEN", "Perlhafen", 20, 12, 1, 2)):
    if not any(s["id"] == sid for s in rs["map_sections"]):
        rs["map_sections"].append({"id": sid, "name": nm, "x": x, "y": y, "width": w, "height": h})
js("src/data/region_map/region_map_sections.json", rs)
lp = "src/data/region_map/region_map_layout.h"; lt = open(lp).read()
rows = re.findall(r"\{(MAPSEC_[^}]*)\}", lt); grid = [[c.strip() for c in r.split(",")] for r in rows]
for y in range(11, 14): grid[y][18] = "MAPSEC_NONE"
grid[12][18] = grid[12][19] = "MAPSEC_ROUTE_138"
grid[12][20] = grid[13][20] = "MAPSEC_PERLHAFEN"
it = iter(grid); open(lp, "w").write(re.sub(r"\{(MAPSEC_[^}]*)\}", lambda _m: "{" + ", ".join(next(it)) + "}", lt))

hl = jl("src/data/heal_locations.json")
if not any(h["id"] == "HEAL_LOCATION_PERLHAFEN" for h in hl["heal_locations"]):
    hl["heal_locations"].append({"id": "HEAL_LOCATION_PERLHAFEN", "map": "MAP_PERLHAFEN", "x": DOORS["PC"][0],
                                 "y": DOORS["PC"][1] + 1, "respawn_map": "MAP_PERLHAFEN_POKEMON_CENTER_1F",
                                 "respawn_npc": "LOCALID_PERLHAFEN_NURSE"})
js("src/data/heal_locations.json", hl)

fl = open("include/constants/flags.h").read()
if "FLAG_ITEM_ROUTE138_PP_MAX" not in fl:
    fl, n = re.subn(r"#define FLAG_UNUSED_0x29F\s+0x29F\s*// Unused Flag", "#define FLAG_ITEM_ROUTE138_PP_MAX 0x29F // Nyxthra: Item-Ball", fl)
    assert n == 1
    open("include/constants/flags.h", "w").write(fl)

# ----------------------------------------------------------------- wild Pokémon
P = pool.build()
we = jl("src/data/wild_encounters.json"); encs = we["wild_encounter_groups"][0]["encounters"]
cnt = Counter(m["species"][8:] for g in we["wild_encounter_groups"] for e in g.get("encounters", [])
              for c in ("land_mons", "water_mons", "rock_smash_mons", "fishing_mons") for m in e.get(c, {}).get("mons", []))
rnd = random.Random(138)
def pick(types, levels, need_water=False):
    out = []
    for lo, hi in levels:
        c = [k for k, v in P.items() if any(t in v["types"] for t in types) and k not in out
             and (("TYPE_WATER" in v["types"]) if need_water else "TYPE_WATER" not in v["types"])
             and not pool.level_problems(P, k, lo, hi)]
        c.sort(key=lambda k: (cnt[k], rnd.random())); out.append(c[0]); cnt[c[0]] += 1
    return [{"min_level": lo, "max_level": hi, "species": "SPECIES_" + s} for s, (lo, hi) in zip(out, levels)]
land_lv = [(42 + i // 2, 44 + i // 2) for i in range(12)]
encs[:] = [e for e in encs if e["base_label"] not in ("gRoute138", "gPerlhafen")]
encs.append({"map": "MAP_ROUTE138", "base_label": "gRoute138", "land_mons": {"encounter_rate": 20,
             "mons": pick(["TYPE_GRASS", "TYPE_BUG", "TYPE_FLYING", "TYPE_FAIRY", "TYPE_NORMAL"], land_lv)}})
encs.append({"map": "MAP_PERLHAFEN", "base_label": "gPerlhafen",
             "water_mons": {"encounter_rate": 4, "mons": pick(["TYPE_WATER"], [(36, 40), (38, 42), (38, 42), (40, 44), (42, 46)], True)},
             "fishing_mons": {"encounter_rate": 30, "mons": pick(["TYPE_WATER"], [(30, 35), (30, 35), (34, 38), (34, 38), (34, 38),
                                                                                  (40, 44), (40, 44), (40, 44), (42, 46), (44, 48)], True)}})
js("src/data/wild_encounters.json", we)
for e in encs[-2:]:
    for c in ("land_mons", "water_mons", "fishing_mons"):
        if c in e: print(e["map"], c, [(m["species"][8:], m["min_level"], m["max_level"]) for m in e[c]["mons"]])
print("fertig")
