DewfordTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DewfordTown_OnTransition
	.byte 0

DewfordTown_OnTransition:
	setflag FLAG_VISITED_DEWFORD_TOWN
	end

DewfordTown_EventScript_Briney::
	lock
	faceplayer
	goto_if_unset FLAG_DELIVERED_STEVEN_LETTER, DewfordTown_EventScript_ReturnToPetalburgPrompt
	goto_if_set FLAG_RETURNED_DEVON_PAPERS, DewfordTown_EventScript_Briney_ReadyForOpenSea
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, DewfordTown_EventScript_Briney_ReadyForOpenSea
	goto_if_set FLAG_VISITED_SLATEPORT_CITY, DewfordTown_EventScript_Briney_ReadyForOpenSea
	goto_if_set FLAG_DEFEATED_ROSAL_JESSIE, DewfordTown_EventScript_Briney_CheckOldCaveClear
	goto_if_unset FLAG_RECEIVED_EXP_SHARE, DewfordTown_EventScript_ReturnForExpShare
	goto_if_unset FLAG_RETURNED_DEVON_PAPERS, DewfordTown_EventScript_ReturnForPapers
DewfordTown_EventScript_Briney_ReadyForOpenSea::
	goto_if_set FLAG_BRINEY_BOAT_REPAIRED_MSG, DewfordTown_EventScript_Briney_OpenMenu
	msgbox DewfordTown_Text_BrineyBoatRepaired, MSGBOX_DEFAULT
	setflag FLAG_BRINEY_BOAT_REPAIRED_MSG
	closemessage
	goto DewfordTown_EventScript_Briney_OpenMenu
	end

@ Alter Spielstand: Höhle schon geleert, Diebstahl-Quest gab es noch nicht.
DewfordTown_EventScript_Briney_CheckOldCaveClear::
	goto_if_unset FLAG_DEVON_PAPERS_STOLEN, DewfordTown_EventScript_Briney_ReadyForOpenSea
	goto_if_unset FLAG_RETURNED_DEVON_PAPERS, DewfordTown_EventScript_ReturnForPapers
	goto DewfordTown_EventScript_Briney_ReadyForOpenSea

DewfordTown_EventScript_ReturnForExpShare::
	msgbox DewfordTown_Text_ReturnToMrTrumm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_SailBackToPetalburg
	msgbox DewfordTown_Text_GoDeliverIllBeWaiting, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_ReturnForPapers::
	msgbox DewfordTown_Text_ReturnDevonPapersFirst, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_SailBackToPetalburg
	msgbox DewfordTown_Text_GoDeliverIllBeWaiting, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_Briney_OpenMenu::
	message DewfordTown_Text_WhereAreWeBound
	waitmessage
	multichoicedefault 21, 6, MULTI_BRINEY_ON_DEWFORD, 2, FALSE
	switch VAR_RESULT
	case 0, DewfordTown_EventScript_ChoosePetalburg
	case 1, DewfordTown_EventScript_ChooseSlateport
	case 2, DewfordTown_EventScript_CancelSailSelect
	case MULTI_B_PRESSED, DewfordTown_EventScript_CancelSailSelect
	end

DewfordTown_EventScript_AlphaEndsHere::
	msgbox DewfordTown_Text_BrineyBoatBroken, MSGBOX_DEFAULT
	closemessage
	msgbox DewfordTown_Text_PlayerAlphaOver, MSGBOX_DEFAULT
	waitmessage
	call GraniteCave_B2F_EventScript_OpenSecretExit
    closemessage
	end

DewfordTown_EventScript_ChoosePetalburg::
	msgbox DewfordTown_Text_PetalburgWereSettingSail, MSGBOX_DEFAULT
	closemessage
	goto DewfordTown_EventScript_SailToPetalburg
	release
	end

DewfordTown_EventScript_ChooseSlateport::
	msgbox DewfordTown_Text_SlateportWereSettingSail, MSGBOX_DEFAULT
	closemessage
	goto DewfordTown_EventScript_SailToSlateport
	release
	end

DewfordTown_EventScript_CancelSailSelect::
	msgbox DewfordTown_Text_JustTellMeWhenYouNeedToSetSail, MSGBOX_DEFAULT
	closemessage
	release
	end

