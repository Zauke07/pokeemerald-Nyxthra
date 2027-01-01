Route104_MrBrineysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route104_MrBrineysHouse_OnTransition
	.byte 0

Route104_MrBrineysHouse_OnTransition:
	setflag FLAG_LANDMARK_MR_BRINEY_HOUSE
	call_if_eq VAR_BRINEY_HOUSE_STATE, 1, Route104_MrBrineysHouse_EventScript_SetBrineyPeekoPos
	call_if_set FLAG_RECEIVED_POKENAV, Route104_MrBrineysHouse_EventScript_HideRustboroRival
	end

Route104_MrBrineysHouse_EventScript_HideRustboroRival::
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	return

Route104_MrBrineysHouse_EventScript_SetBrineyPeekoPos::
	setobjectxyperm LOCALID_BRINEYS_HOUSE_BRINEY, 9, 3
	setobjectmovementtype LOCALID_BRINEYS_HOUSE_BRINEY, MOVEMENT_TYPE_WALK_SEQUENCE_DOWN_LEFT_UP_RIGHT
	setobjectxyperm LOCALID_BRINEYS_HOUSE_PEEKO, 9, 6
	setobjectmovementtype LOCALID_BRINEYS_HOUSE_PEEKO, MOVEMENT_TYPE_WALK_SEQUENCE_LEFT_UP_RIGHT_DOWN
	return

Route104_MrBrineysHouse_EventScript_Briney::
	lock
	faceplayer
	call_if_unset FLAG_MR_BRINEY_SAILING_INTRO, Route104_MrBrineysHouse_EventScript_SailingIntro
	goto_if_unset FLAG_DELIVERED_STEVEN_LETTER, Route104_MrBrineysHouse_EventScript_SailBothDeliveries
	goto_if_unset FLAG_DELIVERED_DEVON_GOODS, Route104_MrBrineysHouse_EventScript_SailDeliverPackage
	goto Route104_MrBrineysHouse_EventScript_WhereAreWeBound
	end

Route104_MrBrineysHouse_EventScript_SailingIntro::
	setflag FLAG_MR_BRINEY_SAILING_INTRO
	msgbox Route104_MrBrineysHouse_Text_WaitUpPeeko, MSGBOX_DEFAULT
	msgbox Route104_MrBrineysHouse_Text_ItsYouLetsSailToDewford, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing
	goto Route104_MrBrineysHouse_EventScript_SailToDewford
	end

Route104_MrBrineysHouse_EventScript_WhereAreWeBound::
	message Route104_MrBrineysHouse_Text_WhereAreWeBound
	waitmessage
	multichoicedefault 20, 8, MULTI_BRINEY_OFF_DEWFORD, 1, FALSE
	switch VAR_RESULT
	case 0, Route104_MrBrineysHouse_EventScript_SailToDewford
	case 1, Route104_MrBrineysHouse_EventScript_DeclineSailing
	case MULTI_B_PRESSED, Route104_MrBrineysHouse_EventScript_DeclineSailing
	end

Route104_MrBrineysHouse_EventScript_SailBothDeliveries::
	msgbox Route104_MrBrineysHouse_Text_NeedToMakeDeliveriesSailToDewford, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing
	goto Route104_MrBrineysHouse_EventScript_SailToDewford
	end

Route104_MrBrineysHouse_EventScript_SailDeliverPackage::
	msgbox Route104_MrBrineysHouse_Text_NeedToDeliverPackageSailToDewford, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing
	goto Route104_MrBrineysHouse_EventScript_SailToDewford
	end

Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing::
	msgbox Route104_MrBrineysHouse_Text_DeclineDeliverySail, MSGBOX_DEFAULT
	release
	end

Route104_MrBrineysHouse_EventScript_DeclineSailing::
	msgbox Route104_MrBrineysHouse_Text_TellMeWheneverYouWantToSail, MSGBOX_DEFAULT
	release
	end

