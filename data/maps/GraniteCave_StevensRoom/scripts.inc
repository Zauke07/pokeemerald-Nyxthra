GraniteCave_StevensRoom_MapScripts::
	.byte 0

GraniteCave_StevensRoom_EventScript_Steven::
	lockall
	faceplayer
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, GraniteCave_StevensRoom_EventScript_StevenAfterLetter
	msgbox GraniteCave_StevensRoom_Text_ImStevenLetterForMe, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_LETTER
	call Common_EventScript_PlayerHandedOverTheItem
	setflag FLAG_DELIVERED_STEVEN_LETTER
	msgbox GraniteCave_StevensRoom_Text_ThankYouTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_STEEL_WING
	call_if_eq VAR_RESULT, FALSE, GraniteCave_StevensRoom_EventScript_BagFull
	msgbox GraniteCave_StevensRoom_Text_CouldBecomeChampionLetsRegister, MSGBOX_DEFAULT
	setvar VAR_ROCKET_STATE, 1
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox GraniteCave_StevensRoom_Text_RegisteredSteven, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_REGISTERED_STEVEN_POKENAV
	checkflag FLAG_BADGE02_GET
	goto_if TRUE, GraniteCave_StevensRoom_EventScript_GiveBike
	goto_if FALSE, GraniteCave_StevensRoom_EventScript_BikeLocked

GraniteCave_StevensRoom_EventScript_StevenAfterLetter:
	checkflag FLAG_BADGE02_GET
	goto_if TRUE, GraniteCave_StevensRoom_EventScript_GiveBike
	msgbox GraniteCave_StevensRoom_Text_BeatBrawlyFirst, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

GraniteCave_StevensRoom_EventScript_AfterGift:
	msgbox GraniteCave_StevensRoom_Text_IveGotToHurryAlong, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, GraniteCave_StevensRoom_EventScript_StevenExitNorth
	call_if_eq VAR_FACING, DIR_SOUTH, GraniteCave_StevensRoom_EventScript_StevenExitSouth
	call_if_eq VAR_FACING, DIR_WEST, GraniteCave_StevensRoom_EventScript_StevenExitWestEast
	call_if_eq VAR_FACING, DIR_EAST, GraniteCave_StevensRoom_EventScript_StevenExitWestEast
	playse SE_EXIT
	removeobject LOCALID_GRANITE_CAVE_STEVEN
	setflag FLAG_DELIVERED_STEVEN_LETTER
	releaseall
	end

GraniteCave_StevensRoom_EventScript_StevenExitNorth::
	applymovement LOCALID_GRANITE_CAVE_STEVEN, GraniteCave_StevensRoom_Movement_StevenExit
	waitmovement 0
	return

GraniteCave_StevensRoom_EventScript_StevenExitWestEast::
	applymovement LOCALID_PLAYER, GraniteCave_StevensRoom_Movement_PlayerTurnTowardExit
	applymovement LOCALID_GRANITE_CAVE_STEVEN, GraniteCave_StevensRoom_Movement_StevenExit
	waitmovement 0
	return

GraniteCave_StevensRoom_EventScript_StevenExitSouth::
	applymovement LOCALID_PLAYER, GraniteCave_StevensRoom_Movement_PlayerTurnTowardExit
	applymovement LOCALID_GRANITE_CAVE_STEVEN, GraniteCave_StevensRoom_Movement_StevenExitSouth
	waitmovement 0
	return

GraniteCave_StevensRoom_EventScript_BagFull::
	msgbox GraniteCave_StevensRoom_Text_OhBagIsFull, MSGBOX_DEFAULT
	return

GraniteCave_StevensRoom_Movement_StevenExit:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	step_end

GraniteCave_StevensRoom_Movement_PlayerTurnTowardExit:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

GraniteCave_StevensRoom_Movement_StevenExitSouth:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	delay_8
	step_end

GraniteCave_StevensRoom_EventScript_BikeLocked:
	msgbox GraniteCave_StevensRoom_Text_BeatBrawlyFirst, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

GraniteCave_StevensRoom_EventScript_GiveBike:
    msgbox GraniteCave_StevensRoom_Text_GiveBike, MSGBOX_DEFAULT
    giveitem ITEM_MACH_BIKE
    call_if_eq VAR_RESULT, FALSE, GraniteCave_StevensRoom_EventScript_BagFull
    goto GraniteCave_StevensRoom_EventScript_AfterGift


