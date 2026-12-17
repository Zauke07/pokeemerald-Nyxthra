Perlhafen_Mart_MapScripts::
	.byte 0

Perlhafen_Mart_EventScript_Verkaeufer::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Perlhafen_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Perlhafen_Mart_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_LURE_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_PEARL
	.2byte ITEM_BIG_PEARL
	pokemartlistend

Perlhafen_Mart_EventScript_Kundin::
	msgbox Perlhafen_Mart_Text_Kundin, MSGBOX_NPC
	end

Perlhafen_Mart_Text_Kundin:
	.string "Echte Perlen im Laden! Die Leute\n"
	.string "vom Festland zahlen viel Geld dafür.$"

