Firnpfad_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Firnpfad_OnResume
	.byte 0

Firnpfad_OnResume:
	setstepcallback STEP_CB_SNOW_GRASS
	end

Firnpfad_EventScript_Schild::
	msgbox Firnpfad_Text_Schild, MSGBOX_SIGN
	end

Firnpfad_EventScript_Wanderer::
	msgbox Firnpfad_Text_Wanderer, MSGBOX_NPC
	end

Firnpfad_EventScript_Schnee1::
	trainerbattle_single TRAINER_NYX_SCHNEE_1, Firnpfad_Text_Schnee1Intro, Firnpfad_Text_Schnee1Defeat
	msgbox Firnpfad_Text_Schnee1After, MSGBOX_AUTOCLOSE
	end

Firnpfad_EventScript_Schnee2::
	trainerbattle_single TRAINER_NYX_SCHNEE_2, Firnpfad_Text_Schnee2Intro, Firnpfad_Text_Schnee2Defeat
	msgbox Firnpfad_Text_Schnee2After, MSGBOX_AUTOCLOSE
	end

Firnpfad_EventScript_Schnee3::
	trainerbattle_single TRAINER_NYX_SCHNEE_3, Firnpfad_Text_Schnee3Intro, Firnpfad_Text_Schnee3Defeat
	msgbox Firnpfad_Text_Schnee3After, MSGBOX_AUTOCLOSE
	end

Firnpfad_EventScript_Schnee4::
	trainerbattle_single TRAINER_NYX_SCHNEE_4, Firnpfad_Text_Schnee4Intro, Firnpfad_Text_Schnee4Defeat
	msgbox Firnpfad_Text_Schnee4After, MSGBOX_AUTOCLOSE
	end

Firnpfad_EventScript_Schnee5::
	trainerbattle_single TRAINER_NYX_SCHNEE_5, Firnpfad_Text_Schnee5Intro, Firnpfad_Text_Schnee5Defeat
	msgbox Firnpfad_Text_Schnee5After, MSGBOX_AUTOCLOSE
	end

Firnpfad_EventScript_Schnee6::
	trainerbattle_single TRAINER_NYX_SCHNEE_6, Firnpfad_Text_Schnee6Intro, Firnpfad_Text_Schnee6Defeat
	msgbox Firnpfad_Text_Schnee6After, MSGBOX_AUTOCLOSE
	end

Firnpfad_Text_Schild:
	.string "FIRNPFAD\n"
	.string "Norden: FIRNSTADT\p"
	.string "Westen: WISSENSSEE\n"
	.string "Süden: Stollen zum WOLKENPFAD$"

Firnpfad_Text_Wanderer:
	.string "Brrr! Du kommst auch durch den\n"
	.string "Stollen vom Wolkenpfad, was?\p"
	.string "Willkommen im Nordland! Im tiefen\n"
	.string "Schnee verstecken sich wilde POKéMON.\p"
	.string "Im Norden liegt FIRNSTADT, im Westen\n"
	.string "der stille WISSENSSEE.$"

Firnpfad_Text_Schnee1Intro:
	.string "Hier oben fahre ich jeden Tag Ski!\n"
	.string "Mal sehen, ob du mithalten kannst!$"

Firnpfad_Text_Schnee1Defeat:
	.string "Uff... Bauchlandung im Schnee!$"

Firnpfad_Text_Schnee1After:
	.string "Im Tiefschnee kommt man nur langsam\n"
	.string "voran. Pass auf, wo du hintrittst!$"

Firnpfad_Text_Schnee2Intro:
	.string "Die Piste gehört mir!\n"
	.string "Aus dem Weg oder kämpfe!$"

Firnpfad_Text_Schnee2Defeat:
	.string "Da hat mich wohl eine Lawine\n"
	.string "überrollt...$"

Firnpfad_Text_Schnee2After:
	.string "Meine Ski sind schneller als meine\n"
	.string "POKéMON. Das muss ich ändern!$"

Firnpfad_Text_Schnee3Intro:
	.string "Im Tiefschnee bin ich zu Hause!\n"
	.string "Und meine Eis-POKéMON auch!$"

Firnpfad_Text_Schnee3Defeat:
	.string "Eiskalt erwischt!$"

Firnpfad_Text_Schnee3After:
	.string "Eis-POKéMON lieben die Kälte hier.\n"
	.string "Für Feuer-POKéMON ist das nichts.$"

Firnpfad_Text_Schnee4Intro:
	.string "Ich trainiere oben auf dem Fels,\n"
	.string "wo der Wind am stärksten weht!$"

Firnpfad_Text_Schnee4Defeat:
	.string "Du hast mehr Kraft als der Wind!$"

Firnpfad_Text_Schnee4After:
	.string "Von hier oben sieht man bei klarem\n"
	.string "Wetter bis zum WISSENSSEE.$"

Firnpfad_Text_Schnee5Intro:
	.string "Halt! Hast du die Spuren im Schnee\n"
	.string "gesehen? Die sind von mir!$"

Firnpfad_Text_Schnee5Defeat:
	.string "Meine Spuren... verweht!$"

Firnpfad_Text_Schnee5After:
	.string "Bei Schneefall sind alle Spuren\n"
	.string "schnell wieder verschwunden.$"

Firnpfad_Text_Schnee6Intro:
	.string "Wer nach FIRNSTADT will, muss erst\n"
	.string "an mir vorbei!$"

Firnpfad_Text_Schnee6Defeat:
	.string "Du bist bereit für den Norden.$"

Firnpfad_Text_Schnee6After:
	.string "In FIRNSTADT bauen sie gerade eine\n"
	.string "neue ARENA. Bin gespannt, wer dort\l"
	.string "einmal Arenaleiter wird!$"
