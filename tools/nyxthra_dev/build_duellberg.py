"""Nyxthra: Duellberg in the old Trainer Hill building on Route 111.

100 trainers in 10 areas of 10, level 10 -> 200. No healing inside an area; after each area a
rest room (heal, shop, PC, autosave). Losing sends you back to the lobby, healed, where you
pick any area you have reached. Trainer 100 is Brandon with six Regis at level 200.
Re-runnable: regenerates the trainers' parties, the three maps and their scripts."""
import json, os, re, random, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pool

R = pool.R; os.chdir(R)
def jl(p): return json.load(open(p))
def js(p, d): open(p, "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")
def texts(pairs):
    out = ""
    for label, lines in pairs:
        out += f"{label}:\n" + "".join(f'\t.string "{l}"\n' for l in lines[:-1]) + f'\t.string "{lines[-1]}$"\n\n'
    return out

rnd = random.Random(2000)
P = pool.build(); BST = pool.base_stat_totals()

# ------------------------------------------------------------------ trainer classes
# (class, pic, overworld gfx, gender, preferred types or None for "anything")
CLASSES = [
    ("Youngster", "Youngster", "YOUNGSTER", "M", ["TYPE_NORMAL", "TYPE_BUG", "TYPE_FLYING"]),
    ("Lass", "Lass", "LASS", "F", ["TYPE_NORMAL", "TYPE_FAIRY", "TYPE_GRASS"]),
    ("Bug Catcher", "Bug Catcher", "BUG_CATCHER", "M", ["TYPE_BUG"]),
    ("Camper", "Camper", "CAMPER", "M", ["TYPE_GROUND", "TYPE_GRASS", "TYPE_FIRE"]),
    ("Picnicker", "Picnicker", "PICNICKER", "F", ["TYPE_GRASS", "TYPE_FAIRY", "TYPE_NORMAL"]),
    ("Fisherman", "Fisherman", "FISHERMAN", "M", ["TYPE_WATER"]),
    ("Hiker", "Hiker", "HIKER", "M", ["TYPE_ROCK", "TYPE_GROUND"]),
    ("Black Belt", "Black Belt", "BLACK_BELT", "M", ["TYPE_FIGHTING"]),
    ("Psychic", "Psychic M", "PSYCHIC_M", "M", ["TYPE_PSYCHIC"]),
    ("Hex Maniac", "Hex Maniac", "HEX_MANIAC", "F", ["TYPE_GHOST", "TYPE_DARK"]),
    ("Beauty", "Beauty", "BEAUTY", "F", ["TYPE_FAIRY", "TYPE_ICE", "TYPE_WATER"]),
    ("Gentleman", "Gentleman", "GENTLEMAN", "M", ["TYPE_NORMAL", "TYPE_STEEL", "TYPE_FIRE"]),
    ("Rich Boy", "Rich Boy", "RICH_BOY", "M", ["TYPE_ELECTRIC", "TYPE_NORMAL"]),
    ("Ninja Boy", "Ninja Boy", "NINJA_BOY", "M", ["TYPE_POISON", "TYPE_DARK", "TYPE_BUG"]),
    ("Ruin Maniac", "Ruin Maniac", "MANIAC", "M", ["TYPE_ROCK", "TYPE_GROUND", "TYPE_GHOST"]),
    ("Pokefan", "Pokefan M", "POKEFAN_M", "M", ["TYPE_NORMAL", "TYPE_ELECTRIC", "TYPE_FAIRY"]),
    ("Pokefan", "Pokefan F", "POKEFAN_F", "F", ["TYPE_NORMAL", "TYPE_FAIRY", "TYPE_GRASS"]),
    ("Sailor", "Sailor", "SAILOR", "M", ["TYPE_WATER", "TYPE_FIGHTING"]),
    ("Expert", "Expert M", "EXPERT_M", "M", ["TYPE_FIGHTING", "TYPE_STEEL"]),
    ("Expert", "Expert F", "EXPERT_F", "F", ["TYPE_PSYCHIC", "TYPE_FAIRY"]),
    ("Dragon Tamer", "Dragon Tamer", "COOLTRAINER_M", "M", ["TYPE_DRAGON"]),
    ("Cooltrainer", "Cooltrainer M", "COOLTRAINER_M", "M", None),
    ("Cooltrainer", "Cooltrainer F", "COOLTRAINER_F", "F", None),
]
party_txt = open("src/data/trainers.party").read()
def music_for(cls):
    found = re.findall(rf"Class: {re.escape(cls)}\n(?:[^\n]*\n){{0,3}}?Music: ([^\n]+)", party_txt)
    return Counter(found).most_common(1)[0][0] if found else "Male"
NAMES_M = ("Lukas Finn Jonas Leon Noah Elias Paul Ben Felix Henri Emil Theo Anton Jakob Moritz Oskar Karl Max Leo Linus "
           "Mats Nico Till Jan Erik Lenny Fritz Ole Bastian Malte Arne Bruno Hannes Kilian Lasse Milan Rafael Silas Tom Vincent").split()
NAMES_F = ("Mia Emma Hanna Lea Lina Marie Ella Clara Ida Frieda Greta Lotta Mila Nora Paula Romy Sophie Thea Wilma Zoe "
           "Alma Anni Edda Fenja Hedi Ilse Jule Kira Lene Malu Nele Pia Rike Selma Tilda Ulla Vera Wiebke Yara Liv").split()
