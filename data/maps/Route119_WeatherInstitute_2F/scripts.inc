Route119_WeatherInstitute_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_WeatherInstitute_2F_OnTransition
	.byte 0

Route119_WeatherInstitute_2F_OnTransition:
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaHere
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 1, Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaGone
	call_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_SetScientistPosGameClear
	end

Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaHere::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 1, 6
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaGone::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 4, 6
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_2F_EventScript_SetScientistPosGameClear::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 2, 2
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_UP
	return

Route119_WeatherInstitute_2F_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_5, Route119_WeatherInstitute_2F_Text_Grunt5Intro, Route119_WeatherInstitute_2F_Text_Grunt5Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Intro, Route119_WeatherInstitute_2F_Text_Grunt2Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_3, Route119_WeatherInstitute_2F_Text_Grunt3Intro, Route119_WeatherInstitute_2F_Text_Grunt3Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Shelly::
	trainerbattle_single TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyIntro, Route119_WeatherInstitute_2F_Text_ShellyDefeat, Route119_WeatherInstitute_2F_EventScript_ShellyDefeated
	msgbox Route119_WeatherInstitute_2F_Text_ShellyPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_ShellyDefeated::
	msgbox Route119_WeatherInstitute_2F_Text_ShellyPostBattle, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3, Route119_WeatherInstitute_2F_Movement_GruntApproachShelly
	applymovement LOCALID_PLAYER, Route119_WeatherInstitute_2F_Movement_ShovePlayerOutOfWay
	waitmovement 0
	msgbox Route119_WeatherInstitute_2F_Text_TeamMagmaJustPassedBy, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_Delay48
	waitmovement 0
	msgbox Route119_WeatherInstitute_2F_Text_WeHaveToHurryToMtPyre, MSGBOX_DEFAULT
	closemessage
	setvar VAR_WEATHER_INSTITUTE_STATE, 1
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS
	fadedefaultbgm
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	setflag FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_2
	removeobject LOCALID_WEATHER_INSTITUTE_2F_SHELLY
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3
	applymovement LOCALID_PLAYER, Route119_WeatherInstitute_2F_Movement_PlayerReturnToPosition
	waitmovement 0
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, Route119_WeatherInstitute_2F_Movement_ScientistApproachPlayer
	waitmovement 0
	copyobjectxytoperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST
	goto Route119_WeatherInstitute_2F_EventScript_ReceiveCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastform::
	msgbox Route119_WeatherInstitute_2F_Text_ThanksPleaseTakePokemon, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CASTFORM_NORMAL
	givemon SPECIES_CASTFORM_NORMAL, 25, ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastformParty::
	call Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastformPC::
	call Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route119_WeatherInstitute_2F_EventScript_SendCastformToPC
	call Common_EventScript_NameReceivedBoxMon
	goto Route119_WeatherInstitute_2F_EventScript_SendCastformToPC
	end

Route119_WeatherInstitute_2F_EventScript_SendCastformToPC::
	call Common_EventScript_TransferredToPC
	goto Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare::
	playfanfare MUS_OBTAIN_ITEM
	message Route119_WeatherInstitute_2F_Text_PlayerReceivedCastform
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_CASTFORM_NORMAL
	return

Route119_WeatherInstitute_2F_EventScript_ExplainCastform::
	msgbox Route119_WeatherInstitute_2F_Text_PokemonChangesWithWeather, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_CASTFORM
	release
	end

Route119_WeatherInstitute_2F_EventScript_ScientistMentionWeather::
	goto_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_TryStartAbnormalWeather
	msgbox Route119_WeatherInstitute_2F_Text_ChangingWeatherRidiculous, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_TryStartAbnormalWeather::
	setvar VAR_0x8004, 0
	call_if_set FLAG_DEFEATED_KYOGRE, Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated
	call_if_set FLAG_DEFEATED_GROUDON, Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated
	goto_if_eq VAR_0x8004, 2, Route119_WeatherInstitute_2F_EventScript_NoAbnormalWeather  @ Both defeated
	call_if_unset FLAG_TEMP_2, Route119_WeatherInstitute_2F_EventScript_CreateAbnormalWeather
	specialvar VAR_RESULT, GetAbnormalWeatherMapNameAndType
	goto_if_eq VAR_RESULT, 1, Route119_WeatherInstitute_2F_EventScript_KyogreWeather
	msgbox Route119_WeatherInstitute_2F_Text_GroudonWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_KyogreWeather::
	msgbox Route119_WeatherInstitute_2F_Text_KyogreWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_CreateAbnormalWeather::
	special CreateAbnormalWeatherEvent
	setflag FLAG_TEMP_2
	return

Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated::
	addvar VAR_0x8004, 1
	return

Route119_WeatherInstitute_2F_EventScript_NoAbnormalWeather::
	msgbox Route119_WeatherInstitute_2F_Text_NoAbnormalWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_Movement_GruntApproachShelly:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Route119_WeatherInstitute_2F_Movement_ShovePlayerOutOfWay:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	ride_water_current_up
	walk_in_place_faster_down
	step_end

Route119_WeatherInstitute_2F_Movement_PlayerReturnToPosition:
	slide_down
	walk_in_place_faster_left
	step_end

Route119_WeatherInstitute_2F_Movement_ScientistApproachPlayer:
	walk_right
	walk_right
	walk_right
	step_end

Route119_WeatherInstitute_2F_EventScript_WeatherScientist::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CASTFORM, Route119_WeatherInstitute_2F_EventScript_ScientistMentionWeather
	goto Route119_WeatherInstitute_2F_EventScript_ReceiveCastform
	end

