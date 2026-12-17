Sternenhoehle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sternenhoehle_OnTransitionAllianz
	.byte 0

Sternenhoehle_OnTransitionAllianz:
	call Allianz_EventScript_SetzeFlags
	end

@ --- Trainer ---
Sternenhoehle_EventScript_Orion::
	trainerbattle_single TRAINER_NYX_STERNENHOEHLE_ORION, Sternenhoehle_Text_OrionIntro, Sternenhoehle_Text_OrionDefeat
	msgbox Sternenhoehle_Text_OrionAfter, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_Selene::
	trainerbattle_single TRAINER_NYX_STERNENHOEHLE_SELENE, Sternenhoehle_Text_SeleneIntro, Sternenhoehle_Text_SeleneDefeat
	msgbox Sternenhoehle_Text_SeleneAfter, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_Draco::
	trainerbattle_single TRAINER_NYX_STERNENHOEHLE_DRACO, Sternenhoehle_Text_DracoIntro, Sternenhoehle_Text_DracoDefeat
	msgbox Sternenhoehle_Text_DracoAfter, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_Text_OrionIntro:
	.string "Hier ist einst ein Stern\n"
	.string "eingeschlagen. Ich spüre seine Kraft!$"

Sternenhoehle_Text_OrionDefeat:
	.string "Die Sterne… haben sich geirrt.$"

Sternenhoehle_Text_OrionAfter:
	.string "Nachts leuchten die Wände.\n"
	.string "Das ist Sternenstaub.$"

Sternenhoehle_Text_SeleneIntro:
	.string "Mondlicht und Sternenstaub…\n"
	.string "Meine Feen lieben diesen Ort.$"

Sternenhoehle_Text_SeleneDefeat:
	.string "Ein wahrhaft funkelnder Sieg.$"

Sternenhoehle_Text_SeleneAfter:
	.string "Ein Piepi soll hier aus einem\n"
	.string "Meteoriten geschlüpft sein.$"

Sternenhoehle_Text_DracoIntro:
	.string "Ganz hinten in der Höhle wartet\n"
	.string "nur einer: ich und meine Drachen!$"

Sternenhoehle_Text_DracoDefeat:
	.string "Unglaublich… du bist stärker\n"
	.string "als meine Drachen.$"

Sternenhoehle_Text_DracoAfter:
	.string "Mit dir als Gegner werden meine\n"
	.string "Drachen noch stärker. Danke!$"

@ === Allianz (generiert: build_allianz.py) ===
Sternenhoehle_EventScript_AllianzRuepel1::
	trainerbattle_single TRAINER_NYX_ALLIANZ_GALACTIC_1, Sternenhoehle_Text_AllianzRuepel1Intro, Sternenhoehle_Text_AllianzRuepel1Defeat
	msgbox Sternenhoehle_Text_AllianzRuepel1After, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_AllianzRuepel2::
	trainerbattle_single TRAINER_NYX_ALLIANZ_GALACTIC_2, Sternenhoehle_Text_AllianzRuepel2Intro, Sternenhoehle_Text_AllianzRuepel2Defeat
	msgbox Sternenhoehle_Text_AllianzRuepel2After, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_AllianzRuepel3::
	trainerbattle_single TRAINER_NYX_ALLIANZ_GALACTIC_3, Sternenhoehle_Text_AllianzRuepel3Intro, Sternenhoehle_Text_AllianzRuepel3Defeat
	msgbox Sternenhoehle_Text_AllianzRuepel3After, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_AllianzSaturn::
	trainerbattle_single TRAINER_NYX_ALLIANZ_SATURN, Sternenhoehle_Text_AllianzSaturnIntro, Sternenhoehle_Text_AllianzSaturnDefeat
	msgbox Sternenhoehle_Text_AllianzSaturnAfter, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_AllianzMars::
	lock
	faceplayer
	msgbox Sternenhoehle_Text_AllianzMarsIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NYX_ALLIANZ_MARS, Sternenhoehle_Text_AllianzMarsDefeat
	msgbox Sternenhoehle_Text_AllianzMarsAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_ALLIANZ_GALACTIC_DONE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_STERNENHOEHLE_GALACTIC_1
	removeobject LOCALID_STERNENHOEHLE_GALACTIC_2
	removeobject LOCALID_STERNENHOEHLE_GALACTIC_3
	removeobject LOCALID_STERNENHOEHLE_SATURN
	removeobject LOCALID_STERNENHOEHLE_MARS
	setflag FLAG_HIDE_ALLIANZ_GALACTIC
	fadescreen FADE_FROM_BLACK
	msgbox Sternenhoehle_Text_AllianzMarsWeg, MSGBOX_DEFAULT
	call Allianz_EventScript_Fortschritt
	release
	end

