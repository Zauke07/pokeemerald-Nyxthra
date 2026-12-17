Perlhafen_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Perlhafen_OnTransitionAllianz
	.byte 0

Perlhafen_OnTransitionAllianz:
	call Allianz_EventScript_SetzeFlags
	end

Perlhafen_EventScript_Stadtschild::
	msgbox Perlhafen_Text_Stadtschild, MSGBOX_SIGN
	end

Perlhafen_EventScript_Matrose::
	msgbox Perlhafen_Text_Matrose, MSGBOX_NPC
	end

Perlhafen_EventScript_Angler::
	msgbox Perlhafen_Text_Angler, MSGBOX_NPC
	end

Perlhafen_EventScript_Frau::
	msgbox Perlhafen_Text_Frau, MSGBOX_NPC
	end

Perlhafen_EventScript_Junge::
	msgbox Perlhafen_Text_Junge, MSGBOX_NPC
	end

Perlhafen_EventScript_AlterMann::
	msgbox Perlhafen_Text_AlterMann, MSGBOX_NPC
	end

Perlhafen_Text_Stadtschild:
	.string "PERLHAFEN\n"
	.string "Die Stadt, in der das Meer glitzert$"

Perlhafen_Text_Matrose:
	.string "Das hier ist mein Boot. Noch fährt\n"
	.string "es nirgendwohin, der Motor streikt.\p"
	.string "Aber irgendwann bringe ich Gäste\n"
	.string "zu den Inseln im Westen!$"

Perlhafen_Text_Angler:
	.string "Im Hafenbecken beißt fast immer\n"
	.string "etwas. Probier's mal mit der Angel!$"

Perlhafen_Text_Frau:
	.string "Willkommen in Perlhafen!\p"
	.string "Früher haben hier alle nach Perlen\n"
	.string "getaucht. Heute machen das nur noch\l"
	.string "die Mutigsten.$"

Perlhafen_Text_Junge:
	.string "Mein Opa sagt, im Süden der Insel\n"
	.string "gab es mal einen Leuchtturm.\p"
	.string "Ich hab ihn aber noch nie gesehen.$"

Perlhafen_Text_AlterMann:
	.string "Seit Flossbrunn einen Weg durch die\n"
	.string "Felsen hat, kommen wieder mehr\l"
	.string "Reisende zu uns. Schön ist das!$"

@ === Allianz (generiert: build_allianz.py) ===
Perlhafen_EventScript_AllianzRuepel1::
	trainerbattle_single TRAINER_NYX_ALLIANZ_PLASMA_1, Perlhafen_Text_AllianzRuepel1Intro, Perlhafen_Text_AllianzRuepel1Defeat
	msgbox Perlhafen_Text_AllianzRuepel1After, MSGBOX_AUTOCLOSE
	end

Perlhafen_EventScript_AllianzRuepel2::
	trainerbattle_single TRAINER_NYX_ALLIANZ_PLASMA_2, Perlhafen_Text_AllianzRuepel2Intro, Perlhafen_Text_AllianzRuepel2Defeat
	msgbox Perlhafen_Text_AllianzRuepel2After, MSGBOX_AUTOCLOSE
	end

Perlhafen_EventScript_AllianzRuepel3::
	trainerbattle_single TRAINER_NYX_ALLIANZ_PLASMA_3, Perlhafen_Text_AllianzRuepel3Intro, Perlhafen_Text_AllianzRuepel3Defeat
	msgbox Perlhafen_Text_AllianzRuepel3After, MSGBOX_AUTOCLOSE
	end

Perlhafen_EventScript_AllianzGCis::
	lock
	faceplayer
	msgbox Perlhafen_Text_AllianzGCisIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NYX_ALLIANZ_GCIS_1, Perlhafen_Text_AllianzGCisDefeat
	msgbox Perlhafen_Text_AllianzGCisAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_ALLIANZ_PLASMA_DONE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PERLHAFEN_PLASMA_1
	removeobject LOCALID_PERLHAFEN_PLASMA_2
	removeobject LOCALID_PERLHAFEN_PLASMA_3
	removeobject LOCALID_PERLHAFEN_GCIS
	setflag FLAG_HIDE_ALLIANZ_PLASMA
	fadescreen FADE_FROM_BLACK
	msgbox Perlhafen_Text_AllianzGCisWeg, MSGBOX_DEFAULT
	call Allianz_EventScript_Fortschritt
	release
	end

Perlhafen_Text_AllianzRuepel1Intro:
	.string "Team PLASMA befreit die Pokémon\n"
	.string "dieser Stadt! Deine sind auch\p"
	.string "gleich dran!$"

Perlhafen_Text_AllianzRuepel1Defeat:
	.string "Was?! Wie kann das sein?$"

Perlhafen_Text_AllianzRuepel1After:
	.string "Die befreiten Pokémon kommen alle\n"
	.string "aufs Schiff. So hat es G-CIS\p"
	.string "befohlen.$"

Perlhafen_Text_AllianzRuepel2Intro:
	.string "Halt! Hier wird gerade befreit.\n"
	.string "Zuschauer stören nur!$"

Perlhafen_Text_AllianzRuepel2Defeat:
	.string "Uff… befreit wurde hier nur ich.$"

Perlhafen_Text_AllianzRuepel2After:
	.string "Ohne genug Pokémon kann die\n"
	.string "HERZSPERRE nicht getestet werden…$"

Perlhafen_Text_AllianzRuepel3Intro:
	.string "Ein Trainer! Deine Pokémon\n"
	.string "gehören bald Team PLASMA!$"

Perlhafen_Text_AllianzRuepel3Defeat:
	.string "Unmöglich!$"

Perlhafen_Text_AllianzRuepel3After:
	.string "G-CIS wartet am Steg. Geh da\n"
	.string "lieber nicht hin!$"

Perlhafen_Text_AllianzGCisIntro:
	.string "Ah… der Trainer, von dem alle\n"
	.string "reden.\p"
	.string "Team PLASMA befreit die Pokémon.\n"
	.string "Und zwar von ihren eigenen\p"
	.string "Herzen.\p"
	.string "Mit der HERZSPERRE gehorcht jedes\n"
	.string "Pokémon nur noch uns. Keine\p"
	.string "Gefühle, kein Widerstand.\p"
	.string "Du stehst im Weg. Das wird nicht\n"
	.string "lange dauern!$"

Perlhafen_Text_AllianzGCisDefeat:
	.string "Unmöglich! Wie kann ein Kind…$"

Perlhafen_Text_AllianzGCisAfter:
	.string "Hmpf… Perlhafen ist ohnehin\n"
	.string "unwichtig.\p"
	.string "Unsere Partner sind längst\n"
	.string "weiter: FLORDELIS in der\p"
	.string "BRANDUNGSGROTTE, die Leute von\n"
	.string "ZYRUS in der STERNENHÖHLE.\p"
	.string "Wenn alles bereit ist, versiegeln\n"
	.string "wir das Herz eines legendären\p"
	.string "Pokémon. Dann gehört Hoenn uns!\p"
	.string "Team PLASMA, Rückzug!$"

Perlhafen_Text_AllianzGCisWeg:
	.string "Team PLASMA ist geflohen. Die\n"
	.string "gestohlenen Pokémon sind zu ihren\p"
	.string "Trainern zurückgekehrt!$"