DewfordTown_EventScript_ReturnToPetalburgPrompt::
	msgbox DewfordTown_Text_SetSailBackToPetalburg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_SailBackToPetalburg
	msgbox DewfordTown_Text_GoDeliverIllBeWaiting, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_SailBackToPetalburg::
	msgbox DewfordTown_Text_PetalburgWereSettingSail2, MSGBOX_DEFAULT
	closemessage
	goto DewfordTown_EventScript_SailToPetalburg
	end

DewfordTown_EventScript_Woman::
	msgbox DewfordTown_Text_TinyIslandCommunity, MSGBOX_NPC
	end

DewfordTown_EventScript_TownSign::
	msgbox DewfordTown_Text_TownSign, MSGBOX_SIGN
	end

DewfordTown_EventScript_GymSign::
	msgbox DewfordTown_Text_GymSign, MSGBOX_SIGN
	end

DewfordTown_EventScript_HallSign::
	msgbox DewfordTown_Text_HallSign, MSGBOX_SIGN
	end

DewfordTown_EventScript_OldRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_OLD_ROD, DewfordTown_EventScript_HowsFishing
	msgbox DewfordTown_Text_GettingItchToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_GiveOldRod
	goto_if_eq VAR_RESULT, NO, DewfordTown_EventScript_NotGettingItchToFish
	end

DewfordTown_EventScript_GiveOldRod::
	msgbox DewfordTown_Text_GiveYouOneOfMyRods, MSGBOX_DEFAULT
	giveitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_OLD_ROD
	msgbox DewfordTown_Text_ThrowInFishingAdvice, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_NotGettingItchToFish::
	msgbox DewfordTown_Text_ThatsTooBadThen, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_HowsFishing::
	message DewfordTown_Text_HowsYourFishing
	waitmessage
	multichoice 20, 8, MULTI_HOWS_FISHING, TRUE
	goto_if_eq VAR_RESULT, 0, DewfordTown_EventScript_FishingExcellent
	goto_if_eq VAR_RESULT, 1, DewfordTown_EventScript_FishingNotSoGood
	end

DewfordTown_EventScript_FishingExcellent::
	msgbox DewfordTown_Text_GreatHaulInSomeBigOnes, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_FishingNotSoGood::
	msgbox DewfordTown_Text_FishingAdvice, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_SailToPetalburg::
	call EventScript_BackupMrBrineyLocation
	setobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN, 0
	setobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN, 0
	applymovement LOCALID_DEWFORD_BRINEY, DewfordTown_Movement_BrineyBoardBoat
	waitmovement 0
	removeobject LOCALID_DEWFORD_BRINEY
	applymovement LOCALID_PLAYER, DewfordTown_Movement_PlayerBoardBoat
	waitmovement 0
	hideobjectat LOCALID_PLAYER, MAP_DEWFORD_TOWN
	call Common_EventScript_PlayBrineysBoatMusic
	applymovement LOCALID_DEWFORD_BOAT, DewfordTown_Movement_SailToPetalburg
	applymovement LOCALID_PLAYER, DewfordTown_Movement_SailToPetalburg
	waitmovement 0
	showobjectat LOCALID_PLAYER, MAP_ROUTE104
	call Common_EventScript_StopBrineysBoatMusic
	applymovement LOCALID_PLAYER, DewfordTown_Movement_ExitBoatPetalburg
	waitmovement 0
	showobjectat LOCALID_PLAYER, MAP_ROUTE104
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	hideobjectat LOCALID_DEWFORD_BOAT, MAP_DEWFORD_TOWN
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 2
	resetobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN
	warp MAP_ROUTE104_MR_BRINEYS_HOUSE, 5, 4
	copyvar VAR_BRINEY_LOCATION, VAR_0x8008
	waitstate
	release
	end