Sternenhoehle_Text_AllianzRuepel1Intro:
	.string "Team GALACTIC erforscht diese\n"
	.string "Höhle. Verschwinde!$"

Sternenhoehle_Text_AllianzRuepel1Defeat:
	.string "Uaaah!$"

Sternenhoehle_Text_AllianzRuepel1After:
	.string "Die Meteoriten hier speichern\n"
	.string "Energie aus dem All.$"

Sternenhoehle_Text_AllianzRuepel2Intro:
	.string "Halt! Commander SATURN sagt, hier\n"
	.string "kommt niemand durch!$"

Sternenhoehle_Text_AllianzRuepel2Defeat:
	.string "SATURN wird sauer sein…$"

Sternenhoehle_Text_AllianzRuepel2After:
	.string "Mit den Meteoriten wird die\n"
	.string "HERZSPERRE unaufhaltsam!$"

Sternenhoehle_Text_AllianzRuepel3Intro:
	.string "Für eine neue Welt ohne Gefühle!$"

Sternenhoehle_Text_AllianzRuepel3Defeat:
	.string "Gefühle… sind lästig.$"

Sternenhoehle_Text_AllianzRuepel3After:
	.string "Commander MARS ist ganz oben.\n"
	.string "Viel Glück. Nicht.$"

Sternenhoehle_Text_AllianzSaturnIntro:
	.string "Ich bin SATURN, Commander von\n"
	.string "Team GALACTIC. Bis hierher und\p"
	.string "nicht weiter.$"

Sternenhoehle_Text_AllianzSaturnDefeat:
	.string "Hm. Bemerkenswert.$"

Sternenhoehle_Text_AllianzSaturnAfter:
	.string "MARS wird dich aufhalten. Oder\n"
	.string "auch nicht. Mir ist das gleich.$"

Sternenhoehle_Text_AllianzMarsIntro:
	.string "Ach, du bist das! Die anderen\n"
	.string "haben schon von dir erzählt.\p"
	.string "Wir holen die Energie der\n"
	.string "Meteoriten für die HERZSPERRE.\p"
	.string "ZYRUS will ein Herz ohne Gefühle\n"
	.string "erschaffen!\p"
	.string "Du störst! Ich mache das ganz\n"
	.string "schnell!$"

Sternenhoehle_Text_AllianzMarsDefeat:
	.string "Neeein! Ich hab verloren?!$"

Sternenhoehle_Text_AllianzMarsAfter:
	.string "Na gut, die Meteoritenproben sind\n"
	.string "sowieso schon unterwegs.\p"
	.string "ZYRUS erwartet uns im NEBELRIFF,\n"
	.string "nördlich der Insel im Süden.\p"
	.string "Dort steht unsere gemeinsame\n"
	.string "Basis… und dort wartet LATIAS.\p"
	.string "Team GALACTIC, Rückzug!$"

Sternenhoehle_Text_AllianzMarsWeg:
	.string "Team GALACTIC hat die Höhle\n"
	.string "verlassen.$"

