Route119_WeatherInstitute_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_WeatherInstitute_1F_OnTransition
	.byte 0

Route119_WeatherInstitute_1F_OnTransition:
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos
	end

Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_LITTLE_BOY, 0, 5
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_LITTLE_BOY, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_1F_EventScript_LittleBoy::
	lock
	faceplayer
	special GetPlayerBigGuyGirlString
	goto_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere
	msgbox Route119_WeatherInstitute_1F_Text_WowYoureStrong, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere::
	msgbox Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker1::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_1F_EventScript_StudyingRain
	setvar VAR_0x8004, 0
	call_if_set FLAG_DEFEATED_KYOGRE, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	call_if_set FLAG_DEFEATED_GROUDON, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	goto_if_eq VAR_0x8004, 2, Route119_WeatherInstitute_1F_EventScript_StudyingRain  @ Both defeated
	msgbox Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated::
	addvar VAR_0x8004, 1
	return

Route119_WeatherInstitute_1F_EventScript_StudyingRain::
	msgbox Route119_WeatherInstitute_1F_Text_ProfStudyingRain, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker2::
	msgbox Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo, MSGBOX_NPC
	end

Route119_WeatherInstitute_1F_EventScript_Bed::
	lockall
	msgbox Route119_WeatherInstitute_1F_Text_TakeRestInBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_1, Route119_WeatherInstitute_1F_Text_Grunt1Intro, Route119_WeatherInstitute_1F_Text_Grunt1Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_4, Route119_WeatherInstitute_1F_Text_Grunt4Intro, Route119_WeatherInstitute_1F_Text_Grunt4Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_Text_Grunt1Intro::
	.string "Der BOSS will die Forschungsdaten haben,\n"
	.string "also ziehen wir das hier durch.\p"
	.string "Verpiss dich, Kleiner, oder du fängst\n"
	.string "dir eine!$"

Route119_WeatherInstitute_1F_Text_Grunt1Defeat::
	.string "Was zum……?\n"
	.string "Abgezogen von 'ner halben Portion!$"

Route119_WeatherInstitute_1F_Text_Grunt1PostBattle::
	.string "Der BOSS hat den Plan, ich bin nur für's\n"
	.string "Grobe hier.\p"
	.string "Glaubst du echt, ich krieg als RÜPEL\n"
	.string "erzählt, was in seinem Kopf abgeht?$"

Route119_WeatherInstitute_1F_Text_Grunt4Intro::
	.string "Häh?\n"
	.string "Was stolpert denn hier für 'ne Blage rum?$"

Route119_WeatherInstitute_1F_Text_Grunt4Defeat::
	.string "Wie jetzt?\n"
	.string "Ich hab echt geloost?!?$"

Route119_WeatherInstitute_1F_Text_Grunt4PostBattle::
	.string "Oh Mann. Der Boss macht mich zur Sau,\n"
	.string "weil ich gegen ein Kind verloren hab……\p"
	.string "Ich leg mich jetzt erst mal hin und\n"
	.string "heul 'ne Runde.$"

Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs::
	.string "Als die fremden Leute hereinstürmten,\n"
	.string "haben sich alle nach oben gerettet!$"

Route119_WeatherInstitute_1F_Text_WowYoureStrong::
	.string "Du hast TEAM AQUA im Alleingang\n"
	.string "vertrieben?! Beeindruckend!$"

Route119_WeatherInstitute_1F_Text_ProfStudyingRain::
	.string "Der PROFESSOR erforscht, warum die\n"
	.string "Regenfronten plötzlich so extrem sind.\p"
	.string "Seit diesem tiefen Summen über dem\n"
	.string "Meer stimmen keine Wettermodelle mehr!$"

Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather::
	.string "Im Obergeschoss messen wir das Klima\n"
	.string "von ganz HOENN.\p"
	.string "Erst plötzliche Dürren, dann sintflut-\n"
	.string "artiger Regen… als würden zwei Kräfte\l"
	.string "gegeneinander ankämpfen.$"

Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo::
	.string "Danke für deine Hilfe! TEAM AQUA\n"
	.string "wollte unsere Daten zu den Stürmen\l"
	.string "und dem Meeres-Signal erzwingen.\p"
	.string "Seltsam… schon vor ihnen stand nachts\n"
	.string "ein dunkler Laster vor dem Tor. Wer\l"
	.string "interessiert sich noch für uns?$"

Route119_WeatherInstitute_1F_Text_TakeRestInBed::
	.string "Hier steht ein freies Bett - möchtest\n"
	.string "du dich und dein Team kurz ausruhen?$"