Route119_WeatherInstitute_2F_Text_Grunt2Intro::
	.string "Das KLIMA-INSTITUT hat Daten über die\n"
	.string "Stürme und den Ruf aus der Tiefe!\l"
	.string "Die gehören jetzt TEAM AQUA!$"

Route119_WeatherInstitute_2F_Text_Grunt2Defeat::
	.string "Unmöglich… Schon wieder dieses Kind!$"

Route119_WeatherInstitute_2F_Text_Grunt2PostBattle::
	.string "Wenn wir die Stürme erst zu ihrer\n"
	.string "Quelle zurückverfolgen, kann uns\l"
	.string "niemand mehr aufhalten!$"

Route119_WeatherInstitute_2F_Text_Grunt3Intro::
	.string "Halt! Niemand stört KORDULA bei der\n"
	.string "Auswertung der Wetterdaten!$"

Route119_WeatherInstitute_2F_Text_Grunt3Defeat::
	.string "Urgh… Ich konnte dich nicht stoppen…$"

Route119_WeatherInstitute_2F_Text_Grunt3PostBattle::
	.string "Du verstehst nicht, wie nah wir der\n"
	.string "Wahrheit hinter dem Ruf schon sind!$"

Route119_WeatherInstitute_2F_Text_Grunt5Intro::
	.string "Stehen bleiben! Das hier ist eine\n"
	.string "Operation von TEAM AQUA!$"

Route119_WeatherInstitute_2F_Text_Grunt5Defeat::
	.string "Mist… meine POKéMON sind am Ende…$"

Route119_WeatherInstitute_2F_Text_Grunt5PostBattle::
	.string "Hmpf… Egal. Das Wichtigste ist hier\n"
	.string "sowieso nicht zu finden…$"

Route119_WeatherInstitute_2F_Text_ShellyIntro::
	.string "KORDULA: Du also… Das Kind aus\n"
	.string "GRAPHITPORT und vom SCHLOTBERG!\p"
	.string "Unsere Sensoren zeigen, dass der Ruf\n"
	.string "das ganze Klima HOENNs aus dem Takt\l"
	.string "bringt - und genau diese Daten holen\l"
	.string "wir uns jetzt!\p"
	.string "Stell dich mir in den Weg, und du\n"
	.string "spürst die ganze Härte von TEAM AQUA!$"

Route119_WeatherInstitute_2F_Text_ShellyDefeat::
	.string "KORDULA: Was?! Selbst gegen meine\n"
	.string "POKéMON hältst du stand…!$"

Route119_WeatherInstitute_2F_Text_ShellyPostBattle::
	.string "KORDULA: Erst TEAM MAGMA am SCHLOTBERG\n"
	.string "und jetzt schon wieder du…\p"
	.string "Warum mischst du dich ständig in\n"
	.string "Kräfte ein, die größer sind als wir\l"
	.string "alle?!$"

Route119_WeatherInstitute_2F_Text_TeamMagmaJustPassedBy::
	.string "KORDULA! Notfall!\p"
	.string "Ein Trupp von TEAM MAGMA ist gerade\n"
	.string "an der Straße vorbeigezogen - direkt\l"
	.string "Richtung PYROBERG!$"

Route119_WeatherInstitute_2F_Text_WeHaveToHurryToMtPyre::
	.string "KORDULA: Der PYROBERG?!\p"
	.string "Sofortiger Abbruch! Wenn MARC dort\n"
	.string "oben die KUGEL zuerst in die Finger\l"
	.string "bekommt, ist alles verloren!\p"
	.string "Alle Mann zum PYROBERG - schnell!$"

Route119_WeatherInstitute_2F_Text_ThanksPleaseTakePokemon::
	.string "Vielen Dank! Ohne dich hätte TEAM AQUA\n"
	.string "unsere gesamte Forschung geplündert.\p"
	.string "Dieses POKéMON reagiert direkt auf die\n"
	.string "seltsamen Wetterumschwünge in HOENN.\l"
	.string "Bitte nimm es mit - bei dir ist es\l"
	.string "in guten Händen!$"

Route119_WeatherInstitute_2F_Text_PlayerReceivedCastform::
	.string "{PLAYER} erhält FORMEO!$"

Route119_WeatherInstitute_2F_Text_PokemonChangesWithWeather::
	.string "FORMEO verändert seine Gestalt je nach\n"
	.string "Wetterlage. Vielleicht hilft es dir,\l"
	.string "wenn die Stürme schlimmer werden.$"

Route119_WeatherInstitute_2F_Text_ChangingWeatherRidiculous::
	.string "Ich beobachte das Wetter seit Jahren.\n"
	.string "Wenn das Klima so plötzlich kippt,\l"
	.string "steckt eine uralte Kraft dahinter…$"

Route119_WeatherInstitute_2F_Text_GroudonWeather::
	.string "Unsere Messgeräte schlagen aus!\p"
	.string "Auf der {STR_VAR_1} herrscht eine\n"
	.string "unnatürliche, extreme Dürre!$"

Route119_WeatherInstitute_2F_Text_KyogreWeather::
	.string "Unsere Messgeräte schlagen aus!\p"
	.string "Über der {STR_VAR_1} tobt ein\n"
	.string "unnatürlicher, schwerer Wolkenbruch!$"

Route119_WeatherInstitute_2F_Text_NoAbnormalWeather::
	.string "Aktuell zeigen unsere Instrumente\n"
	.string "keine ungewöhnlichen Wetterwerte an.$"

