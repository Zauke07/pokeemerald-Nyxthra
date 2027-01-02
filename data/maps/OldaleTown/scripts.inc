OldaleTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleTown_OnTransition
	.byte 0

OldaleTown_OnTransition:
    setflag FLAG_VISITED_OLDALE_TOWN
    @call Common_EventScript_SetupRivalGfxId_FromPlayerStyle
    call_if_unset FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_BlockWestEntrance
    call_if_unset FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_MoveMartEmployee
    call_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_SetOldaleState
    call OldaleTown_EventScript_SetupRocketHint
    end

@ Nyxthra: Wanderer vor der Rosalhöhle weist auf den flüchtigen Rüpel hin,
@ sobald die Devon-Unterlagen gestohlen wurden und JESSIE noch nicht besiegt ist.
OldaleTown_EventScript_SetupRocketHint::
	setflag FLAG_HIDE_OLDALE_ROCKET_HINT
	goto_if_unset FLAG_DEVON_PAPERS_STOLEN, Common_EventScript_NopReturn
	goto_if_set FLAG_DEFEATED_ROSAL_JESSIE, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_OLDALE_ROCKET_HINT
	return

OldaleTown_EventScript_RocketHintHiker::
	msgbox OldaleTown_Text_RocketHintHiker, MSGBOX_NPC
	end

@ This script seems pointless because nothing uses VAR_OLDALE_TOWN_STATE
OldaleTown_EventScript_SetOldaleState::
	setvar VAR_OLDALE_TOWN_STATE, 1
	return

OldaleTown_EventScript_BlockWestEntrance::
	setobjectxyperm LOCALID_FOOTPRINTS_MAN, 1, 11
	setobjectmovementtype LOCALID_FOOTPRINTS_MAN, MOVEMENT_TYPE_FACE_LEFT
	return

OldaleTown_EventScript_MoveMartEmployee::
	setobjectxyperm LOCALID_OLDALE_MART_EMPLOYEE, 13, 14
	setobjectmovementtype LOCALID_OLDALE_MART_EMPLOYEE, MOVEMENT_TYPE_FACE_DOWN
	return

OldaleTown_EventScript_TownSign::
	msgbox OldaleTown_Text_TownSign, MSGBOX_SIGN
	end

OldaleTown_EventScript_Girl::
	msgbox OldaleTown_Text_SavingMyProgress, MSGBOX_NPC
	end

OldaleTown_EventScript_MartEmployee::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_ExplainPotion
	goto_if_set FLAG_TEMP_1, OldaleTown_EventScript_ExplainPotion
	setflag FLAG_TEMP_1
	playbgm MUS_FOLLOW_ME, FALSE
	msgbox OldaleTown_Text_IWorkAtPokemonMart, MSGBOX_DEFAULT
	closemessage
	switch VAR_FACING
	case DIR_SOUTH, OldaleTown_EventScript_GoToMartSouth
	case DIR_NORTH, OldaleTown_EventScript_GoToMartNorth
	case DIR_EAST, OldaleTown_EventScript_GoToMartEast
	end

OldaleTown_EventScript_GoToMartSouth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeSouth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerSouth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartNorth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeNorth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerNorth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartEast::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerEast
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeEast
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_ExplainPokemonMart::
	msgbox OldaleTown_Text_ThisIsAPokemonMart, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_POTION
	special RandomizeGiftItemVar8004
	checkitemspace VAR_0x8004, 1
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_BagIsFull
	bufferitemnameplural STR_VAR_2, VAR_0x8004, 1
	additem VAR_0x8004, 1
	playfanfare MUS_OBTAIN_ITEM
	msgbox gText_ObtainedTheItem, MSGBOX_DEFAULT
	waitmessage
	waitfanfare
	goto_if_eq VAR_0x8004, ITEM_POTION, OldaleTown_EventScript_ExplainPotion
	msgbox OldaleTown_Text_GiftItemExplanation, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_POTION_OLDALE
	fadedefaultbgm
	release
	end

OldaleTown_EventScript_ExplainPotion::
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

OldaleTown_Movement_EmployeeEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeSouth:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_Unknown1:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerEast:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerSouth:
	delay_16
	delay_16
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_Unknown2:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_EventScript_FootprintsMan::
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_NotBlockingPath
	msgbox OldaleTown_Text_DiscoveredFootprints, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

OldaleTown_EventScript_BlockedPath::
	lockall
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerStepBack
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_BackUp
	waitmovement 0
	msgbox OldaleTown_Text_WaitDontComeInHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_ReturnToOriginalPosition
	waitmovement 0
	releaseall
	end