rnd.shuffle(NAMES_M); rnd.shuffle(NAMES_F)

ITEMS_HELD = ["Leftovers", "Sitrus Berry", "Lum Berry", "Life Orb", "Choice Scarf", "Choice Band", "Choice Specs",
              "Focus Sash", "Assault Vest", "Expert Belt", "Rocky Helmet", "Weakness Policy", "Muscle Band", "Wise Glasses"]

def level_of(n):            # n = 1..100
    return round(10 + (n - 1) * 190 / 99)

def target_bst(lv):
    return min(600, 250 + lv * 2.3)

usage = Counter()
def pick_team(lv, size, types):
    tgt = target_bst(lv)
    def ok(k, slack):
        v = P[k]; b = BST.get(k)
        if not b or v["min_level"] > lv: return False
        if v["evo_at"] is not None and lv > v["evo_at"] + 5: return False   # should have evolved by now
        return tgt - 70 - slack <= b <= tgt + 40 + slack
    team = []
    for want_type in (True, False):
        for slack in (0, 40, 80, 200):
            cands = [k for k in P if k not in team and ok(k, slack)
                     and (not want_type or not types or any(t in P[k]["types"] for t in types))]
            rnd.shuffle(cands); cands.sort(key=lambda k: usage[k])
            while cands and len(team) < size:
                k = cands.pop(0)
                # one member per evolution family per team
                if any(P.get(k, {}).get("parent") == x or P.get(x, {}).get("parent") == k
                       or k.split("_")[0] == x.split("_")[0] for x in team): continue
                team.append(k); usage[k] += 1
            if len(team) == size: return team
    return team

INTRO = ["Kampf {k} von 10! Bist du bereit?", "Ich bin {name}. Zeig mir, was du kannst!",
         "Hier oben zählt nur Stärke. Los geht's!", "Ich habe lange auf dich gewartet!",
         "Mein Team ist bereit. Und deins?", "Du kommst nicht an mir vorbei!",
         "Der Duellberg ist kein Spielplatz!", "Na gut, dann zeig mal her!",
         "Ich trainiere seit Jahren für diesen Kampf!", "Keine Gnade auf dem Duellberg!"]
DEFEAT = ["Nicht schlecht…", "Das hätte ich nicht gedacht!", "Du bist wirklich stark.", "Respekt!",
          "Ich muss wohl noch trainieren…", "Wow… einfach wow.", "Das war ein echter Kampf!", "Geh weiter, du hast es verdient."]

