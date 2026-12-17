Duellberg_Ruheraum_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Duellberg_Ruheraum_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Duellberg_Ruheraum_OnFrame
	.byte 0

Duellberg_Ruheraum_OnTransition:
	setflag FLAG_DUELLBERG_ACTIVE
	end

Duellberg_Ruheraum_OnFrame:
	map_script_2 VAR_DUELLBERG_RESULT, 2, Duellberg_Ruheraum_EventScript_Ankunft
	map_script_2 VAR_DUELLBERG_RESULT, 4, Duellberg_Ruheraum_EventScript_Ankunft
	.2byte 0

Duellberg_Ruheraum_EventScript_Ankunft::
	lockall
	copyvar VAR_0x8005, VAR_DUELLBERG_RESULT
	setvar VAR_DUELLBERG_RESULT, 0
	copyvar VAR_0x8004, VAR_DUELLBERG_AREA
	addvar VAR_0x8004, 1
	buffernumberstring STR_VAR_1, VAR_0x8004
	msgbox Duellberg_Ruheraum_Text_Geschafft, MSGBOX_DEFAULT
	call_if_eq VAR_0x8005, 4, Duellberg_Ruheraum_EventScript_Belohnung
	msgbox Duellberg_Ruheraum_Text_Speichern, MSGBOX_DEFAULT
	callnative Duellberg_AutoSave
	msgbox Duellberg_Ruheraum_Text_Gespeichert, MSGBOX_DEFAULT
	releaseall
	end

Duellberg_Ruheraum_EventScript_Betreuer::
	lockall
	faceplayer
	copyvar VAR_0x8004, VAR_DUELLBERG_AREA
	addvar VAR_0x8004, 2
	buffernumberstring STR_VAR_1, VAR_0x8004
	msgbox Duellberg_Ruheraum_Text_Weiter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Duellberg_Ruheraum_EventScript_Zurueck
	addvar VAR_DUELLBERG_AREA, 1
	setvar VAR_DUELLBERG_STEP, 0
	msgbox Duellberg_Halle_Text_LosGehts, MSGBOX_DEFAULT
	closemessage
	warp MAP_DUELLBERG_ARENA, 4, 6
	waitstate
	releaseall
	end

Duellberg_Ruheraum_EventScript_Zurueck::
	msgbox Duellberg_Ruheraum_Text_Zurueck, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Duellberg_Halle_EventScript_Ende
	closemessage
	warp MAP_DUELLBERG_HALLE, 9, 10
	waitstate
	releaseall
	end

Duellberg_Ruheraum_EventScript_Belohnung::
	msgbox Duellberg_Ruheraum_Text_Belohnung, MSGBOX_DEFAULT
	switch VAR_DUELLBERG_AREA
	case 0, Duellberg_Ruheraum_EventScript_Belohnung1
	case 1, Duellberg_Ruheraum_EventScript_Belohnung2
	case 2, Duellberg_Ruheraum_EventScript_Belohnung3
	case 3, Duellberg_Ruheraum_EventScript_Belohnung4
	case 4, Duellberg_Ruheraum_EventScript_Belohnung5
	case 5, Duellberg_Ruheraum_EventScript_Belohnung6
	case 6, Duellberg_Ruheraum_EventScript_Belohnung7
	case 7, Duellberg_Ruheraum_EventScript_Belohnung8
	case 8, Duellberg_Ruheraum_EventScript_Belohnung9
	return

Duellberg_Ruheraum_EventScript_Belohnung1::
	giveitem ITEM_HYPER_POTION, 5
	return

Duellberg_Ruheraum_EventScript_Belohnung2::
	giveitem ITEM_RARE_CANDY, 3
	return

Duellberg_Ruheraum_EventScript_Belohnung3::
	giveitem ITEM_PP_UP, 3
	return

Duellberg_Ruheraum_EventScript_Belohnung4::
	giveitem ITEM_ABILITY_CAPSULE, 1
	return

Duellberg_Ruheraum_EventScript_Belohnung5::
	giveitem ITEM_EXP_CANDY_XL, 5
	return

Duellberg_Ruheraum_EventScript_Belohnung6::
	giveitem ITEM_BOTTLE_CAP, 3
	return

Duellberg_Ruheraum_EventScript_Belohnung7::
	giveitem ITEM_PP_MAX, 3
	return

Duellberg_Ruheraum_EventScript_Belohnung8::
	giveitem ITEM_GOLD_BOTTLE_CAP, 1
	return

Duellberg_Ruheraum_EventScript_Belohnung9::
	giveitem ITEM_ABILITY_PATCH, 1
	return

Duellberg_Ruheraum_EventScript_Schwester::
	setvar VAR_0x800B, LOCALID_DUELLBERG_RUHERAUM_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Duellberg_Ruheraum_EventScript_Verkaeufer::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Duellberg_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

Duellberg_Ruheraum_Text_Geschafft:
	.string "Glückwunsch! Bereich {STR_VAR_1}\n"
	.string "ist geschafft!$"

Duellberg_Ruheraum_Text_Belohnung:
	.string "Das war dein erster Sieg in diesem\n"
	.string "Bereich. Hier, deine Belohnung!$"

Duellberg_Ruheraum_Text_Speichern:
	.string "Ich speichere deinen Fortschritt…$"

Duellberg_Ruheraum_Text_Gespeichert:
	.string "Gespeichert! Ruh dich aus, heile dein\n"
	.string "Team und kauf ein, was du brauchst.$"

Duellberg_Ruheraum_Text_Weiter:
	.string "Weiter mit Bereich {STR_VAR_1}?$"

Duellberg_Ruheraum_Text_Zurueck:
	.string "Möchtest du zurück in die\n"
	.string "Eingangshalle?$"

