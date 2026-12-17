"""Add trainers to the Nyx extended trainer range (see docs/nyxthra/trainer_flags.md).

    add_trainers([{const, name, cls, pic, gender, music, mons: [(species, level[, item])], double?, ivs?, items?}])
    trainer_script(map, label, const, intro_lines, defeat_lines, after_lines) -> (script, texts)
"""
import re, os

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OPP = f"{R}/include/constants/opponents.h"
PARTY = f"{R}/src/data/trainers.party"
NYX_CAPACITY = 97

def add_trainers(trainers):
    s = open(OPP).read()
    count = int(re.search(r"#define NYX_NEW_TRAINERS_COUNT\s+(\d+)", s).group(1))
    party = open(PARTY).read(); new_defs = ""
    for t in trainers:
        if re.search(rf"#define {t['const']}\b", s): continue
        new_defs += f"#define {t['const']:<35s} (TRAINER_NYX_FIRST + {count})\n"; count += 1
        block = [f"=== {t['const']} ===", f"Name: {t['name']}", f"Class: {t['cls']}", f"Pic: {t['pic']}",
                 f"Gender: {t['gender']}", f"Music: {t['music']}"]
        if t.get("items"): block.append(f"Items: {t['items']}")
        block += [f"Double Battle: {'Yes' if t.get('double') else 'No'}",
                 "AI: Check Bad Move / Try To Faint / Check Viability"]
        for mon in t["mons"]:
            head = f"{mon[0]} @ {mon[2]}" if len(mon) > 2 and mon[2] else mon[0]
            iv = t.get("ivs", 20)
            block += ["", head, f"Level: {mon[1]}", f"IVs: {iv} HP / {iv} Atk / {iv} Def / {iv} SpA / {iv} SpD / {iv} Spe"]
        party = party.rstrip("\n") + "\n\n" + "\n".join(block) + "\n"
    assert count <= NYX_CAPACITY, f"Nyx-Trainer-Kapazitaet ueberschritten: {count}"
    s = re.sub(r"(#define NYX_NEW_TRAINERS_COUNT\s+)\d+", lambda m: f"{new_defs}{m.group(1)}{count}", s)
    open(OPP, "w").write(s); open(PARTY, "w").write(party)
    return count

def texts(prefix, pairs):
    """pairs: [(label, [lines])] -> .string blocks; lines carry their own \\n / \\p / \\l."""
    out = ""
    for label, lines in pairs:
        out += f"{prefix}{label}:\n" + "".join(f'\t.string "{l}"\n' for l in lines[:-1]) + f'\t.string "{lines[-1]}$"\n\n'
    return out

def trainer_script(mapname, label, const, intro, defeat, after):
    scr = (f"{mapname}_EventScript_{label}::\n"
           f"\ttrainerbattle_single {const}, {mapname}_Text_{label}Intro, {mapname}_Text_{label}Defeat\n"
           f"\tmsgbox {mapname}_Text_{label}After, MSGBOX_AUTOCLOSE\n\tend\n\n")
    return scr, texts(f"{mapname}_Text_{label}", [("Intro", intro), ("Defeat", defeat), ("After", after)])