OldaleTown_EventScript_NotBlockingPath::
	msgbox OldaleTown_Text_FinishedSketchingFootprints, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Rival::
	lockall
	setvar VAR_0x8004, LOCALID_OLDALE_RIVAL
	spawnrival_style
	applymovement LOCALID_OLDALE_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_0x8009, 0
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger1::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger2::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger3::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_ShowRivalMessage::
	getplayerstyle
	goto_if_eq VAR_RESULT, STYLE_BRENDAN, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_MAY, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_RED, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_LEAF, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_ETHAN, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_LYRA, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_LUCAS, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_DAWN, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_HILBERT, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_HILDA, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_NATE, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_ROSA, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_CALEM, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_SERENA, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_ELIO, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_SELENE, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_VICTOR, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_GLORIA, OldaleTown_EventScript_ShowBrendanMessage
	goto_if_eq VAR_RESULT, STYLE_FLORIAN, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, STYLE_JULIANA, OldaleTown_EventScript_ShowBrendanMessage
	end

OldaleTown_EventScript_ShowMayMessage::
	msgbox OldaleTown_Text_MayLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_ShowBrendanMessage::
	msgbox OldaleTown_Text_BrendanLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_RivalFinish::
	closemessage
	call_if_eq VAR_0x8009, 0, OldaleTown_EventScript_DoExitMovement1
	call_if_eq VAR_0x8009, 1, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	removeobject LOCALID_OLDALE_RIVAL
	setvar VAR_OLDALE_RIVAL_STATE, 2
	setflag FLAG_HIDE_OLDALE_TOWN_RIVAL
	releaseall
	end

OldaleTown_EventScript_DoExitMovement1::
	goto_if_ne VAR_FACING, DIR_SOUTH, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_EventScript_DoExitMovement2::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_WatchRivalExit
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer2:
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer3:
	face_left
	step_end

OldaleTown_Movement_RivalExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OldaleTown_Movement_WatchRivalExit:
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerStepBack:
	delay_8
	walk_right
	step_end

OldaleTown_Movement_BackUp:
	walk_fast_up
	walk_in_place_faster_left
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

OldaleTown_Movement_ReturnToOriginalPosition:
	walk_down
	walk_left
	step_end

OldaleTown_Text_SavingMyProgress:
	.string "Diese Höhle dort am Rand der Stadt…\n"
	.string "die war früher nicht da.\p"
	.string "Manche sagen, sie sei über Nacht\n"
	.string "aufgetaucht. Einfach so.\p"
	.string "Ein paar Einheimische behaupten, nachts\n"
	.string "seltsame Geräusche daraus gehört\l"
    .string "zu haben.\p"
	.string "Ich würde da nicht reingehen…\n"
	.string "Jedenfalls nicht allein.$"

OldaleTown_Text_IWorkAtPokemonMart:
	.string "Hey, du bist frisch unterwegs, oder?\n"
	.string "Ich arbeite im PKMN-SUPERMARKT.\p"
	.string "Komm kurz mit - bei den Gerüchten\n"
	.string "hier im Ort solltest du wissen,\l"
	.string "wo du Vorräte bekommst.$"

OldaleTown_Text_ThisIsAPokemonMart:
	.string "Das hier ist der PKMN-SUPERMARKT\n"
	.string "mit dem blauen Dach.\p"
	.string "Seit die neue Höhle aufgetaucht\n"
	.string "ist und Gestalten in dunklen Mänteln\l"
	.string "durch den Ort ziehen, decken sich\l"
	.string "alle Trainer hier ordentlich ein.\p"
	.string "Nimm das hier als Starthilfe mit!$"

OldaleTown_Text_PotionExplanation:
	.string "Ein TRANK heilt dein Pokémon direkt\n"
	.string "im Feld - ganz ohne CENTER.\p"
	.string "Wenn draußen auf der Route etwas\n"
	.string "schiefgeht, rettet dir das oft\l"
	.string "den Kampf.$"

OldaleTown_Text_GiftItemExplanation:
	.string "{STR_VAR_2} ist unterwegs Gold wert.\p"
	.string "Im SUPERMARKT findest du noch mehr\n"
	.string "Ausrüstung für lange Routen.$"

OldaleTown_Text_WaitDontComeInHere:
	.string "Halt! Nicht weitergehen!\n"
	.string "Du zerstörst sonst die Spuren!\p"
	.string "Ich habe hier Abdrücke mit einem\n"
	.string "schwachen violetten Schimmer\l"
	.string "entdeckt…\p"
	.string "Sie passen zu keinem bekannten\n"
	.string "Pokémon - und mein Scanner zeigt\l"
	.string "nur Rauschen an.\p"
	.string "Lass mich sie erst fertig\n"
	.string "dokumentieren!$"