DewfordTown_EventScript_SailToSlateport::
	call EventScript_BackupMrBrineyLocation
	setobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN, 0
	setobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN, 1
	applymovement LOCALID_DEWFORD_BRINEY, DewfordTown_Movement_BrineyBoardBoat
	waitmovement 0
	removeobject LOCALID_DEWFORD_BRINEY
	applymovement LOCALID_PLAYER, DewfordTown_Movement_PlayerBoardBoat
	waitmovement 0
	hideobjectat LOCALID_PLAYER, MAP_DEWFORD_TOWN
	call Common_EventScript_PlayBrineysBoatMusic
	applymovement LOCALID_DEWFORD_BOAT, DewfordTown_Movement_SailToSlateport
	applymovement LOCALID_PLAYER, DewfordTown_Movement_SailToSlateport
	waitmovement 0
	call Common_EventScript_StopBrineysBoatMusic
	showobjectat LOCALID_PLAYER, MAP_ROUTE109
	applymovement LOCALID_PLAYER, DewfordTown_Movement_ExitBoatSlateport
	waitmovement 0
	setobjectxyperm LOCALID_ROUTE109_BRINEY, 21, 26
	addobject LOCALID_ROUTE109_BRINEY
	setobjectsubpriority LOCALID_ROUTE109_BRINEY, MAP_ROUTE109, 0
	applymovement LOCALID_ROUTE109_BRINEY, DewfordTown_Movement_BrineyExitBoat
	waitmovement 0
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY
	addobject LOCALID_ROUTE109_BOAT
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	hideobjectat LOCALID_DEWFORD_BOAT, MAP_DEWFORD_TOWN
	call_if_unset FLAG_DELIVERED_DEVON_GOODS, DewfordTown_EventScript_LandedSlateportDeliverGoods
	call_if_set FLAG_DELIVERED_DEVON_GOODS, DewfordTown_EventScript_LandedSlateport
	closemessage
	copyvar VAR_BRINEY_LOCATION, VAR_0x8008
	resetobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN
	resetobjectsubpriority LOCALID_ROUTE109_BRINEY, MAP_ROUTE109
	copyobjectxytoperm LOCALID_ROUTE109_BRINEY
	release
	end

DewfordTown_EventScript_LandedSlateportDeliverGoods::
	msgbox DewfordTown_Text_BrineyLandedInSlateportDeliverGoods, MSGBOX_DEFAULT
	return

DewfordTown_EventScript_LandedSlateport::
	msgbox DewfordTown_Text_BrineyLandedInSlateport, MSGBOX_DEFAULT
	return

DewfordTown_Movement_SailToPetalburg:
	walk_up
	walk_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

DewfordTown_Movement_SailToSlateport:
	walk_right
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

DewfordTown_Movement_PlayerBoardBoat:
	walk_right
	walk_up
	step_end

DewfordTown_Movement_ExitBoatPetalburg:
	walk_up
	walk_up
	walk_up
	step_end

DewfordTown_Movement_ExitBoatSlateport:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

DewfordTown_Movement_BrineyBoardBoat:
	walk_up
	step_end

DewfordTown_Movement_BrineyExitBoat:
	walk_up
	walk_up
	step_end

DewfordTown_EventScript_TrendyPhraseBoy::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	msgbox DewfordTown_Text_XIsTheBiggestHappeningThingRight, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_ConfirmTrendyPhrase
	goto_if_eq VAR_RESULT, NO, DewfordTown_EventScript_RejectTrendyPhrase
	end

DewfordTown_EventScript_ConfirmTrendyPhrase::
	msgbox DewfordTown_Text_YeahDefinitionOfInRightNow, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_RejectTrendyPhrase::
	msgbox DewfordTown_Text_TellMeWhatsNewAndIn, MSGBOX_DEFAULT
	setvar VAR_0x8004, EASY_CHAT_TYPE_TRENDY_PHRASE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_EventScript_GiveNewTrendyPhrase
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_CancelNewTrendyPhrase
	end

DewfordTown_EventScript_GiveNewTrendyPhrase::
	incrementgamestat GAME_STAT_STARTED_TRENDS
	goto_if_eq VAR_0x8004, FALSE, DewfordTown_EventScript_PhraseNotTrendyEnough
	msgbox DewfordTown_Text_OfCourseIKnowAboutThat, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_CancelNewTrendyPhrase::
	msgbox DewfordTown_Text_HearOfAnyTrendsComeShareWithMe, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_PhraseNotTrendyEnough::
	msgbox DewfordTown_Text_XHuhIThinkYIsCool, MSGBOX_DEFAULT
	release
	end

