Allianzbasis_Eingang_MapScripts::
	.byte 0

Allianzbasis_Eingang_EventScript_Ruepel1::
	trainerbattle_single TRAINER_NYX_ALLIANZ_BASIS_1, Allianzbasis_Eingang_Text_Ruepel1Intro, Allianzbasis_Eingang_Text_Ruepel1Defeat
	msgbox Allianzbasis_Eingang_Text_Ruepel1After, MSGBOX_AUTOCLOSE
	end

Allianzbasis_Eingang_EventScript_Ruepel2::
	trainerbattle_single TRAINER_NYX_ALLIANZ_BASIS_2, Allianzbasis_Eingang_Text_Ruepel2Intro, Allianzbasis_Eingang_Text_Ruepel2Defeat
	msgbox Allianzbasis_Eingang_Text_Ruepel2After, MSGBOX_AUTOCLOSE
	end

Allianzbasis_Eingang_EventScript_Ruepel3::
	trainerbattle_single TRAINER_NYX_ALLIANZ_BASIS_3, Allianzbasis_Eingang_Text_Ruepel3Intro, Allianzbasis_Eingang_Text_Ruepel3Defeat
	msgbox Allianzbasis_Eingang_Text_Ruepel3After, MSGBOX_AUTOCLOSE
	end

Allianzbasis_Eingang_Text_Ruepel1Intro:
	.string "Für die Befreiung aller Pokémon!\n"
	.string "Du kommst hier nicht weiter!$"

Allianzbasis_Eingang_Text_Ruepel1Defeat:
	.string "Befreit… von meinem Sieg.$"

Allianzbasis_Eingang_Text_Ruepel1After:
	.string "G-CIS sagt, die HERZSPERRE ist\n"
	.string "fast fertig.$"

Allianzbasis_Eingang_Text_Ruepel2Intro:
	.string "Team GALACTIC duldet keine\n"
	.string "Eindringlinge!$"

Allianzbasis_Eingang_Text_Ruepel2Defeat:
	.string "Ich… habe verloren.$"

Allianzbasis_Eingang_Text_Ruepel2After:
	.string "ZYRUS ist ganz hinten bei LATIAS.\n"
	.string "Du wirst ihn nie aufhalten.$"

Allianzbasis_Eingang_Text_Ruepel3Intro:
	.string "Team FLARE bewacht diesen Gang.\n"
	.string "Stylisch und gnadenlos!$"

Allianzbasis_Eingang_Text_Ruepel3Defeat:
	.string "Total unschick!$"

Allianzbasis_Eingang_Text_Ruepel3After:
	.string "FLORDELIS wird dich in der\n"
	.string "Maschinenhalle erwarten.$"