OldaleTown_Text_DiscoveredFootprints:
	.string "Ich habe die Spuren abgezeichnet…\n"
	.string "Der dunkle Rückstand darin hat\l"
	.string "sich einfach in Luft aufgelöst.\p"
	.string "Was auch immer hier durchkam,\n"
	.string "war kein gewöhnliches Pokémon.$"

OldaleTown_Text_FinishedSketchingFootprints:
	.string "Die Skizze ist fertig - und ich\n"
	.string "werde nicht schlau daraus.\p"
	.string "Erst hielt ich es für ein seltenes\n"
	.string "Pokémon, aber die Energiespur\l"
	.string "führt Richtung Westen…$"

OldaleTown_Text_MayLetsGoBack:
	.string "{COLOR RIVAL_CLR}{RIVAL}: {PLAYER}{KUN}!\n"
	.string "Komm mit - mein Dad sollte sofort\l"
	.string "erfahren, was wir gesehen haben!{COLOR DARK_GRAY}$"

OldaleTown_Text_BrendanLetsGoBack:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Ich gehe schon mal vor\n"
	.string "ins LABOR. Komm gleich nach, {PLAYER}.{COLOR DARK_GRAY}$"

OldaleTown_Text_TownSign:
	.string "ROSALTSTADT\n"
	.string "“Die Höhle flüstert - hörst du es auch?”$"

OldaleTown_Text_RocketHintHiker:
	.string "Hörst du das? Aus der ROSALHÖHLE\n"
	.string "kommt seit Tagen ein Bohren.\p"
	.string "Gerade ist jemand in schwarzer\n"
	.string "Uniform Richtung Höhle gerannt.\p"
	.string "Er hatte ein Bündel Papiere unterm\n"
	.string "Arm. Auf dem Shirt stand ein großes\l"
	.string "rotes “R”… Das gefällt mir nicht.$"

OldaleTown_EventScript_NyxNQ1Lukas::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ1_DONE, OldaleTown_EventScript_NyxNQ1LukasDone
	goto_if_set FLAG_NYX_NQ1_STEP, OldaleTown_EventScript_NyxNQ1LukasReward
	goto_if_set FLAG_NYX_NQ1_STARTED, OldaleTown_EventScript_NyxNQ1LukasWaiting
	msgbox OldaleTown_Text_NyxNQ1LukasIntro, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ1_STARTED
	release
	end

OldaleTown_EventScript_NyxNQ1LukasWaiting::
	msgbox OldaleTown_Text_NyxNQ1LukasWaiting, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_NyxNQ1LukasReward::
	msgbox OldaleTown_Text_NyxNQ1LukasReward, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_GREAT_BALL, 3
	setflag FLAG_NYX_NQ1_DONE
	msgbox OldaleTown_Text_NyxNQ1LukasThanks, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_NyxNQ1LukasDone::
	msgbox OldaleTown_Text_NyxNQ1LukasDone, MSGBOX_DEFAULT
	release
	end

OldaleTown_Text_NyxNQ1LukasIntro:
	.string "LUKAS: Hey! Du siehst aus, als\n"
	.string "würdest du bald weiterziehen.\p"
	.string "Ich habe meinen Messing-Kompass im\n"
	.string "BLÜTENBURGWALD verloren, als die\l"
	.string "Nadel plötzlich wild ausschlug…\p"
	.string "Wenn du ihn dort findest, bring ihn\n"
	.string "mir bitte nach ROSALSTADT zurück!$"

OldaleTown_Text_NyxNQ1LukasWaiting:
	.string "LUKAS: Falls du im BLÜTENBURGWALD\n"
	.string "jemanden siehst, der meinen Kompass\l"
	.string "gefunden hat, sag bitte Bescheid!$"

OldaleTown_Text_NyxNQ1LukasReward:
	.string "LUKAS: Mein Kompass! MAJA hat ihn im\n"
	.string "BLÜTENBURGWALD aufgesammelt?\p"
	.string "Vielen Dank! Seltsam… die Nadel\n"
	.string "zittert immer noch Richtung Meer.\p"
	.string "Hier, das hast du dir verdient!$"

OldaleTown_Text_NyxNQ1LukasThanks:
	.string "LUKAS: Mit der SANFTGLOCKE fassen\n"
	.string "deine POKéMON schneller Vertrauen.$"

OldaleTown_Text_NyxNQ1LukasDone:
	.string "LUKAS: Danke nochmal für den Kompass!\n"
	.string "Pass auf dich auf da draußen.$"