DewfordTown_Text_TinyIslandCommunity:
	.string "FAUSTAUHAVEN ist eigentlich eine\n"
	.string "friedliche kleine Insel…\p"
	.string "Aber bei Ebbe hört man aus Richtung\n"
	.string "der GRANITHÖHLE neuerdings ein\l"
	.string "seltsames, tiefes Brummen.$"

DewfordTown_Text_TownSign:
	.string "FAUSTAUHAVEN\n"
	.string "“Ein kleines Nest mitten im Meer.”$"

DewfordTown_Text_GymSign:
	.string "Pokémon-ARENA FAUSTAUHAVEN\n"
	.string "LEITER: KAMILLO\l"
	.string "“Eine Welle voller Power!”$"

DewfordTown_Text_HallSign:
	.string "FAUSTAUHAVEN HALLE\n"
	.string "“Alle Trends an einem Ort!”$"

Route104_Text_LandedInDewfordDeliverLetter:
	.string "MR. BRACK: Sicher angelegt! Das hier\n"
	.string "ist FAUSTAUHAVEN.\p"
	.string "Hast du es draußen gespürt? Das Meer\n"
	.string "war um die Insel herum unheimlich\l"
	.string "still - fast wie vor einem Sturm.\p"
	.string "TROY hält sich meistens in der\n"
	.string "GRANITHÖHLE im Nordwesten auf. Bring\l"
	.string "ihm MR. TRUMMs BRIEF. Ich warte hier.$"

DewfordTown_Text_SetSailBackToPetalburg:
	.string "MR. BRACK: Hast du TROY den BRIEF\n"
	.string "schon übergeben?\p"
	.string "Oder sollen wir zuerst zurück nach\n"
	.string "BLÜTENBURG fahren?$"

DewfordTown_Text_PetalburgWereSettingSail2:
	.string "MR. BRACK: Verstanden, Kurs zurück\n"
	.string "nach BLÜTENBURG!\p"
	.string "Anker lichten! PECKO, wir fahren\n"
	.string "wieder heimwärts!$"

DewfordTown_Text_PetalburgWereSettingSail:
	.string "MR. BRACK: Zurück nach BLÜTENBURG\n"
	.string "also. Wird gemacht!\p"
	.string "Anker lichten! PECKO, Kurs Nordost!$"

DewfordTown_Text_SlateportWereSettingSail:
	.string "MR. BRACK: GRAPHITPORT CITY! Dann\n"
	.string "bringen wir die Teile zu KAPT. BRIGG.\p"
	.string "Halt dich gut fest - draußen auf dem\n"
	.string "offenen Meer ist die Strömung stark.\l"
	.string "PECKO, volle Kraft voraus!$"

DewfordTown_Text_GoDeliverIllBeWaiting:
	.string "MR. BRACK: Alles klar. Erledige erst\n"
	.string "deine Sache mit TROY - PECKO und ich\l"
	.string "behalten solange die Bucht im Blick.$"

DewfordTown_Text_BrineyLandedInDewford:
	.string "MR. BRACK: Wieder sicher in\n"
	.string "FAUSTAUHAVEN angelegt!\p"
	.string "Sag einfach Bescheid, wenn wir wieder\n"
	.string "auslaufen sollen.$"

DewfordTown_Text_WhereAreWeBound:
	.string "MR. BRACK: Das Boot ist klar zum\n"
	.string "Auslaufen. Wohin soll es gehen?$"

DewfordTown_Text_JustTellMeWhenYouNeedToSetSail:
	.string "MR. BRACK: Kein Stress. Ich halte\n"
	.string "hier am Steg die Augen offen.$"

DewfordTown_Text_GettingItchToFish:
	.string "Hier ist DER Spot zum Angeln!\n"
	.string "Willst du mal dein Glück probieren?$"

DewfordTown_Text_GiveYouOneOfMyRods:
	.string "Ich spür, du hast Anglergeist!\p"
	.string "Hier - nimm eine meiner ANGELn!$"