Route104_MrBrineysHouse_EventScript_SailToDewford::
	msgbox Route104_MrBrineysHouse_Text_SetSailForDewford, MSGBOX_DEFAULT
	call EventScript_BackupMrBrineyLocation
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 1
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_ROUTE104_STATE, 2
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setflag FLAG_HIDE_ROUTE_104_RIVAL
	warp MAP_ROUTE104, 13, 51
	waitstate
	releaseall
	end

Route104_MrBrineysHouse_EventScript_Peeko::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox Route104_MrBrineysHouse_Text_Peeko, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route104_MrBrineysHouse_Text_WaitUpPeeko:
	.string "MR. BRACK: Ruhig, PECKO! Nicht so\n"
	.string "stürmisch, mein Mädchen…$"

Route104_MrBrineysHouse_Text_ItsYouLetsSailToDewford:
	.string "Ah, {PLAYER}{KUN}! Gut, dass du da bist.\n"
	.string "PECKO ist immer noch unruhig, seit\l"
	.string "dieses Summen von der Küste herüber-\l"
	.string "zieht.\p"
	.string "Du musst also mit MR. TRUMMs BRIEF\n"
	.string "nach FAUSTAUHAVEN und später mit den\l"
	.string "DEVON-Teilen weiter nach GRAPHITPORT?\p"
	.string "Die Strömungen draußen spielen seit\n"
	.string "Tagen verrückt, aber ich kenne jede\l"
	.string "sichere Rinne. Ich bring dich hin.\p"
	.string "Bist du bereit für die Überfahrt\n"
	.string "nach FAUSTAUHAVEN?$"

Route104_MrBrineysHouse_Text_SetSailForDewford:
	.string "MR. BRACK: Alles klar, dann los!\n"
	.string "FAUSTAUHAVEN liegt vor uns.\p"
	.string "Anker lichten! PECKO, wir halten Kurs\n"
	.string "durch die ruhige Strömung!$"

Route104_MrBrineysHouse_Text_DeclineDeliverySail:
	.string "MR. BRACK: Verstehe. Bereite dich\n"
	.string "lieber in Ruhe vor - auf See weiß man\l"
	.string "gerade nie, was einen erwartet.\p"
	.string "Sag einfach Bescheid, sobald wir\n"
	.string "ablegen können.$"

Route104_MrBrineysHouse_Text_NeedToMakeDeliveriesSailToDewford:
	.string "MR. BRACK: Der versiegelte BRIEF für\n"
	.string "TROY und die Teile für KAPT. BRIGG…\l"
	.string "Beides duldet keinen Aufschub.\p"
	.string "Wollen wir jetzt nach FAUSTAUHAVEN\n"
	.string "ablegen?$"

Route104_MrBrineysHouse_Text_NeedToDeliverPackageSailToDewford:
	.string "MR. BRACK: KAPT. BRIGG wartet in\n"
	.string "GRAPHITPORT auf die DEVON-Teile.\p"
	.string "Über FAUSTAUHAVEN kommen wir sicher\n"
	.string "hin. Sollen wir direkt auslaufen?$"

Route104_MrBrineysHouse_Text_WhereAreWeBound:
	.string "MR. BRACK: Mein Boot liegt bereit.\n"
	.string "Für dich fahre ich durch jede Welle.\p"
	.string "Wohin soll unser Kurs heute gehen?$"

Route104_MrBrineysHouse_Text_TellMeWheneverYouWantToSail:
	.string "MR. BRACK: Kein Problem. PECKO und\n"
	.string "ich halten hier am Strand Wache.\p"
	.string "Meld dich einfach, wenn du wieder\n"
	.string "eine Überfahrt brauchst.$"

Route104_MrBrineysHouse_Text_Peeko:
	.string "PECKO: Pii piihyoro!\n"
	.string "PECKO blickt wachsam Richtung Meer.$"

