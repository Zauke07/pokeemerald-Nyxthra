Allianzbasis_Maschinenhalle_MapScripts::
	.byte 0

Allianzbasis_Maschinenhalle_EventScript_Ruepel10::
	trainerbattle_single TRAINER_NYX_ALLIANZ_BASIS_10, Allianzbasis_Maschinenhalle_Text_Ruepel10Intro, Allianzbasis_Maschinenhalle_Text_Ruepel10Defeat
	msgbox Allianzbasis_Maschinenhalle_Text_Ruepel10After, MSGBOX_AUTOCLOSE
	end

Allianzbasis_Maschinenhalle_EventScript_Ruepel11::
	trainerbattle_single TRAINER_NYX_ALLIANZ_BASIS_11, Allianzbasis_Maschinenhalle_Text_Ruepel11Intro, Allianzbasis_Maschinenhalle_Text_Ruepel11Defeat
	msgbox Allianzbasis_Maschinenhalle_Text_Ruepel11After, MSGBOX_AUTOCLOSE
	end

Allianzbasis_Maschinenhalle_EventScript_Jupiter::
	lock
	faceplayer
	msgbox Allianzbasis_Maschinenhalle_Text_JupiterIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NYX_ALLIANZ_JUPITER, Allianzbasis_Maschinenhalle_Text_JupiterDefeat
	msgbox Allianzbasis_Maschinenhalle_Text_JupiterAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ALLIANZ_JUPITER
	setflag FLAG_HIDE_ALLIANZ_JUPITER
	fadescreen FADE_FROM_BLACK
	release
	end

Allianzbasis_Maschinenhalle_EventScript_Duo::
	lock
	faceplayer
	msgbox Allianzbasis_Maschinenhalle_Text_DuoIntro, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_NYX_ALLIANZ_FLORDELIS_2, Allianzbasis_Maschinenhalle_EventScript_DuoGCis
	trainerbattle_no_intro TRAINER_NYX_ALLIANZ_FLORDELIS_2, Allianzbasis_Maschinenhalle_Text_FlordelisDefeat
	msgbox Allianzbasis_Maschinenhalle_Text_DuoZwischen, MSGBOX_DEFAULT
Allianzbasis_Maschinenhalle_EventScript_DuoGCis::
	trainerbattle_no_intro TRAINER_NYX_ALLIANZ_GCIS_2, Allianzbasis_Maschinenhalle_Text_GCisDefeat
	msgbox Allianzbasis_Maschinenhalle_Text_DuoAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ALLIANZ_GCIS
	removeobject LOCALID_ALLIANZ_FLORDELIS
	setflag FLAG_HIDE_ALLIANZ_GCIS
	fadescreen FADE_FROM_BLACK
	release
	end

Allianzbasis_Maschinenhalle_EventScript_Zyrus::
	lock
	faceplayer
	msgbox Allianzbasis_Maschinenhalle_Text_ZyrusIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NYX_ALLIANZ_ZYRUS, Allianzbasis_Maschinenhalle_Text_ZyrusDefeat
	msgbox Allianzbasis_Maschinenhalle_Text_ZyrusAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ALLIANZ_ZYRUS
	fadescreen FADE_FROM_BLACK
	msgbox Allianzbasis_Maschinenhalle_Text_Frei, MSGBOX_DEFAULT
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
	waitmoncry
	msgbox Allianzbasis_Maschinenhalle_Text_Dank, MSGBOX_DEFAULT
	giveitem ITEM_SOUL_DEW
	closemessage
	applymovement LOCALID_ALLIANZ_LATIAS, Allianz_Movement_LatiasFliegt
	waitmovement 0
	removeobject LOCALID_ALLIANZ_LATIAS
	setflag FLAG_ALLIANZ_BESIEGT
	setflag FLAG_HIDE_LIGA_WACHE
	msgbox Allianzbasis_Maschinenhalle_Text_Ende, MSGBOX_DEFAULT
	closemessage
	warp MAP_SOUTHERN_ISLAND_EXTERIOR, 15, 9
	waitstate
	release
	end

Allianzbasis_Maschinenhalle_Text_Ruepel10Intro:
	.string "Team GALACTIC duldet keine\n"
	.string "Eindringlinge!$"

Allianzbasis_Maschinenhalle_Text_Ruepel10Defeat:
	.string "Ich… habe verloren.$"