GraniteCave_StevensRoom_Text_ImStevenLetterForMe:
	.string "TROY: …Seltsam. Selbst dieses tiefe\n"
	.string "Gestein reagiert auf die Schwingung.\p"
	.string "Oh, entschuldige. Ich bin TROY.\n"
	.string "Du bringst mir einen versiegelten\l"
	.string "BRIEF von MR. TRUMM?$"

GraniteCave_StevensRoom_Text_ThankYouTakeThis:
	.string "TROY: Danke, dass du den Brief\n"
	.string "persönlich gebracht hast. MR. TRUMM\l"
	.string "schreibt von einem wiederkehrenden\l"
	.string "Ruf…\p"
	.string "Die Steine hier in der Höhle haben\n"
	.string "heute früh angefangen, im gleichen\l"
	.string "Takt zu schwingen. Dann kommt dieses\l"
	.string "Phänomen nicht nur aus dem Meer.\p"
	.string "Ich untersuche das weiter. Nimm diese\n"
	.string "TM mit STAHLFLÜGEL. Sie kann dir auf\l"
	.string "deinem Weg helfen.$"

GraniteCave_StevensRoom_Text_CouldBecomeChampionLetsRegister:
	.string "TROY: Deine Pokémon wirken stark\n"
	.string "und gut trainiert.\p"
	.string "Ich bin sicher, du könntest eines Tages\n"
	.string "die LIGA herausfordern.\p"
	.string "Sag…\n"
	.string "Hast du jemals KYOGRE gesehen?\p"
	.string "Ich glaube, ich habe es aus der Ferne\n"
	.string "beobachtet… aber es war nicht blau.\p"
	.string "Auch kein rosa Schimmer wie bei\n"
	.string "einem schillernden Exemplar…\p"
	.string "Es war… anders. Irgendwie anders.\p"
	.string "Ich kann es nicht erklären…\n"
	.string "aber es sah mächtig aus.\p"
	.string "Vor Kurzem habe ich außerdem ein\n"
	.string "U-Boot gesehen -\l"
	.string "es fuhr Richtung GRAPHITPORT.\p"
	.string "Darauf prangte ein großes rotes R…\n"
	.string "Das verheißt nichts Gutes.\p"
	.string "Ich habe ein ungutes Gefühl dabei…\n"
	.string "kannst du das untersuchen?\p"
	.string "Aber vorher solltest du zurück zu dem\n"
	.string "Mann, der dir den Brief gab.\p"
	.string "Er wartet bestimmt schon.\n"
	.string "Wir sehen uns.$"

GraniteCave_StevensRoom_Text_RegisteredSteven:
	.string "TROY wurde im POKéNAV-Verzeichnis\n"
	.string "eingetragen.$"

GraniteCave_StevensRoom_Text_IveGotToHurryAlong:
	.string "TROY: Ich muss diese Spur weiter-\n"
	.string "verfolgen. Pass in GRAPHITPORT auf\l"
	.string "dich auf - dort braut sich etwas\l"
	.string "zusammen.$"

GraniteCave_StevensRoom_Text_OhBagIsFull:
	.string "Oh… dein BEUTEL ist voll?\n"
	.string "Dann kann ich dir die TM leider\n"
	.string "nicht geben. Schade.$"


GraniteCave_StevensRoom_Text_BeatBrawlyFirst:
	.string "TROY: Ach, noch etwas…\p"
	.string "Ich habe etwas, das dir in GRAPHITPORT\n"
	.string "und auf den Routen danach sehr helfen\l"
	.string "wird. Aber erst möchte ich sehen, ob\l"
	.string "du KAMILLO in FAUSTAUHAVEN gewachsen\l"
	.string "bist.\p"
	.string "Hol dir seinen ORDEN und komm danach\n"
	.string "noch einmal zu mir.$"

GraniteCave_StevensRoom_Text_GiveBike:
	.string "TROY: Du hast KAMILLO also besiegt.\n"
	.string "Gut - dann bist du bereit für das,\l"
	.string "was vor dir liegt.\p"
	.string "Nimm dieses EILRAD. Damit kommst du\n"
	.string "schneller voran, wenn es ernst wird.$"