DewfordTown_Text_ThrowInFishingAdvice:
DewfordTown_Text_FishingAdvice:
	.string "Und jetzt noch ein paar Tipps vom Profi:\p"
	.string "Sieh dir das Wasser an, dann benutze\n"
	.string "die ANGEL.\p"
	.string "Wenn etwas anbeißt - bleib ruhig,\n"
	.string "dann hol sie ein.\p"
	.string "Manchmal klappt’s direkt, manchmal\n"
	.string "brauchst du Geduld. Bleib dran!$"

DewfordTown_Text_ThatsTooBadThen:
	.string "Oh… kein Bock?\n"
	.string "Naja, dann halt später vielleicht.$"

DewfordTown_Text_HowsYourFishing:
	.string "Yeah!\n"
	.string "Wie läuft’s mit der ANGEL?$"

DewfordTown_Text_GreatHaulInSomeBigOnes:
	.string "Echt jetzt?\n"
	.string "Nice, Petri heil!$"

DewfordTown_Text_XIsTheBiggestHappeningThingRight:
	.string "Ich bin total im Trend-Game!\p"
	.string "Kennst du “{STR_VAR_1}” schon?\p"
	.string "Natürlich kennst du’s!\n"
	.string "Das ist aktuell DAS Ding!\p"
	.string "Egal wo du herkommst -\n"
	.string "“{STR_VAR_1}” ist einfach Kult.$"

DewfordTown_Text_TellMeWhatsNewAndIn:
	.string "Wie jetzt?! “{STR_VAR_1}” ist durch?\p"
	.string "Dann erzähl mal, was jetzt Hype ist!$"

DewfordTown_Text_OfCourseIKnowAboutThat:
	.string "“{STR_VAR_2}”? … Äh… klar!\p"
	.string "Ich bin sowas von im Bild!\n"
	.string "“{STR_VAR_2}” ist total angesagt!\p"
	.string "“{STR_VAR_1}” war gestern -\n"
	.string "heute ist “{STR_VAR_2}” angesagt!$"

DewfordTown_Text_XHuhIThinkYIsCool:
	.string "“{STR_VAR_2}” ist nice, aber ich bleib bei\n"
	.string "“{STR_VAR_1}”. Das ist mein Ding.$"

DewfordTown_Text_HearOfAnyTrendsComeShareWithMe:
	.string "Wenn du coole Trends hörst -\n"
	.string "sag mir sofort Bescheid!$"

DewfordTown_Text_YeahDefinitionOfInRightNow:
	.string "Ganz genau!\n"
	.string "“{STR_VAR_1}” ist voll im Trend!$"

DewfordTown_EventScript_Hydropi::
	specialvar VAR_RESULT, IsWildRandomizerEnabled
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_EventScript_Hydropi_RandomizerText
	msgbox DewfordTown_Text_Hydropi, MSGBOX_NPC
	end

DewfordTown_EventScript_Hydropi_RandomizerText::
	msgbox DewfordTown_Text_HydropiRandomizer, MSGBOX_NPC
	end

DewfordTown_Text_Hydropi:
	.string "Hey {PLAYER}!\p"
	.string "Wie gehts, wie stehts?\n"
	.string "Tipp:\p"
	.string "In dieser Stadt versteckt sich ein\n"
	.string "Starter aus der 3 Generation mit\l"
	.string "einer Spawnrate von 30%!\p"
	.string "Welches es ist, musst du selbst\n"
	.string "herausfinden :D !$"

DewfordTown_Text_HydropiRandomizer:
	.string "Tipp:\p"
	.string "Wild-Randomizer ist aktiv.\n"
	.string "Der feste Starter-Hinweis\l"
	.string "gilt deshalb hier nicht.\p"
	.string "Die Wild-Spawns werden über deinen\n"
	.string "Seed neu gemappt!$"

DewfordTown_Text_BrineyBoatBroken:
	.string "MR. BRACK: Oh weh!\n"
	.string "Der Motor meines Bootes ist hinüber…\p"
	.string "Tut mir leid, {PLAYER}, wir kommen\n"
	.string "hier erstmal nicht weg.$"

