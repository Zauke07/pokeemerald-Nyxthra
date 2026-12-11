Firnstadt_Mart_MapScripts::
	.byte 0

Firnstadt_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Firnstadt_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Firnstadt_Mart_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ICY_ROCK
	.2byte ITEM_NEVER_MELT_ICE
	pokemartlistend

Firnstadt_Mart_EventScript_Skifahrer::
	msgbox Firnstadt_Mart_Text_Skifahrer, MSGBOX_NPC
	end

Firnstadt_Mart_Text_Skifahrer:
	.string "Endlich hat der Laden wieder geöffnet!\p"
	.string "Ich packe meinen POKéMON immer einen\n"
	.string "EISBROCKEN ein, dann bleibt Hagel\l"
	.string "richtig lange bestehen.\p"
	.string "Und EWIGES EIS macht Eis-Attacken\n"
	.string "noch kräftiger. Beides gibt's hier!$"
