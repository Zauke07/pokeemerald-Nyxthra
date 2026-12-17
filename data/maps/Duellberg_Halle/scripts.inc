Duellberg_Halle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Duellberg_Halle_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Duellberg_Halle_OnFrame
	.byte 0

Duellberg_Halle_OnTransition:
	clearflag FLAG_DUELLBERG_ACTIVE
	end

Duellberg_Halle_OnFrame:
	map_script_2 VAR_DUELLBERG_RESULT, 1, Duellberg_Halle_EventScript_Verloren
	map_script_2 VAR_DUELLBERG_RESULT, 3, Duellberg_Halle_EventScript_Bezwungen
	.2byte 0

Duellberg_Halle_EventScript_Verloren::
	lockall
	setvar VAR_DUELLBERG_RESULT, 0
	special HealPlayerParty
	msgbox Duellberg_Halle_Text_Verloren, MSGBOX_DEFAULT
	goto Duellberg_Halle_EventScript_Auswahl

Duellberg_Halle_EventScript_Bezwungen::
	lockall
	setvar VAR_DUELLBERG_RESULT, 0
	special HealPlayerParty
	msgbox Duellberg_Halle_Text_Bezwungen, MSGBOX_DEFAULT
	goto_if_set FLAG_DUELLBERG_CHAMPION, Duellberg_Halle_EventScript_ShinyPruefen
	setflag FLAG_DUELLBERG_CHAMPION
	giveitem ITEM_MASTER_BALL
	msgbox Duellberg_Halle_Text_Belohnung, MSGBOX_DEFAULT
Duellberg_Halle_EventScript_ShinyPruefen::
	call_if_unset FLAG_DUELLBERG_SHINY, Duellberg_Halle_EventScript_Shiny
Duellberg_Halle_EventScript_Ende::
	releaseall
	end

Duellberg_Halle_EventScript_Shiny::
	bufferspeciesname STR_VAR_1, SPECIES_KOMMO_O
	msgbox Duellberg_Halle_Text_ShinyIntro, MSGBOX_DEFAULT
	givemon SPECIES_KOMMO_O, 100, ball=ITEM_CHERISH_BALL, nature=NATURE_JOLLY, hpEv=4, atkEv=252, speedEv=252, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_DRAGON_DANCE, move2=MOVE_CLOSE_COMBAT, move3=MOVE_SCALE_SHOT, move4=MOVE_IRON_HEAD, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Duellberg_Halle_EventScript_ShinyKeinPlatz
	copyvar VAR_0x8005, VAR_RESULT
	setflag FLAG_DUELLBERG_SHINY
	playfanfare MUS_OBTAIN_ITEM
	message Duellberg_Halle_Text_ShinyErhalten
	waitmessage
	waitfanfare
	goto_if_ne VAR_0x8005, MON_GIVEN_TO_PC, Duellberg_Halle_EventScript_ShinyFertig
	msgbox Duellberg_Halle_Text_ShinyPC, MSGBOX_DEFAULT
	return
Duellberg_Halle_EventScript_ShinyFertig::
	waitbuttonpress
	return
Duellberg_Halle_EventScript_ShinyKeinPlatz::
	msgbox Duellberg_Halle_Text_ShinyKeinPlatz, MSGBOX_DEFAULT
	return

Duellberg_Halle_EventScript_Empfang::
	lockall
	faceplayer
	goto_if_unset FLAG_DUELLBERG_CHAMPION, Duellberg_Halle_EventScript_EmpfangNormal
	call_if_unset FLAG_DUELLBERG_SHINY, Duellberg_Halle_EventScript_Shiny
Duellberg_Halle_EventScript_EmpfangNormal::
	msgbox Duellberg_Halle_Text_Willkommen, MSGBOX_DEFAULT
Duellberg_Halle_EventScript_Auswahl::
	message Duellberg_Halle_Text_WelcherBereich
	waitmessage
	dynmultipush Duellberg_Text_Bereich1, 0
	goto_if_lt VAR_DUELLBERG_CLEARED, 1, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich2, 1
	goto_if_lt VAR_DUELLBERG_CLEARED, 2, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich3, 2
	goto_if_lt VAR_DUELLBERG_CLEARED, 3, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich4, 3
	goto_if_lt VAR_DUELLBERG_CLEARED, 4, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich5, 4
	goto_if_lt VAR_DUELLBERG_CLEARED, 5, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich6, 5
	goto_if_lt VAR_DUELLBERG_CLEARED, 6, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich7, 6
	goto_if_lt VAR_DUELLBERG_CLEARED, 7, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich8, 7
	goto_if_lt VAR_DUELLBERG_CLEARED, 8, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich9, 8
	goto_if_lt VAR_DUELLBERG_CLEARED, 9, Duellberg_Halle_EventScript_AuswahlEnde
	dynmultipush Duellberg_Text_Bereich10, 9
Duellberg_Halle_EventScript_AuswahlEnde::
	dynmultipush Duellberg_Text_Abbrechen, 10
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 10, Duellberg_Halle_EventScript_Abbruch
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Duellberg_Halle_EventScript_Abbruch
	copyvar VAR_DUELLBERG_AREA, VAR_RESULT
	setvar VAR_DUELLBERG_STEP, 0
	msgbox Duellberg_Halle_Text_LosGehts, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	setflag FLAG_DUELLBERG_ACTIVE
	warp MAP_DUELLBERG_ARENA, 4, 6
	waitstate
	releaseall
	end