DewfordTown_Text_PlayerAlphaOver:
	.string "{COLOR PLAYER_CLR}{PLAYER}: Hm…\p"
	.string "Ich glaube, das war's mit dieser Alpha.\n"
	.string "Ich habe alles erledigt, was möglich war.\p"
	.string "Jetzt heißt es warten, bis die nächste\n"
	.string "Version verfügbar ist.\p"
	.string "Ich könnte die Höhle nochmal\n"
	.string "erkundigen, ob ich etwas übersehen\l"
	.string "habe, oder ob ich von dort aus wieder\n"
	.string "zurück nach Metarost City komme.{COLOR WHITE}$"

DewfordTown_Text_BrineyBoatRepaired:
	.string "MR. BRACK: Gut! Alles ist wieder\n"
	.string "startklar und die See lässt uns durch.\p"
	.string "Wohin setzen wir jetzt Kurs?$"

DewfordTown_Text_ReturnToMrTrumm:
	.string "Mr. Brack: Warte, {PLAYER}!\p"
	.string "MR. TRUMM in METAROST wollte dich\n"
	.string "nochmal sehen. Irgendwas von einem\l"
	.string "Dankeschön.\p"
	.string "Nach GRAPHITPORT fahr ich erst, wenn\n"
	.string "das erledigt ist. Soll ich dich zur\l"
	.string "Hütte auf ROUTE 104 bringen?$"

DewfordTown_Text_ReturnDevonPapersFirst:
	.string "Mr. Brack: DEVON hat Bescheid gesagt.\n"
	.string "Ohne die gestohlenen Unterlagen geht\l"
	.string "die Fahrt nach GRAPHITPORT nicht.\p"
	.string "Hol die Papiere zurück und bring sie\n"
	.string "zur Empfangsdame. Bis dahin fahre ich\l"
	.string "dich nur zur Hütte. Einverstanden?$"

DewfordTown_EventScript_NyxNQ2Nora::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ2_DONE, DewfordTown_EventScript_NyxNQ2NoraDone
	goto_if_set FLAG_NYX_NQ2_STEP, DewfordTown_EventScript_NyxNQ2NoraReward
	goto_if_set FLAG_NYX_NQ2_STARTED, DewfordTown_EventScript_NyxNQ2NoraWaiting
	msgbox DewfordTown_Text_NyxNQ2NoraIntro, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ2_STARTED
	release
	end

DewfordTown_EventScript_NyxNQ2NoraWaiting::
	msgbox DewfordTown_Text_NyxNQ2NoraWaiting, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_NyxNQ2NoraReward::
	msgbox DewfordTown_Text_NyxNQ2NoraReward, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_HYPER_POTION, 3
	setflag FLAG_NYX_NQ2_DONE
	msgbox DewfordTown_Text_NyxNQ2NoraAfter, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_NyxNQ2NoraDone::
	msgbox DewfordTown_Text_NyxNQ2NoraDone, MSGBOX_DEFAULT
	release
	end

DewfordTown_Text_NyxNQ2NoraIntro:
	.string "NORA: Hörst du das auch? Ein tiefes\n"
	.string "Summen tief unter der See…\p"
	.string "Mein Assistent TIMO wartet am Eingang\n"
	.string "der GRANITHÖHLE mit unserer Sonde,\l"
	.string "aber die Höhlen-POKéMON sind unruhig.\p"
	.string "Kannst du nach ihm sehen und mir\n"
	.string "seine Messdaten holen?$"

DewfordTown_Text_NyxNQ2NoraWaiting:
	.string "NORA: TIMO steht direkt im Eingang\n"
	.string "der GRANITHÖHLE. Bitte hol seine\l"
	.string "Messdaten!$"

DewfordTown_Text_NyxNQ2NoraReward:
	.string "NORA: Du hast die Daten von TIMO!\n"
	.string "Mal sehen…\p"
	.string "Unglaublich: Dieses tiefe Summen\n"
	.string "kommt von weit unter dem Meeresboden\l"
	.string "- und selbst alte POKéMON reagieren\l"
	.string "darauf!\p"
	.string "Nimm das hier als Dank für deine\n"
	.string "Hilfe!$"

DewfordTown_Text_NyxNQ2NoraAfter:
	.string "NORA: ZAUBERWASSER stärkt jede\n"
	.string "Wasser-Attacke auf deiner Reise.$"

DewfordTown_Text_NyxNQ2NoraDone:
	.string "NORA: Ich werte TIMOs Daten weiter\n"
	.string "aus - danke nochmal!$"
