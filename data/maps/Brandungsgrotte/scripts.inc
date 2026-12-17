Brandungsgrotte_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Brandungsgrotte_OnTransitionAllianz
	.byte 0

Brandungsgrotte_OnTransitionAllianz:
	call Allianz_EventScript_SetzeFlags
	end

@ --- Trainer ---
Brandungsgrotte_EventScript_Bernd::
	trainerbattle_single TRAINER_NYX_BRANDUNGSGROTTE_BERND, Brandungsgrotte_Text_BerndIntro, Brandungsgrotte_Text_BerndDefeat
	msgbox Brandungsgrotte_Text_BerndAfter, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_EventScript_Morla::
	trainerbattle_single TRAINER_NYX_BRANDUNGSGROTTE_MORLA, Brandungsgrotte_Text_MorlaIntro, Brandungsgrotte_Text_MorlaDefeat
	msgbox Brandungsgrotte_Text_MorlaAfter, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_EventScript_Kenji::
	trainerbattle_single TRAINER_NYX_BRANDUNGSGROTTE_KENJI, Brandungsgrotte_Text_KenjiIntro, Brandungsgrotte_Text_KenjiDefeat
	msgbox Brandungsgrotte_Text_KenjiAfter, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_Text_BerndIntro:
	.string "Die Brandung hat diese Grotte\n"
	.string "ausgehöhlt. Und mich gestählt!$"

Brandungsgrotte_Text_BerndDefeat:
	.string "Ich war wohl zu felsenfest\n"
	.string "überzeugt…$"

Brandungsgrotte_Text_BerndAfter:
	.string "Hör mal, wie das Meer gegen\n"
	.string "die Wände donnert.$"

Brandungsgrotte_Text_MorlaIntro:
	.string "Hihihi… die Geister der\n"
	.string "Ertrunkenen flüstern mir zu…$"

Brandungsgrotte_Text_MorlaDefeat:
	.string "Die Geister sind… beleidigt.$"

Brandungsgrotte_Text_MorlaAfter:
	.string "Manche Seelen finden aus\n"
	.string "dieser Grotte nie heraus.$"

Brandungsgrotte_Text_KenjiIntro:
	.string "Ich trainiere gegen die Wellen!\n"
	.string "Jetzt gegen dich! Hah!$"

Brandungsgrotte_Text_KenjiDefeat:
	.string "Meine Fäuste… sind leer.$"

Brandungsgrotte_Text_KenjiAfter:
	.string "Wer gegen das Meer kämpft,\n"
	.string "lernt Demut.$"

@ === Allianz (generiert: build_allianz.py) ===
Brandungsgrotte_EventScript_AllianzRuepel1::
	trainerbattle_single TRAINER_NYX_ALLIANZ_FLARE_1, Brandungsgrotte_Text_AllianzRuepel1Intro, Brandungsgrotte_Text_AllianzRuepel1Defeat
	msgbox Brandungsgrotte_Text_AllianzRuepel1After, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_EventScript_AllianzRuepel2::
	trainerbattle_single TRAINER_NYX_ALLIANZ_FLARE_2, Brandungsgrotte_Text_AllianzRuepel2Intro, Brandungsgrotte_Text_AllianzRuepel2Defeat
	msgbox Brandungsgrotte_Text_AllianzRuepel2After, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_EventScript_AllianzRuepel3::
	trainerbattle_single TRAINER_NYX_ALLIANZ_FLARE_3, Brandungsgrotte_Text_AllianzRuepel3Intro, Brandungsgrotte_Text_AllianzRuepel3Defeat
	msgbox Brandungsgrotte_Text_AllianzRuepel3After, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_EventScript_AllianzFlordelis::
	lock
	faceplayer
	msgbox Brandungsgrotte_Text_AllianzFlordelisIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NYX_ALLIANZ_FLORDELIS_1, Brandungsgrotte_Text_AllianzFlordelisDefeat
	msgbox Brandungsgrotte_Text_AllianzFlordelisAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_ALLIANZ_FLARE_DONE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_BRANDUNGSGROTTE_FLARE_1
	removeobject LOCALID_BRANDUNGSGROTTE_FLARE_2
	removeobject LOCALID_BRANDUNGSGROTTE_FLARE_3
	removeobject LOCALID_BRANDUNGSGROTTE_FLORDELIS
	setflag FLAG_HIDE_ALLIANZ_FLARE
	fadescreen FADE_FROM_BLACK
	msgbox Brandungsgrotte_Text_AllianzFlordelisWeg, MSGBOX_DEFAULT
	call Allianz_EventScript_Fortschritt
	release
	end

Brandungsgrotte_Text_AllianzRuepel1Intro:
	.string "Team FLARE sorgt für eine schöne\n"
	.string "Zukunft. Nur leider nicht für\p"
	.string "dich!$"

Brandungsgrotte_Text_AllianzRuepel1Defeat:
	.string "Das ist überhaupt nicht stylisch!$"

Brandungsgrotte_Text_AllianzRuepel1After:
	.string "Die Maschine tief in der Grotte\n"
	.string "gehört FLORDELIS.$"

Brandungsgrotte_Text_AllianzRuepel2Intro:
	.string "Schick, dass du hier bist. Leider\n"
	.string "bist du gleich wieder weg!$"

Brandungsgrotte_Text_AllianzRuepel2Defeat:
	.string "Wie uncool…$"

Brandungsgrotte_Text_AllianzRuepel2After:
	.string "Die Kraft der Brandung speist die\n"
	.string "HERZSPERRE. Genial, oder?$"

Brandungsgrotte_Text_AllianzRuepel3Intro:
	.string "Hier kommt keiner durch, der\n"
	.string "nicht in Rot gekleidet ist!$"

Brandungsgrotte_Text_AllianzRuepel3Defeat:
	.string "Mein Outfit ist ruiniert!$"

Brandungsgrotte_Text_AllianzRuepel3After:
	.string "FLORDELIS ist weiter oben. Er\n"
	.string "hasst Störungen.$"

Brandungsgrotte_Text_AllianzFlordelisIntro:
	.string "Willkommen, junger Trainer.\p"
	.string "Diese Maschine sammelt die Kraft\n"
	.string "der Brandung. Sie wird die\p"
	.string "HERZSPERRE antreiben.\p"
	.string "Eine Welt, in der Pokémon nur\n"
	.string "gehorchen. Ist das nicht\p"
	.string "wunderschön?\p"
	.string "Zeig mir, ob deine Welt schöner\n"
	.string "ist!$"

Brandungsgrotte_Text_AllianzFlordelisDefeat:
	.string "Wie… betrüblich.$"

Brandungsgrotte_Text_AllianzFlordelisAfter:
	.string "Du bist stark. Doch die Maschine\n"
	.string "hat längst genug Energie\p"
	.string "gesammelt.\p"
	.string "Team GALACTIC holt\n"
	.string "Meteoritenkraft aus der\p"
	.string "STERNENHÖHLE. G-CIS sammelt\n"
	.string "Pokémon in PERLHAFEN.\p"
	.string "Wir treffen uns im NEBELRIFF,\n"
	.string "nördlich der Insel im Süden. Dort\p"
	.string "wird alles vollendet.\p"
	.string "Team FLARE, Abmarsch!$"

Brandungsgrotte_Text_AllianzFlordelisWeg:
	.string "Team FLARE ist verschwunden. Die\n"
	.string "Maschine ist verstummt.$"