Duellberg_Halle_EventScript_Abbruch::
	msgbox Duellberg_Halle_Text_Abbruch, MSGBOX_DEFAULT
	releaseall
	end

Duellberg_Halle_EventScript_Maedchen::
	msgbox Duellberg_Halle_Text_Maedchen, MSGBOX_NPC
	end

Duellberg_Halle_EventScript_Mann::
	msgbox Duellberg_Halle_Text_Mann, MSGBOX_NPC
	end

Duellberg_Halle_EventScript_Schwester::
	setvar VAR_0x800B, LOCALID_DUELLBERG_HALLE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Duellberg_Halle_EventScript_Verkaeufer::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Duellberg_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Duellberg_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REVIVE
	.2byte ITEM_ETHER
	.2byte ITEM_MAX_ETHER
	.2byte ITEM_ELIXIR
	.2byte ITEM_MAX_ELIXIR
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_X_SP_ATK
	.2byte ITEM_X_SP_DEF
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ACCURACY
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_GUARD_SPEC
	pokemartlistend

Duellberg_Text_Bereich1:
	.string "Bereich 1 (Lv. 10-27)$"

Duellberg_Text_Bereich2:
	.string "Bereich 2 (Lv. 29-46)$"

Duellberg_Text_Bereich3:
	.string "Bereich 3 (Lv. 48-66)$"

Duellberg_Text_Bereich4:
	.string "Bereich 4 (Lv. 68-85)$"

Duellberg_Text_Bereich5:
	.string "Bereich 5 (Lv. 87-104)$"

Duellberg_Text_Bereich6:
	.string "Bereich 6 (Lv. 106-123)$"

Duellberg_Text_Bereich7:
	.string "Bereich 7 (Lv. 125-142)$"

Duellberg_Text_Bereich8:
	.string "Bereich 8 (Lv. 144-162)$"

Duellberg_Text_Bereich9:
	.string "Bereich 9 (Lv. 164-181)$"

Duellberg_Text_Bereich10:
	.string "Bereich 10 (Lv. 183-200)$"

Duellberg_Text_Abbrechen:
	.string "Abbrechen$"

Duellberg_Halle_Text_Willkommen:
	.string "Willkommen am DUELLBERG!\p"
	.string "100 Trainer warten in 10 Bereichen\n"
	.string "auf dich, von Lv. 10 bis Lv. 200.\p"
	.string "Innerhalb eines Bereichs wird nicht\n"
	.string "geheilt und nicht gespeichert.\p"
	.string "Nach jedem Bereich kommst du in den\n"
	.string "Ruheraum. Dort wird automatisch\l"
	.string "gespeichert.\p"
	.string "Verlierst du, bringen wir dich zurück\n"
	.string "hierher und heilen dein Team.$"

Duellberg_Halle_Text_WelcherBereich:
	.string "Welchen Bereich möchtest du\n"
	.string "herausfordern?$"

Duellberg_Halle_Text_LosGehts:
	.string "Dann los! Viel Erfolg da oben!$"

Duellberg_Halle_Text_Abbruch:
	.string "Komm wieder, wenn du bereit bist!$"

Duellberg_Halle_Text_Verloren:
	.string "Das war wohl zu viel…\p"
	.string "Dein Team wurde wieder geheilt.\n"
	.string "Möchtest du es noch einmal versuchen?$"

Duellberg_Halle_Text_Bezwungen:
	.string "Unfassbar! Du hast Brandon\n"
	.string "besiegt und den DUELLBERG\l"
	.string "bezwungen!\p"
	.string "Dein Name wird hier für immer\n"
	.string "in Erinnerung bleiben!$"

Duellberg_Halle_Text_Belohnung:
	.string "Als Belohnung bekommst du diesen\n"
	.string "MEISTERBALL. Du hast ihn verdient!$"

Duellberg_Halle_Text_ShinyIntro:
	.string "Und das ist noch nicht alles!\p"
	.string "Nimm dieses ganz besondere\n"
	.string "{STR_VAR_1} mit. Es hat perfekte Werte\l"
	.string "und schimmert in seltenen Farben!$"

Duellberg_Halle_Text_ShinyErhalten:
	.string "{PLAYER} erhält ein schillerndes\n"
	.string "{STR_VAR_1}!$"

Duellberg_Halle_Text_ShinyPC:
	.string "Dein Team ist voll, darum wurde\n"
	.string "{STR_VAR_1} auf den PC geschickt.$"

Duellberg_Halle_Text_ShinyKeinPlatz:
	.string "Oh, du hast gar keinen Platz mehr,\n"
	.string "nicht mal auf dem PC!\p"
	.string "Mach Platz und sprich mich dann\n"
	.string "wieder an.$"

Duellberg_Halle_Text_Maedchen:
	.string "Ich bin bis Bereich 3 gekommen.\n"
	.string "Danach hatten alle Gegner\l"
	.string "Pokémon auf Lv. 60!$"

Duellberg_Halle_Text_Mann:
	.string "Ganz oben soll Brandon warten,\n"
	.string "der Pyramidenkönig.\p"
	.string "Seine Pokémon sollen Lv. 200\n"
	.string "haben. Wahnsinn!$"