Allianzbasis_Maschinenhalle_Text_Ruepel10After:
	.string "ZYRUS ist ganz hinten bei LATIAS.\n"
	.string "Du wirst ihn nie aufhalten.$"

Allianzbasis_Maschinenhalle_Text_Ruepel11Intro:
	.string "Für die Befreiung aller Pokémon!\n"
	.string "Du kommst hier nicht weiter!$"

Allianzbasis_Maschinenhalle_Text_Ruepel11Defeat:
	.string "Befreit… von meinem Sieg.$"

Allianzbasis_Maschinenhalle_Text_Ruepel11After:
	.string "G-CIS sagt, die HERZSPERRE ist\n"
	.string "fast fertig.$"

Allianzbasis_Maschinenhalle_Text_JupiterIntro:
	.string "Ich bin JUPITER, Commander von\n"
	.string "Team GALACTIC.\p"
	.string "Hinter mir liegt der Weg zur\n"
	.string "HERZSPERRE. Und du kommst hier\p"
	.string "nicht vorbei!$"

Allianzbasis_Maschinenhalle_Text_JupiterDefeat:
	.string "Wie lästig…$"

Allianzbasis_Maschinenhalle_Text_JupiterAfter:
	.string "Geh nur weiter. FLORDELIS und\n"
	.string "G-CIS werden dich zermalmen.$"

Allianzbasis_Maschinenhalle_Text_DuoIntro:
	.string "FLORDELIS: Da bist du ja wieder.\p"
	.string "G-CIS: Diesmal gibt es keine\n"
	.string "Gnade! Wir kämpfen nacheinander\p"
	.string "gegen dich. Ohne Pause!$"

Allianzbasis_Maschinenhalle_Text_FlordelisDefeat:
	.string "Schon wieder…?$"

Allianzbasis_Maschinenhalle_Text_DuoZwischen:
	.string "G-CIS: Unfähiger Narr! Jetzt bin\n"
	.string "ich an der Reihe!$"

Allianzbasis_Maschinenhalle_Text_GCisDefeat:
	.string "Neeeiiin! Nicht schon wieder!$"

Allianzbasis_Maschinenhalle_Text_DuoAfter:
	.string "G-CIS: ZYRUS! Beende es!\n"
	.string "Versiegle das Herz von LATIAS!\p"
	.string "FLORDELIS: Unsere schöne Welt…\n"
	.string "sie zerbricht.$"

Allianzbasis_Maschinenhalle_Text_ZyrusIntro:
	.string "Du bist also der Trainer, der\n"
	.string "unsere Pläne durchkreuzt.\p"
	.string "Sieh dir dieses LATIAS an. Sein\n"
	.string "Herz ist rein und voller Gefühle.\p"
	.string "Mit der HERZSPERRE versiegeln wir\n"
	.string "es.\p"
	.string "Ein Pokémon ohne Gefühle. Ein\n"
	.string "Werkzeug ohne Schwäche. Das ist\p"
	.string "die Welt, die ich erschaffe.\p"
	.string "Gefühle sind nur Hindernisse. Ich\n"
	.string "werde sie dir nehmen!$"

Allianzbasis_Maschinenhalle_Text_ZyrusDefeat:
	.string "…Ich verstehe es nicht.$"

Allianzbasis_Maschinenhalle_Text_ZyrusAfter:
	.string "Diese Kraft… sie kommt aus der\n"
	.string "Verbindung zu deinen Pokémon?\p"
	.string "Die Allianz ist am Ende. Doch\n"
	.string "eine Welt ohne Gefühle… die werde\p"
	.string "ich eines Tages erschaffen.$"

Allianzbasis_Maschinenhalle_Text_Frei:
	.string "Die Maschine verstummt. Der Käfig\n"
	.string "öffnet sich. LATIAS ist frei!$"

Allianzbasis_Maschinenhalle_Text_Dank:
	.string "LATIAS sieht dich dankbar an… Es\n"
	.string "lässt etwas Glänzendes zurück.$"

Allianzbasis_Maschinenhalle_Text_Ende:
	.string "LATIAS ist davongeflogen.\p"
	.string "Die HERZSPERRE-Allianz ist\n"
	.string "zerschlagen! Die SIEGESSTRASSE\p"
	.string "ist wieder offen.$"