trainers = []; mi = fi = 0
for n in range(1, 101):
    area, step = (n - 1) // 10, (n - 1) % 10
    lv = level_of(n)
    if n == 100:
        trainers.append(dict(n=n, lv=200, name="Brandon", cls="Pyramid King", pic="Pyramid King Brandon",
            gfx="OBJ_EVENT_GFX_BRANDON", gender="Male", music="Intense", items="Full Restore / Full Restore / Full Restore / Full Restore",
            ivs=31, team=[("REGIROCK", "Leftovers"), ("REGICE", "Choice Specs"), ("REGISTEEL", "Rocky Helmet"),
                          ("REGIELEKI", "Life Orb"), ("REGIDRAGO", "Choice Band"), ("REGIGIGAS", "Weakness Policy")],
            intro=["Ich bin Brandon, der Pyramidenkönig.\\n", "Du hast 99 Trainer bezwungen.\\p",
                   "Doch hier endet dein Weg!\\n", "Meine Regis kennen keine Gnade!"],
            defeat=["Unglaublich…\\n", "Du hast den Duellberg bezwungen!"]))
        continue
    boss = step == 9
    cls, pic, gfx, g, types = rnd.choice(CLASSES)
    if boss: cls, pic, gfx, g, types = rnd.choice([c for c in CLASSES if c[0] in ("Cooltrainer", "Expert", "Dragon Tamer")])
    if g == "M": name = NAMES_M[mi % len(NAMES_M)]; mi += 1
    else: name = NAMES_F[fi % len(NAMES_F)]; fi += 1
    size = min(6, 2 + area // 2 + (2 if boss else 0))
    team = pick_team(lv, size, types)
    held = []
    for k in team:
        held.append(rnd.choice(ITEMS_HELD) if (area >= 5 or boss) and (boss or rnd.random() < 0.5) else None)
    items = None
    if boss: items = "Hyper Potion / Hyper Potion" if area < 5 else "Full Restore / Full Restore"
    intro = rnd.choice(INTRO).format(k=step + 1, name=name)
    if boss: intro = f"Ich bin {name}, Leiter von Bereich {area + 1}. Zeig, ob du weiter darfst!"
    trainers.append(dict(n=n, lv=lv, name=name, cls=cls, pic=pic, gfx="OBJ_EVENT_GFX_" + gfx,
                         gender="Male" if g == "M" else "Female", music=music_for(cls), items=items,
                         ivs=min(31, 8 + area * 3 + (4 if boss else 0)), team=list(zip(team, held)),
                         intro=[intro], defeat=[rnd.choice(DEFEAT)]))

def wrap(line, width=34):
    """Break one German sentence list into \\n / \\l lines for a message box."""
    words, rows, cur = line.split(), [], ""
    for w in words:
        if len(cur) + len(w) + (1 if cur else 0) > width: rows.append(cur); cur = w
        else: cur = (cur + " " + w) if cur else w
    rows.append(cur)
    out = []
    for i, r in enumerate(rows):
        sep = "" if i == len(rows) - 1 else ("\\n" if i % 2 == 0 else "\\p")
        out.append(r + sep)
    return out

# ------------------------------------------------------------------ trainers.party
party = open("src/data/trainers.party").read()
party = re.sub(r"\n*=== TRAINER_DUELLBERG_1 ===.*", "", party, flags=re.S).rstrip("\n")
blocks = []
for t in trainers:
    b = [f"=== TRAINER_DUELLBERG_{t['n']} ===", f"Name: {t['name']}", f"Class: {t['cls']}", f"Pic: {t['pic']}",
         f"Gender: {t['gender']}", f"Music: {t['music']}"]
    if t["items"]: b.append(f"Items: {t['items']}")
    b += ["Double Battle: No", "AI: Check Bad Move / Try To Faint / Check Viability"]
    for sp, item in t["team"]:
        iv = t["ivs"]
        b += ["", f"{sp} @ {item}" if item else sp, f"Level: {t['lv']}",
              f"IVs: {iv} HP / {iv} Atk / {iv} Def / {iv} SpA / {iv} SpD / {iv} Spe"]
    blocks.append("\n".join(b))
open("src/data/trainers.party", "w").write(party + "\n\n" + "\n\n".join(blocks) + "\n")

# ------------------------------------------------------------------ maps
def obj(gfx, x, y, script, move="MOVEMENT_TYPE_FACE_DOWN", local_id=None, flag="0", elev=3):
    o = {"graphics_id": gfx, "x": x, "y": y, "elevation": elev, "movement_type": move, "movement_range_x": 0,
         "movement_range_y": 0, "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
         "script": script, "flag": flag}
    return {"local_id": local_id, **o} if local_id else o
def header(mid, name, layout, objs, warps, bgs, music):
    return {"id": mid, "name": name, "layout": layout, "music": music, "region_map_section": "MAPSEC_TRAINER_HILL",
            "requires_flash": False, "weather": "WEATHER_NONE", "map_type": "MAP_TYPE_INDOOR", "allow_cycling": False,
            "allow_escaping": False, "allow_running": True, "show_map_name": False, "battle_scene": "MAP_BATTLE_SCENE_NORMAL",
            "connections": None, "object_events": objs, "warp_events": warps, "coord_events": [], "bg_events": bgs,
            "region": "REGION_HOENN"}
PC_BG = {"type": "sign", "x": 8, "y": 10, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_NORTH", "script": "EventScript_PC"}
def lobby_like(name, mid, guide_script, extra):
    p = name
    return header(mid, name, "LAYOUT_TRAINER_HILL_ENTRANCE", [
        obj("OBJ_EVENT_GFX_TEALA", 9, 8, guide_script, local_id=f"LOCALID_{p.upper()}_BETREUER"),
        obj("OBJ_EVENT_GFX_NURSE", 4, 9, f"{p}_EventScript_Schwester", local_id=f"LOCALID_{p.upper()}_NURSE"),
        obj("OBJ_EVENT_GFX_MART_EMPLOYEE", 14, 9, f"{p}_EventScript_Verkaeufer")] + extra,
        [{"x": 9, "y": 16, "elevation": 3, "dest_map": "MAP_ROUTE111" if p == "Duellberg_Halle" else "MAP_DUELLBERG_HALLE",
          "dest_warp_id": "4" if p == "Duellberg_Halle" else "0"},
         {"x": 10, "y": 16, "elevation": 3, "dest_map": "MAP_ROUTE111" if p == "Duellberg_Halle" else "MAP_DUELLBERG_HALLE",
          "dest_warp_id": "4" if p == "Duellberg_Halle" else "0"}],
        [PC_BG], "MUS_B_TOWER_RS")
maps = {
    "Duellberg_Halle": lobby_like("Duellberg_Halle", "MAP_DUELLBERG_HALLE", "Duellberg_Halle_EventScript_Empfang",
        [obj("OBJ_EVENT_GFX_GIRL_3", 5, 14, "Duellberg_Halle_EventScript_Maedchen", "MOVEMENT_TYPE_FACE_RIGHT"),
         obj("OBJ_EVENT_GFX_MAN_3", 14, 15, "Duellberg_Halle_EventScript_Mann", "MOVEMENT_TYPE_FACE_LEFT")]),
    "Duellberg_Ruheraum": lobby_like("Duellberg_Ruheraum", "MAP_DUELLBERG_RUHERAUM", "Duellberg_Ruheraum_EventScript_Betreuer", []),
    "Duellberg_Arena": header("MAP_DUELLBERG_ARENA", "Duellberg_Arena", "LAYOUT_BATTLE_FRONTIER_BATTLE_TOWER_BATTLE_ROOM",
        [obj("OBJ_EVENT_GFX_VAR_0", 4, 2, "0x0", local_id="LOCALID_DUELLBERG_GEGNER", flag="FLAG_TEMP_11")], [], [], "MUS_B_TOWER"),
}
for n, d in maps.items():
    os.makedirs(f"data/maps/{n}", exist_ok=True); js(f"data/maps/{n}/map.json", d)

# ------------------------------------------------------------------ scripts
MART = ["ITEM_ULTRA_BALL", "ITEM_HYPER_POTION", "ITEM_MAX_POTION", "ITEM_FULL_RESTORE", "ITEM_FULL_HEAL", "ITEM_REVIVE",
        "ITEM_MAX_REVIVE", "ITEM_ETHER", "ITEM_MAX_ETHER", "ITEM_ELIXIR", "ITEM_MAX_ELIXIR", "ITEM_X_ATTACK", "ITEM_X_DEFENSE",
        "ITEM_X_SP_ATK", "ITEM_X_SP_DEF", "ITEM_X_SPEED", "ITEM_X_ACCURACY", "ITEM_DIRE_HIT", "ITEM_GUARD_SPEC"]
# first-clear rewards for areas 1-9 (area 10 = Brandon: Master Ball + shiny)
REWARDS = [("ITEM_HYPER_POTION", 5), ("ITEM_RARE_CANDY", 3), ("ITEM_PP_UP", 3), ("ITEM_ABILITY_CAPSULE", 1),
           ("ITEM_EXP_CANDY_XL", 5), ("ITEM_BOTTLE_CAP", 3), ("ITEM_PP_MAX", 3), ("ITEM_GOLD_BOTTLE_CAP", 1),
           ("ITEM_ABILITY_PATCH", 1)]
SHINY = ("givemon SPECIES_KOMMO_O, 100, ball=ITEM_CHERISH_BALL, nature=NATURE_JOLLY, hpEv=4, atkEv=252, speedEv=252, "
         "hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_DRAGON_DANCE, "
         "move2=MOVE_CLOSE_COMBAT, move3=MOVE_SCALE_SHOT, move4=MOVE_IRON_HEAD, shinyMode=SHINY_MODE_ALWAYS")
def common_npcs(p):
    return (f"{p}_EventScript_Schwester::\n\tsetvar VAR_0x800B, LOCALID_{p.upper()}_NURSE\n"
            f"\tcall Common_EventScript_PkmnCenterNurse\n\twaitmessage\n\twaitbuttonpress\n\trelease\n\tend\n\n"
            f"{p}_EventScript_Verkaeufer::\n\tlock\n\tfaceplayer\n\tmessage gText_HowMayIServeYou\n\twaitmessage\n"
            f"\tpokemart Duellberg_Pokemart\n\tmsgbox gText_PleaseComeAgain, MSGBOX_DEFAULT\n\trelease\n\tend\n\n")

halle = ("Duellberg_Halle_MapScripts::\n"
    "\tmap_script MAP_SCRIPT_ON_TRANSITION, Duellberg_Halle_OnTransition\n"
    "\tmap_script MAP_SCRIPT_ON_FRAME_TABLE, Duellberg_Halle_OnFrame\n\t.byte 0\n\n"
    "Duellberg_Halle_OnTransition:\n\tclearflag FLAG_DUELLBERG_ACTIVE\n\tend\n\n"
    "Duellberg_Halle_OnFrame:\n"
    "\tmap_script_2 VAR_DUELLBERG_RESULT, 1, Duellberg_Halle_EventScript_Verloren\n"
    "\tmap_script_2 VAR_DUELLBERG_RESULT, 3, Duellberg_Halle_EventScript_Bezwungen\n\t.2byte 0\n\n"
    "Duellberg_Halle_EventScript_Verloren::\n\tlockall\n\tsetvar VAR_DUELLBERG_RESULT, 0\n\tspecial HealPlayerParty\n"
    "\tmsgbox Duellberg_Halle_Text_Verloren, MSGBOX_DEFAULT\n\tgoto Duellberg_Halle_EventScript_Auswahl\n\n"
    "Duellberg_Halle_EventScript_Bezwungen::\n\tlockall\n\tsetvar VAR_DUELLBERG_RESULT, 0\n\tspecial HealPlayerParty\n"
    "\tmsgbox Duellberg_Halle_Text_Bezwungen, MSGBOX_DEFAULT\n"
    "\tgoto_if_set FLAG_DUELLBERG_CHAMPION, Duellberg_Halle_EventScript_ShinyPruefen\n"
    "\tsetflag FLAG_DUELLBERG_CHAMPION\n\tgiveitem ITEM_MASTER_BALL\n"
    "\tmsgbox Duellberg_Halle_Text_Belohnung, MSGBOX_DEFAULT\n"
    "Duellberg_Halle_EventScript_ShinyPruefen::\n"
    "\tcall_if_unset FLAG_DUELLBERG_SHINY, Duellberg_Halle_EventScript_Shiny\n"
    "Duellberg_Halle_EventScript_Ende::\n\treleaseall\n\tend\n\n"
    "Duellberg_Halle_EventScript_Shiny::\n\tbufferspeciesname STR_VAR_1, SPECIES_KOMMO_O\n"
    "\tmsgbox Duellberg_Halle_Text_ShinyIntro, MSGBOX_DEFAULT\n"
    f"\t{SHINY}\n"
    "\tgoto_if_eq VAR_RESULT, MON_CANT_GIVE, Duellberg_Halle_EventScript_ShinyKeinPlatz\n"
    "\tcopyvar VAR_0x8005, VAR_RESULT\n\tsetflag FLAG_DUELLBERG_SHINY\n"
    "\tplayfanfare MUS_OBTAIN_ITEM\n\tmessage Duellberg_Halle_Text_ShinyErhalten\n\twaitmessage\n\twaitfanfare\n"
    "\tgoto_if_ne VAR_0x8005, MON_GIVEN_TO_PC, Duellberg_Halle_EventScript_ShinyFertig\n"
    "\tmsgbox Duellberg_Halle_Text_ShinyPC, MSGBOX_DEFAULT\n\treturn\n"
    "Duellberg_Halle_EventScript_ShinyFertig::\n\twaitbuttonpress\n\treturn\n"
    "Duellberg_Halle_EventScript_ShinyKeinPlatz::\n\tmsgbox Duellberg_Halle_Text_ShinyKeinPlatz, MSGBOX_DEFAULT\n\treturn\n\n"
    "Duellberg_Halle_EventScript_Empfang::\n\tlockall\n\tfaceplayer\n"
    "\tgoto_if_unset FLAG_DUELLBERG_CHAMPION, Duellberg_Halle_EventScript_EmpfangNormal\n"
    "\tcall_if_unset FLAG_DUELLBERG_SHINY, Duellberg_Halle_EventScript_Shiny\n"
    "Duellberg_Halle_EventScript_EmpfangNormal::\n"
    "\tmsgbox Duellberg_Halle_Text_Willkommen, MSGBOX_DEFAULT\n"
    "Duellberg_Halle_EventScript_Auswahl::\n\tmessage Duellberg_Halle_Text_WelcherBereich\n\twaitmessage\n")
for a in range(10):
    halle += f"\tdynmultipush Duellberg_Text_Bereich{a + 1}, {a}\n"
    if a < 9: halle += f"\tgoto_if_lt VAR_DUELLBERG_CLEARED, {a + 1}, Duellberg_Halle_EventScript_AuswahlEnde\n"
halle += ("Duellberg_Halle_EventScript_AuswahlEnde::\n\tdynmultipush Duellberg_Text_Abbrechen, 10\n"
    "\tdynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n"
    "\tgoto_if_eq VAR_RESULT, 10, Duellberg_Halle_EventScript_Abbruch\n"
    "\tgoto_if_eq VAR_RESULT, MULTI_B_PRESSED, Duellberg_Halle_EventScript_Abbruch\n"
    "\tcopyvar VAR_DUELLBERG_AREA, VAR_RESULT\n\tsetvar VAR_DUELLBERG_STEP, 0\n"
    "\tmsgbox Duellberg_Halle_Text_LosGehts, MSGBOX_DEFAULT\n\tclosemessage\n"
    "\tspecial HealPlayerParty\n\tsetflag FLAG_DUELLBERG_ACTIVE\n"
    "\twarp MAP_DUELLBERG_ARENA, 4, 6\n\twaitstate\n\treleaseall\n\tend\n\n"
    "Duellberg_Halle_EventScript_Abbruch::\n\tmsgbox Duellberg_Halle_Text_Abbruch, MSGBOX_DEFAULT\n\treleaseall\n\tend\n\n"
    "Duellberg_Halle_EventScript_Maedchen::\n\tmsgbox Duellberg_Halle_Text_Maedchen, MSGBOX_NPC\n\tend\n\n"
    "Duellberg_Halle_EventScript_Mann::\n\tmsgbox Duellberg_Halle_Text_Mann, MSGBOX_NPC\n\tend\n\n"
    + common_npcs("Duellberg_Halle")
    + "\t.align 2\nDuellberg_Pokemart:\n" + "".join(f"\t.2byte {i}\n" for i in MART) + "\tpokemartlistend\n\n"
    + texts([(f"Duellberg_Text_Bereich{a + 1}", [f"Bereich {a + 1} (Lv. {level_of(a * 10 + 1)}-{level_of(a * 10 + 10) if a < 9 else 200})"]) for a in range(10)]
            + [("Duellberg_Text_Abbrechen", ["Abbrechen"]),
               ("Duellberg_Halle_Text_Willkommen", ["Willkommen am DUELLBERG!\\p",
                   "100 Trainer warten in 10 Bereichen\\n", "auf dich, von Lv. 10 bis Lv. 200.\\p",
                   "Innerhalb eines Bereichs wird nicht\\n", "geheilt und nicht gespeichert.\\p",
                   "Nach jedem Bereich kommst du in den\\n", "Ruheraum. Dort wird automatisch\\l", "gespeichert.\\p",
                   "Verlierst du, bringen wir dich zurück\\n", "hierher und heilen dein Team."]),
               ("Duellberg_Halle_Text_WelcherBereich", ["Welchen Bereich möchtest du\\n", "herausfordern?"]),
               ("Duellberg_Halle_Text_LosGehts", ["Dann los! Viel Erfolg da oben!"]),
               ("Duellberg_Halle_Text_Abbruch", ["Komm wieder, wenn du bereit bist!"]),
               ("Duellberg_Halle_Text_Verloren", ["Das war wohl zu viel…\\p", "Dein Team wurde wieder geheilt.\\n",
                   "Möchtest du es noch einmal versuchen?"]),
               ("Duellberg_Halle_Text_Bezwungen", ["Unfassbar! Du hast Brandon\\n", "besiegt und den DUELLBERG\\l", "bezwungen!\\p",
                   "Dein Name wird hier für immer\\n", "in Erinnerung bleiben!"]),
               ("Duellberg_Halle_Text_Belohnung", ["Als Belohnung bekommst du diesen\\n", "MEISTERBALL. Du hast ihn verdient!"]),
               ("Duellberg_Halle_Text_ShinyIntro", ["Und das ist noch nicht alles!\\p", "Nimm dieses ganz besondere\\n",
                   "{STR_VAR_1} mit. Es hat perfekte Werte\\l", "und schimmert in seltenen Farben!"]),
               ("Duellberg_Halle_Text_ShinyErhalten", ["{PLAYER} erhält ein schillerndes\\n", "{STR_VAR_1}!"]),
               ("Duellberg_Halle_Text_ShinyPC", ["Dein Team ist voll, darum wurde\\n", "{STR_VAR_1} auf den PC geschickt."]),
               ("Duellberg_Halle_Text_ShinyKeinPlatz", ["Oh, du hast gar keinen Platz mehr,\\n",
                   "nicht mal auf dem PC!\\p", "Mach Platz und sprich mich dann\\n", "wieder an."]),
               ("Duellberg_Halle_Text_Maedchen", ["Ich bin bis Bereich 3 gekommen.\\n", "Danach hatten alle Gegner\\l", "Pokémon auf Lv. 60!"]),
               ("Duellberg_Halle_Text_Mann", ["Ganz oben soll Brandon warten,\\n", "der Pyramidenkönig.\\p",
                   "Seine Pokémon sollen Lv. 200\\n", "haben. Wahnsinn!"])]))

ruhe = ("Duellberg_Ruheraum_MapScripts::\n"
    "\tmap_script MAP_SCRIPT_ON_TRANSITION, Duellberg_Ruheraum_OnTransition\n"
    "\tmap_script MAP_SCRIPT_ON_FRAME_TABLE, Duellberg_Ruheraum_OnFrame\n\t.byte 0\n\n"
    "Duellberg_Ruheraum_OnTransition:\n\tsetflag FLAG_DUELLBERG_ACTIVE\n\tend\n\n"
    "Duellberg_Ruheraum_OnFrame:\n\tmap_script_2 VAR_DUELLBERG_RESULT, 2, Duellberg_Ruheraum_EventScript_Ankunft\n\tmap_script_2 VAR_DUELLBERG_RESULT, 4, Duellberg_Ruheraum_EventScript_Ankunft\n\t.2byte 0\n\n"
    "Duellberg_Ruheraum_EventScript_Ankunft::\n\tlockall\n\tcopyvar VAR_0x8005, VAR_DUELLBERG_RESULT\n\tsetvar VAR_DUELLBERG_RESULT, 0\n"
    "\tcopyvar VAR_0x8004, VAR_DUELLBERG_AREA\n\taddvar VAR_0x8004, 1\n\tbuffernumberstring STR_VAR_1, VAR_0x8004\n"
    "\tmsgbox Duellberg_Ruheraum_Text_Geschafft, MSGBOX_DEFAULT\n"
    "\tcall_if_eq VAR_0x8005, 4, Duellberg_Ruheraum_EventScript_Belohnung\n"
    "\tmsgbox Duellberg_Ruheraum_Text_Speichern, MSGBOX_DEFAULT\n\tcallnative Duellberg_AutoSave\n"
    "\tmsgbox Duellberg_Ruheraum_Text_Gespeichert, MSGBOX_DEFAULT\n\treleaseall\n\tend\n\n"
    "Duellberg_Ruheraum_EventScript_Betreuer::\n\tlockall\n\tfaceplayer\n"
    "\tcopyvar VAR_0x8004, VAR_DUELLBERG_AREA\n\taddvar VAR_0x8004, 2\n\tbuffernumberstring STR_VAR_1, VAR_0x8004\n"
    "\tmsgbox Duellberg_Ruheraum_Text_Weiter, MSGBOX_YESNO\n"
    "\tgoto_if_eq VAR_RESULT, NO, Duellberg_Ruheraum_EventScript_Zurueck\n"
    "\taddvar VAR_DUELLBERG_AREA, 1\n\tsetvar VAR_DUELLBERG_STEP, 0\n"
    "\tmsgbox Duellberg_Halle_Text_LosGehts, MSGBOX_DEFAULT\n\tclosemessage\n"
    "\twarp MAP_DUELLBERG_ARENA, 4, 6\n\twaitstate\n\treleaseall\n\tend\n\n"
    "Duellberg_Ruheraum_EventScript_Zurueck::\n\tmsgbox Duellberg_Ruheraum_Text_Zurueck, MSGBOX_YESNO\n"
    "\tgoto_if_eq VAR_RESULT, NO, Duellberg_Halle_EventScript_Ende\n\tclosemessage\n"
    "\twarp MAP_DUELLBERG_HALLE, 9, 10\n\twaitstate\n\treleaseall\n\tend\n\n"
    + "Duellberg_Ruheraum_EventScript_Belohnung::\n\tmsgbox Duellberg_Ruheraum_Text_Belohnung, MSGBOX_DEFAULT\n"
    + "\tswitch VAR_DUELLBERG_AREA\n" + "".join(f"\tcase {a}, Duellberg_Ruheraum_EventScript_Belohnung{a + 1}\n" for a in range(9))
    + "\treturn\n\n"
    + "".join(f"Duellberg_Ruheraum_EventScript_Belohnung{a + 1}::\n\tgiveitem {it}, {q}\n\treturn\n\n" for a, (it, q) in enumerate(REWARDS))
    + common_npcs("Duellberg_Ruheraum")
    + texts([("Duellberg_Ruheraum_Text_Geschafft", ["Glückwunsch! Bereich {STR_VAR_1}\\n", "ist geschafft!"]),
             ("Duellberg_Ruheraum_Text_Belohnung", ["Das war dein erster Sieg in diesem\\n", "Bereich. Hier, deine Belohnung!"]),
             ("Duellberg_Ruheraum_Text_Speichern", ["Ich speichere deinen Fortschritt…"]),
             ("Duellberg_Ruheraum_Text_Gespeichert", ["Gespeichert! Ruh dich aus, heile dein\\n", "Team und kauf ein, was du brauchst."]),
             ("Duellberg_Ruheraum_Text_Weiter", ["Weiter mit Bereich {STR_VAR_1}?"]),
             ("Duellberg_Ruheraum_Text_Zurueck", ["Möchtest du zurück in die\\n", "Eingangshalle?"])]))

arena = ("Duellberg_Arena_MapScripts::\n"
    "\tmap_script MAP_SCRIPT_ON_TRANSITION, Duellberg_Arena_OnTransition\n"
    "\tmap_script MAP_SCRIPT_ON_FRAME_TABLE, Duellberg_Arena_OnFrame\n\t.byte 0\n\n"
    "Duellberg_Arena_OnTransition:\n\tsetflag FLAG_TEMP_11\n\tsetflag FLAG_DUELLBERG_ACTIVE\n\tend\n\n"
    "Duellberg_Arena_OnFrame:\n\tmap_script_2 VAR_TEMP_0, 0, Duellberg_Arena_EventScript_Start\n\t.2byte 0\n\n"
    "Duellberg_Arena_EventScript_Start::\n\tlockall\n\tsetvar VAR_TEMP_0, 1\n"
    "\tapplymovement LOCALID_PLAYER, Common_Movement_FaceUp\n\twaitmovement 0\n"
    "\tcopyvar VAR_0x8004, VAR_DUELLBERG_AREA\n\taddvar VAR_0x8004, 1\n\tbuffernumberstring STR_VAR_1, VAR_0x8004\n"
    "\tmsgbox Duellberg_Arena_Text_Start, MSGBOX_DEFAULT\n"
    "Duellberg_Arena_EventScript_Schleife::\n\tcall Duellberg_Arena_EventScript_Kampf\n"
    "\tspecialvar VAR_RESULT, GetBattleOutcome\n"
    "\tgoto_if_ne VAR_RESULT, B_OUTCOME_WON, Duellberg_Arena_EventScript_Verloren\n"
    "\tcall Duellberg_Arena_EventScript_GegnerWeg\n\taddvar VAR_DUELLBERG_STEP, 1\n"
    "\tgoto_if_ge VAR_DUELLBERG_STEP, 10, Duellberg_Arena_EventScript_Geschafft\n"
    "\tcopyvar VAR_0x8004, VAR_DUELLBERG_STEP\n\taddvar VAR_0x8004, 1\n\tbuffernumberstring STR_VAR_1, VAR_0x8004\n"
    "\tmsgbox Duellberg_Arena_Text_Naechster, MSGBOX_DEFAULT\n\tgoto Duellberg_Arena_EventScript_Schleife\n\n"
    "Duellberg_Arena_EventScript_Verloren::\n\tcall Duellberg_Arena_EventScript_GegnerWeg\n"
    "\tmsgbox Duellberg_Arena_Text_Verloren, MSGBOX_DEFAULT\n\tsetvar VAR_DUELLBERG_RESULT, 1\n"
    "\tclearflag FLAG_DUELLBERG_ACTIVE\n\twarp MAP_DUELLBERG_HALLE, 9, 10\n\twaitstate\n\treleaseall\n\tend\n\n"
    "Duellberg_Arena_EventScript_Geschafft::\n\tcopyvar VAR_0x8004, VAR_DUELLBERG_AREA\n\taddvar VAR_0x8004, 1\n"
    "\tgoto_if_le VAR_0x8004, VAR_DUELLBERG_CLEARED, Duellberg_Arena_EventScript_SchonGeschafft\n"
    "\tcopyvar VAR_DUELLBERG_CLEARED, VAR_0x8004\n"
    "\tgoto_if_eq VAR_DUELLBERG_AREA, 9, Duellberg_Arena_EventScript_Bezwungen\n"
    "\tsetvar VAR_DUELLBERG_RESULT, 4\n\tgoto Duellberg_Arena_EventScript_ZumRuheraum\n"
    "Duellberg_Arena_EventScript_SchonGeschafft::\n"
    "\tgoto_if_eq VAR_DUELLBERG_AREA, 9, Duellberg_Arena_EventScript_Bezwungen\n"
    "\tsetvar VAR_DUELLBERG_RESULT, 2\n"
    "Duellberg_Arena_EventScript_ZumRuheraum::\n\twarp MAP_DUELLBERG_RUHERAUM, 9, 10\n\twaitstate\n\treleaseall\n\tend\n\n"
    "Duellberg_Arena_EventScript_Bezwungen::\n\tsetvar VAR_DUELLBERG_RESULT, 3\n\tclearflag FLAG_DUELLBERG_ACTIVE\n"
    "\twarp MAP_DUELLBERG_HALLE, 9, 10\n\twaitstate\n\treleaseall\n\tend\n\n"
    "Duellberg_Arena_EventScript_GegnerWeg::\n\tremoveobject LOCALID_DUELLBERG_GEGNER\n\tsetflag FLAG_TEMP_11\n\treturn\n\n"
    "Duellberg_Arena_EventScript_GegnerKommt::\n\tclearflag FLAG_TEMP_11\n\taddobject LOCALID_DUELLBERG_GEGNER\n"
    "\tapplymovement LOCALID_DUELLBERG_GEGNER, Duellberg_Arena_Movement_Rein\n\twaitmovement 0\n\treturn\n\n"
    "Duellberg_Arena_Movement_Rein:\n\twalk_down\n\tstep_end\n\n"
    "Duellberg_Arena_EventScript_Kampf::\n\tswitch VAR_DUELLBERG_AREA\n"
    + "".join(f"\tcase {a}, Duellberg_Arena_EventScript_Bereich{a + 1}\n" for a in range(10)) + "\treturn\n\n")
for a in range(10):
    arena += f"Duellberg_Arena_EventScript_Bereich{a + 1}::\n\tswitch VAR_DUELLBERG_STEP\n"
    arena += "".join(f"\tcase {s}, Duellberg_Arena_EventScript_Trainer{a * 10 + s + 1}\n" for s in range(10)) + "\treturn\n\n"
tx = []
for t in trainers:
    n = t["n"]
    arena += (f"Duellberg_Arena_EventScript_Trainer{n}::\n\tsetvar VAR_OBJ_GFX_ID_0, {t['gfx']}\n"
              f"\tcall Duellberg_Arena_EventScript_GegnerKommt\n\tmsgbox Duellberg_Arena_Text_Intro{n}, MSGBOX_DEFAULT\n"
              f"\tsetflag FLAG_DUELLBERG_ACTIVE\n"
              f"\ttrainerbattle_no_intro TRAINER_DUELLBERG_{n}, Duellberg_Arena_Text_Niederlage{n}\n\treturn\n\n")
    intro = t["intro"] if n == 100 else wrap(t["intro"][0])
    tx += [(f"Duellberg_Arena_Text_Intro{n}", intro),
           (f"Duellberg_Arena_Text_Niederlage{n}", t["defeat"] if n == 100 else wrap(t["defeat"][0]))]
arena += texts([("Duellberg_Arena_Text_Start", ["Bereich {STR_VAR_1} beginnt!\\n", "Zehn Trainer warten auf dich."]),
                ("Duellberg_Arena_Text_Naechster", ["Kampf {STR_VAR_1} von 10!"]),
                ("Duellberg_Arena_Text_Verloren", ["Du hast verloren…\\n", "Zurück in die Eingangshalle!"])] + tx)

for n, s in (("Duellberg_Halle", halle), ("Duellberg_Ruheraum", ruhe), ("Duellberg_Arena", arena)):
    open(f"data/maps/{n}/scripts.inc", "w").write(s)

# ------------------------------------------------------------------ registries & Route 111
mg = jl("data/maps/map_groups.json")
for n in maps:
    if n not in mg["gMapGroup_IndoorRoute111"]: mg["gMapGroup_IndoorRoute111"].append(n)
js("data/maps/map_groups.json", mg)
es = open("data/event_scripts.s").read()
anchor = '\t.include "data/maps/Route138/scripts.inc"\n'; assert anchor in es
add = "".join(f'\t.include "data/maps/{n}/scripts.inc"\n' for n in maps if f"data/maps/{n}/scripts.inc" not in es)
open("data/event_scripts.s", "w").write(es.replace(anchor, anchor + add))
rs = jl("src/data/region_map/region_map_sections.json")
for s in rs["map_sections"]:
    if s["id"] == "MAPSEC_TRAINER_HILL": s["name"] = "Duellberg"
js("src/data/region_map/region_map_sections.json", rs)
r = jl("data/maps/Route111/map.json")
for w in r["warp_events"]:
    if w["dest_map"] == "MAP_TRAINER_HILL_ENTRANCE": w["dest_map"] = "MAP_DUELLBERG_HALLE"; w["dest_warp_id"] = "0"
r["object_events"] = [o for o in r["object_events"] if o.get("script") != "Route111_EventScript_BillTrainerHillNotice"]
js("data/maps/Route111/map.json", r)

print("Trainer:", len(trainers), " Beispiele:")
for t in trainers[:2] + trainers[48:50] + trainers[89:91] + trainers[98:100]:
    print(f"  #{t['n']:3d} Lv{t['lv']:3d} {t['cls']:12s} {t['name']:8s} {[s for s, _ in t['team']]}")
