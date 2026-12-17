Duellberg_Ruheraum_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Duellberg_Ruheraum_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Duellberg_Ruheraum_OnFrame
	.byte 0

Duellberg_Ruheraum_OnTransition:
	setflag FLAG_DUELLBERG_ACTIVE
	end

Duellberg_Ruheraum_OnFrame:
	map_script_2 VAR_DUELLBERG_RESULT, 2, Duellberg_Ruheraum_EventScript_Ankunft
	.2byte 0

Duellberg_Ruheraum_EventScript_Ankunft::
	lockall
	setvar VAR_DUELLBERG_RESULT, 0
	copyvar VAR_0x8004, VAR_DUELLBERG_AREA
	addvar VAR_0x8004, 1
	buffernumberstring STR_VAR_1, VAR_0x8004
	msgbox Duellberg_Ruheraum_Text_Geschafft, MSGBOX_DEFAULT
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
	.string "ist geschafft!\p"
	.string "Ich speichere deinen Fortschritt…$"

Duellberg_Ruheraum_Text_Gespeichert:
	.string "Gespeichert! Ruh dich aus, heile dein\n"
	.string "Team und kauf ein, was du brauchst.$"

Duellberg_Ruheraum_Text_Weiter:
	.string "Weiter mit Bereich {STR_VAR_1}?$"

Duellberg_Ruheraum_Text_Zurueck:
	.string "Möchtest du zurück in die\n"
	.string "Eingangshalle?$"

