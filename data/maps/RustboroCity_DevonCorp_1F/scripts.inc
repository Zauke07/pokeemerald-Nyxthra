RustboroCity_DevonCorp_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_1F_OnFrame
	.byte 0

RustboroCity_DevonCorp_1F_OnTransition:
	call_if_unset FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_BlockStairs
	call RustboroCity_DevonCorp_1F_EventScript_SetupPapersEvent
	call RustboroCity_DevonCorp_1F_EventScript_StoryOldSaveCompat
	end

@ Alte Spielstände: Wer die Unterlagen schon vor der Story-Verzweigung
@ zurückgegeben hat, bekommt den neutralen Weg A ("zurückgegeben") eingetragen.
@ Keine Szene, keine Zusatzbelohnung.
RustboroCity_DevonCorp_1F_EventScript_StoryOldSaveCompat::
	goto_if_unset FLAG_RETURNED_DEVON_PAPERS, Common_EventScript_NopReturn
	goto_if_set FLAG_NYX_STORY_N1_DONE, Common_EventScript_NopReturn
	setvar VAR_0x8006, 1
	call RustboroCity_DevonCorp_1F_EventScript_StoryWriteChoice
	setflag FLAG_NYX_STORY_N1_DONE
	setflag FLAG_NYX_STORY_N1_REWARD
	return

RustboroCity_DevonCorp_1F_OnFrame:
	map_script_2 VAR_TEMP_0, 1, RustboroCity_DevonCorp_1F_EventScript_TheftScene
	.2byte 0

@ Szene nur, wenn der EP-Teiler gerade geholt wurde und der Spieler Graphitport
@ bzw. die Rosalhöhle auf einem alten Spielstand noch nicht hinter sich hat.
RustboroCity_DevonCorp_1F_EventScript_SetupPapersEvent::
	setflag FLAG_HIDE_DEVON_PAPERS_GRUNT
	setvar VAR_TEMP_0, 0
	goto_if_set FLAG_RETURNED_DEVON_PAPERS, Common_EventScript_NopReturn
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, Common_EventScript_NopReturn
	goto_if_set FLAG_VISITED_SLATEPORT_CITY, Common_EventScript_NopReturn
	goto_if_set FLAG_DEFEATED_ROSAL_JESSIE, Common_EventScript_NopReturn
	goto_if_unset FLAG_RECEIVED_EXP_SHARE, Common_EventScript_NopReturn
	goto_if_set FLAG_DEVON_PAPERS_STOLEN, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_DEVON_PAPERS_GRUNT
	setvar VAR_TEMP_0, 1
	return

RustboroCity_DevonCorp_1F_EventScript_BlockStairs::
	setobjectxyperm LOCALID_DEVON_CORP_STAIR_GUARD, 14, 2
	setobjectmovementtype LOCALID_DEVON_CORP_STAIR_GUARD, MOVEMENT_TYPE_FACE_DOWN
	return

RustboroCity_DevonCorp_1F_EventScript_Employee::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright
	msgbox RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright::
	msgbox RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered::
	msgbox RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StairGuard::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome::
	msgbox RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_Greeter::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_PAPERS, RustboroCity_DevonCorp_1F_EventScript_PapersReturned
	goto_if_set FLAG_GOT_DEVON_PAPERS, RustboroCity_DevonCorp_1F_EventScript_ReceivePapers
	goto_if_set FLAG_DEVON_PAPERS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_PleaseRetrievePapers
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_PleaseRetrievePapers::
	msgbox RustboroCity_DevonCorp_1F_Text_PleaseRetrievePapers, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_ReceivePapers::
	msgbox RustboroCity_DevonCorp_1F_Text_YouHaveThePapers, MSGBOX_DEFAULT
	goto_if_set FLAG_NYX_STORY_N1_DONE, RustboroCity_DevonCorp_1F_EventScript_HandOverPapers
	msgbox RustboroCity_DevonCorp_1F_Text_StoryAskPapers, MSGBOX_DEFAULT
RustboroCity_DevonCorp_1F_EventScript_StoryChoice::
	multichoice 0, 0, MULTI_NYX_STORY_DEVON_PAPERS, FALSE
	switch VAR_RESULT
	case 0, RustboroCity_DevonCorp_1F_EventScript_StoryChoiceA
	case 1, RustboroCity_DevonCorp_1F_EventScript_StoryChoiceB
	case 2, RustboroCity_DevonCorp_1F_EventScript_StoryChoiceC
	goto RustboroCity_DevonCorp_1F_EventScript_StoryChoiceAskAgain   @ B-Taste: nochmal fragen

RustboroCity_DevonCorp_1F_EventScript_StoryChoiceAskAgain::
	msgbox RustboroCity_DevonCorp_1F_Text_StoryAskAgain, MSGBOX_DEFAULT
	goto RustboroCity_DevonCorp_1F_EventScript_StoryChoice

@ A: Sofort zurückgeben - Devon vertraut dir voll.
RustboroCity_DevonCorp_1F_EventScript_StoryChoiceA::
	msgbox RustboroCity_DevonCorp_1F_Text_StoryChoiceA, MSGBOX_DEFAULT
	setvar VAR_0x8006, 1
	goto RustboroCity_DevonCorp_1F_EventScript_StoryChoiceDone

@ B: Erst selbst lesen - du erfährst vom Resonanz-Stabilisator und ORRE.
RustboroCity_DevonCorp_1F_EventScript_StoryChoiceB::
	msgbox RustboroCity_DevonCorp_1F_Text_StoryChoiceB, MSGBOX_DEFAULT
	setvar VAR_0x8006, 2
	goto RustboroCity_DevonCorp_1F_EventScript_StoryChoiceDone

@ C: Heimlich kopieren - du behältst eine Abschrift, Devon wird später misstrauisch.
RustboroCity_DevonCorp_1F_EventScript_StoryChoiceC::
	closemessage
	applymovement LOCALID_DEVON_CORP_GREETER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	msgbox RustboroCity_DevonCorp_1F_Text_StoryChoiceC_Copy, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 16
	applymovement LOCALID_DEVON_CORP_GREETER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_DEVON_CORP_GREETER, Common_Movement_QuestionMark
	waitmovement 0
	msgbox RustboroCity_DevonCorp_1F_Text_StoryChoiceC_Pale, MSGBOX_DEFAULT
	setvar VAR_0x8006, 3
RustboroCity_DevonCorp_1F_EventScript_StoryChoiceDone::
	call RustboroCity_DevonCorp_1F_EventScript_StoryWriteChoice
	setflag FLAG_NYX_STORY_N1_DONE

@ Bestehender Ablauf: Unterlagen übergeben, Glücks-Ei, Erklärung.
RustboroCity_DevonCorp_1F_EventScript_HandOverPapers::
	checkitemspace ITEM_LUCKY_EGG, 1
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_1F_EventScript_LuckyEggBagFull
	setvar VAR_0x8004, ITEM_DEVON_PAPERS
	call Common_EventScript_PlayerHandedOverTheItem
	setflag FLAG_RETURNED_DEVON_PAPERS
	msgbox RustboroCity_DevonCorp_1F_Text_DevonThanksTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_LUCKY_EGG
	msgbox RustboroCity_DevonCorp_1F_Text_ExplainLuckyEgg, MSGBOX_DEFAULT
	goto RustboroCity_DevonCorp_1F_EventScript_StoryBonus

RustboroCity_DevonCorp_1F_EventScript_LuckyEggBagFull::
	msgbox RustboroCity_DevonCorp_1F_Text_LuckyEggBagFull, MSGBOX_DEFAULT
	release
	end

@ Zusatzbelohnung je Weg. Ist der Beutel voll, bleibt sie offen und wird
@ beim nächsten Ansprechen nachgereicht.
RustboroCity_DevonCorp_1F_EventScript_StoryBonus::
	goto_if_set FLAG_NYX_STORY_N1_REWARD, RustboroCity_DevonCorp_1F_EventScript_StoryBonusEnd
	goto_if_unset FLAG_NYX_STORY_N1_DONE, RustboroCity_DevonCorp_1F_EventScript_StoryBonusEnd
	call RustboroCity_DevonCorp_1F_EventScript_StoryReadChoice
	goto_if_eq VAR_RESULT, 2, RustboroCity_DevonCorp_1F_EventScript_StoryBonusB
	goto_if_eq VAR_RESULT, 3, RustboroCity_DevonCorp_1F_EventScript_StoryBonusC
	checkitemspace ITEM_MAX_REVIVE, 1
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_1F_EventScript_StoryBonusBagFull
	msgbox RustboroCity_DevonCorp_1F_Text_StoryBonusA, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	goto RustboroCity_DevonCorp_1F_EventScript_StoryBonusGiven

RustboroCity_DevonCorp_1F_EventScript_StoryBonusB::
	checkitemspace ITEM_TM46, 1
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_1F_EventScript_StoryBonusBagFull
	msgbox RustboroCity_DevonCorp_1F_Text_StoryBonusB, MSGBOX_DEFAULT
	giveitem ITEM_TM46
	goto RustboroCity_DevonCorp_1F_EventScript_StoryBonusGiven

RustboroCity_DevonCorp_1F_EventScript_StoryBonusC::
	checkitemspace ITEM_NUGGET, 1
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_1F_EventScript_StoryBonusBagFull
	msgbox RustboroCity_DevonCorp_1F_Text_StoryBonusC, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET
RustboroCity_DevonCorp_1F_EventScript_StoryBonusGiven::
	setflag FLAG_NYX_STORY_N1_REWARD
RustboroCity_DevonCorp_1F_EventScript_StoryBonusEnd::
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StoryBonusBagFull::
	msgbox RustboroCity_DevonCorp_1F_Text_StoryBonusBagFull, MSGBOX_DEFAULT
	release
	end

@ Schreibt VAR_0x8006 (1 = A, 2 = B, 3 = C) in die Bits 0-1 von
@ VAR_NYX_STORY_CHOICES und lässt die Bits der Entscheidungen 2-4 unverändert.
@ (Es gibt keine Bit-Operationen im Skript, daher wird gerechnet.)
RustboroCity_DevonCorp_1F_EventScript_StoryWriteChoice::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
	setvar VAR_0x8008, 0
RustboroCity_DevonCorp_1F_EventScript_StoryWriteStrip::
	goto_if_lt VAR_0x8007, 4, RustboroCity_DevonCorp_1F_EventScript_StoryWriteStripped
	subvar VAR_0x8007, 4
	addvar VAR_0x8008, 4
	goto RustboroCity_DevonCorp_1F_EventScript_StoryWriteStrip
RustboroCity_DevonCorp_1F_EventScript_StoryWriteStripped::
	copyvar VAR_NYX_STORY_CHOICES, VAR_0x8008
	goto_if_eq VAR_0x8006, 2, RustboroCity_DevonCorp_1F_EventScript_StoryWriteB
	goto_if_eq VAR_0x8006, 3, RustboroCity_DevonCorp_1F_EventScript_StoryWriteC
	addvar VAR_NYX_STORY_CHOICES, 1
	return
RustboroCity_DevonCorp_1F_EventScript_StoryWriteB::
	addvar VAR_NYX_STORY_CHOICES, 2
	return
RustboroCity_DevonCorp_1F_EventScript_StoryWriteC::
	addvar VAR_NYX_STORY_CHOICES, 3
	return

@ Liefert die Entscheidung 1 (Bits 0-1 von VAR_NYX_STORY_CHOICES) in VAR_RESULT.
RustboroCity_DevonCorp_1F_EventScript_StoryReadChoice::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
RustboroCity_DevonCorp_1F_EventScript_StoryReadStrip::
	goto_if_lt VAR_0x8007, 4, RustboroCity_DevonCorp_1F_EventScript_StoryReadDone
	subvar VAR_0x8007, 4
	goto RustboroCity_DevonCorp_1F_EventScript_StoryReadStrip
RustboroCity_DevonCorp_1F_EventScript_StoryReadDone::
	copyvar VAR_RESULT, VAR_0x8007
	return

RustboroCity_DevonCorp_1F_EventScript_PapersReturned::
	goto_if_unset FLAG_NYX_STORY_N1_REWARD, RustboroCity_DevonCorp_1F_EventScript_StoryBonusLate
	goto_if_unset FLAG_NYX_STORY_N1_DONE, RustboroCity_DevonCorp_1F_EventScript_PapersReturnedDefault
	call RustboroCity_DevonCorp_1F_EventScript_StoryReadChoice
	goto_if_eq VAR_RESULT, 2, RustboroCity_DevonCorp_1F_EventScript_PapersReturnedB
	goto_if_eq VAR_RESULT, 3, RustboroCity_DevonCorp_1F_EventScript_PapersReturnedC
	msgbox RustboroCity_DevonCorp_1F_Text_StoryAfterA, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_PapersReturnedB::
	msgbox RustboroCity_DevonCorp_1F_Text_StoryAfterB, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_PapersReturnedC::
	msgbox RustboroCity_DevonCorp_1F_Text_StoryAfterC, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_PapersReturnedDefault::
	msgbox RustboroCity_DevonCorp_1F_Text_PapersReturned, MSGBOX_DEFAULT
	release
	end

@ Zusatzbelohnung war beim Abgeben nicht möglich (Beutel voll): jetzt nachreichen.
RustboroCity_DevonCorp_1F_EventScript_StoryBonusLate::
	goto_if_unset FLAG_NYX_STORY_N1_DONE, RustboroCity_DevonCorp_1F_EventScript_PapersReturnedDefault
	goto RustboroCity_DevonCorp_1F_EventScript_StoryBonus

RustboroCity_DevonCorp_1F_EventScript_PapersGrunt::
	end

RustboroCity_DevonCorp_1F_EventScript_TheftScene::
	lockall
	setvar VAR_TEMP_0, 0
	delay 16
	playse SE_PIN
	applymovement LOCALID_DEVON_PAPERS_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	delay 16
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 6, RustboroCity_DevonCorp_1F_EventScript_GruntExitWest
	applymovement LOCALID_DEVON_PAPERS_GRUNT, RustboroCity_DevonCorp_1F_Movement_GruntExitEast
	waitmovement 0
	goto RustboroCity_DevonCorp_1F_EventScript_TheftAfterGrunt

RustboroCity_DevonCorp_1F_EventScript_GruntExitWest::
	applymovement LOCALID_DEVON_PAPERS_GRUNT, RustboroCity_DevonCorp_1F_Movement_GruntExitWest
	waitmovement 0
RustboroCity_DevonCorp_1F_EventScript_TheftAfterGrunt::
	playse SE_EXIT
	removeobject LOCALID_DEVON_PAPERS_GRUNT
	setflag FLAG_HIDE_DEVON_PAPERS_GRUNT
	delay 16
	playse SE_PIN
	applymovement LOCALID_DEVON_CORP_GREETER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_DEVON_CORP_GREETER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox RustboroCity_DevonCorp_1F_Text_HaltStop, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call RustboroCity_DevonCorp_1F_EventScript_WalkToGreeter
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox RustboroCity_DevonCorp_1F_Text_PapersStolen, MSGBOX_DEFAULT
	setflag FLAG_DEVON_PAPERS_STOLEN
	releaseall
	end

@ Nach einem Warp steht der Spieler typischerweise ein Feld vor der Warp-Kachel
@ (Treppe: 14,2 statt 14,1; Tür: 5/6,7 statt 5/6,8).
RustboroCity_DevonCorp_1F_EventScript_WalkToGreeter::
	goto_if_eq VAR_0x8004, 14, RustboroCity_DevonCorp_1F_EventScript_WalkFromStairs
	goto_if_eq VAR_0x8004, 6, RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorRight
	goto_if_eq VAR_0x8004, 5, RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorLeft
	return

RustboroCity_DevonCorp_1F_EventScript_WalkFromStairs::
	goto_if_eq VAR_0x8005, 1, RustboroCity_DevonCorp_1F_EventScript_WalkFromStairsY1
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_1F_Movement_WalkFromStairsY2
	waitmovement 0
	return

RustboroCity_DevonCorp_1F_EventScript_WalkFromStairsY1::
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_1F_Movement_WalkFromStairsY1
	waitmovement 0
	return

RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorLeft::
	goto_if_eq VAR_0x8005, 8, RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorLeftY8
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_1F_Movement_WalkFromDoorLeftY7
	waitmovement 0
	return

RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorLeftY8::
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_1F_Movement_WalkFromDoorLeftY8
	waitmovement 0
	return

RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorRight::
	goto_if_eq VAR_0x8005, 8, RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorRightY8
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_1F_Movement_WalkFromDoorRightY7
	waitmovement 0
	return

RustboroCity_DevonCorp_1F_EventScript_WalkFromDoorRightY8::
	applymovement LOCALID_PLAYER, RustboroCity_DevonCorp_1F_Movement_WalkFromDoorRightY8
	waitmovement 0
	return

RustboroCity_DevonCorp_1F_Movement_GruntExitEast:
	walk_fast_down
	walk_fast_left
	walk_fast_down
	step_end

RustboroCity_DevonCorp_1F_Movement_GruntExitWest:
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_down
	step_end

RustboroCity_DevonCorp_1F_Movement_WalkFromDoorLeftY8:
	walk_up
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_1F_Movement_WalkFromDoorLeftY7:
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_1F_Movement_WalkFromDoorRightY8:
	walk_up
	walk_up
	walk_up
	walk_left
	step_end

RustboroCity_DevonCorp_1F_Movement_WalkFromDoorRightY7:
	walk_up
	walk_up
	walk_left
	step_end

RustboroCity_DevonCorp_1F_Movement_WalkFromStairsY1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_1F_Movement_WalkFromStairsY2:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp::
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_StaffGotRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RocksMetalDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_ProductsDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_ProductDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp:
	.string "Willkommen bei DEVON CORPORATION!\n"
	.string "Die Firma für alles, was das\l"
	.string "Leben besser macht.\p"
    .string "Medizin, Items, Technik - wir ent-\n"
	.string "wickeln, was dein Abenteuer beflügelt.$"

RustboroCity_DevonCorp_1F_Text_StaffGotRobbed:
	.string "Puh… Eines unserer Forscherteams wurde\n"
	.string "tatsächlich beklaut.\p"
    .string "Voll peinlich, ehrlich gesagt.$"

RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct:
	.string "Whoa, du hast die TURBOTRETER an?!\n"
	.string "Die stammen aus unserem Labor!\p"
	.string "Es ist immer cool zu sehen, wenn\n"
	.string "unsere Erfindungen im Einsatz sind.$"

RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright:
	.string "Das geklaute Paket?\p"
	.string "Klar, das war wichtig - aber damit anfangen\n"
	.string "kann der Dieb nix ohne die Anleitung.\p"
	.string "Ehrlich gesagt… der war nicht gerade\n"
	.string "die hellste Kerze auf der Torte.$"

RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered:
	.string "Na das klingt doch gut!\n"
	.string "Unsere DEVON-WAREN sind wieder zurück.$"

RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter:
	.string "Sorry, hier ist Schluss.\n"
	.string "Zutritt nur mit DEVON-Ausweis.$"

RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed:
	.string "Echt jetzt… Wie konnte das passieren?\n"
	.string "Wir bauen Hightech, aber werden beklaut.$"

RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere:
	.string "Hey, schön dich wiederzusehen!\n"
	.string "Komm jederzeit vorbei!$"

RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay:
	.string "In der Vitrine funkeln alte Gesteins- und\n"
	.string "Metallproben. Eine Tafel erklärt alles…\p"
	.string "“DEVON startete klein - mit Steinen aus\n"
	.string "Steinbrüchen und Metall aus\l"
    .string "Sandfeilspänen.\p"
	.string "“Heute liefern wir alles: von Hightech-Zeug\n"
	.string "bis zu coolen Tools für Trainer.$"

RustboroCity_DevonCorp_1F_Text_ProductDisplay:
	.string "Die Glasvitrine ist voll mit Geräten,\n"
	.string "die nach Zukunft aussehen.\p"
	.string "Eine Infotafel erklärt:\p"
	.string "“Neben Industrieprodukten stellt DEVON\n"
	.string "jetzt auch Trainer-Gadgets her.\p"
	.string "“Zum Beispiel POKéBÄLLE und POKéNAVs -\n"
	.string "alles, was dein Abenteuer braucht.”$"

RustboroCity_DevonCorp_1F_Text_HaltStop:
	.string "Halt, stopp!$"

RustboroCity_DevonCorp_1F_Text_PapersStolen:
	.string "Ein TEAM ROCKET-Rüpel hat uns wichtige\n"
	.string "Projektunterlagen gestohlen!\p"
	.string "Er ist zur Tür raus und in Richtung\n"
	.string "ROSALTSTADT geflohen.\p"
	.string "Ohne diese Unterlagen dürfen wir das\n"
	.string "Projekt nicht fortsetzen.\p"
	.string "Bitte, hol sie zurück! Sonst kommen wir\n"
	.string "hier nicht weiter.$"

RustboroCity_DevonCorp_1F_Text_PleaseRetrievePapers:
	.string "Bitte bring die Projektunterlagen\n"
	.string "zurück! Der Rüpel ist in Richtung\l"
	.string "ROSALTSTADT geflohen.\p"
	.string "Die Rosalhöhle dort kommt mir\n"
	.string "verdächtig vor.$"

RustboroCity_DevonCorp_1F_Text_YouHaveThePapers:
	.string "Du hast die Unterlagen! Oh, vielen Dank!$"

RustboroCity_DevonCorp_1F_Text_DevonThanksTakeThis:
	.string "Als Dankeschön von DEVON\n"
	.string "nimm bitte das hier.$"

RustboroCity_DevonCorp_1F_Text_ExplainLuckyEgg:
	.string "Das Glücks-Ei verdoppelt die EP des\n"
	.string "Pokémon, das es trägt. Zusammen mit\l"
	.string "dem EP-Teiler macht das die Reise\l"
	.string "leichter.\p"
	.string "Und Mr. Brack kann dich jetzt auch\n"
	.string "wieder nach GRAPHITPORT bringen.$"

RustboroCity_DevonCorp_1F_Text_LuckyEggBagFull:
	.string "Dein Beutel ist voll…\n"
	.string "Mach bitte erst Platz, dann gebe ich\l"
	.string "dir die Belohnung.$"

RustboroCity_DevonCorp_1F_Text_PapersReturned:
	.string "Vielen Dank nochmal. MR. TRUMM war\n"
	.string "sehr erleichtert.$"

@ --- Story-Verzweigung, Entscheidung 1: Die Devon-Unterlagen ---

RustboroCity_DevonCorp_1F_Text_StoryAskPapers:
	.string "Bevor ich sie wegschließe …\n"
	.string "Darf ich fragen, ob du\l"
	.string "hineingesehen hast?\p"
	.string "MR. TRUMM hat gesagt, diese Papiere\n"
	.string "seien sehr heikel.$"

RustboroCity_DevonCorp_1F_Text_StoryAskAgain:
	.string "Nur eine kurze Frage, bevor ich sie\n"
	.string "wegschließe: Hast du hineingesehen?$"

RustboroCity_DevonCorp_1F_Text_StoryChoiceA:
	.string "{PLAYER}: Nein. Ich habe sie nicht\n"
	.string "angerührt.\p"
	.string "Danke. Ehrlichkeit ist bei DEVON\n"
	.string "mehr wert als alles andere.\p"
	.string "MR. TRUMM wird sich das merken.$"

RustboroCity_DevonCorp_1F_Text_StoryChoiceB:
	.string "Du öffnest die Mappe.\p"
	.string "Baupläne: “RESONANZ-STABILISATOR”.\n"
	.string "Damit lässt sich die HERZSPERRE\l"
	.string "lösen … oder verstärken.\p"
	.string "Am Rand steht ein Vermerk:\n"
	.string "“Käufer: ORRE. Lieferung über\l"
	.string "SCHACHT.”\p"
	.string "{PLAYER}: Jetzt weiß ich, warum\n"
	.string "TEAM ROCKET sie haben wollte.$"

RustboroCity_DevonCorp_1F_Text_StoryChoiceC_Copy:
	.string "Während die Empfangsdame sich zum\n"
	.string "Schrank dreht, fertigst du schnell\l"
	.string "eine Abschrift an.\p"
	.string "Dein Herz klopft. Sie dreht sich\n"
	.string "wieder um und lächelt.$"

RustboroCity_DevonCorp_1F_Text_StoryChoiceC_Pale:
	.string "Alles in Ordnung?\n"
	.string "Du siehst etwas blass aus.$"

RustboroCity_DevonCorp_1F_Text_StoryBonusA:
	.string "Und weil du so ehrlich warst,\n"
	.string "noch etwas von MR. TRUMM persönlich.$"

RustboroCity_DevonCorp_1F_Text_StoryBonusB:
	.string "Du hast sie also gelesen …\n"
	.string "Nun, Wissen verpflichtet.\p"
	.string "Nimm das hier. Vielleicht hilft es\n"
	.string "dir, wenn du wieder auf TEAM ROCKET\l"
	.string "triffst.$"

RustboroCity_DevonCorp_1F_Text_StoryBonusC:
	.string "Hier, für deine Mühe. Du hast dir\n"
	.string "wirklich etwas verdient.$"

RustboroCity_DevonCorp_1F_Text_StoryBonusBagFull:
	.string "Oh, dein Beutel ist voll.\n"
	.string "Ich habe noch etwas für dich.\l"
	.string "Komm wieder, wenn du Platz hast.$"

RustboroCity_DevonCorp_1F_Text_StoryAfterA:
	.string "Vielen Dank nochmal. MR. TRUMM war\n"
	.string "sehr erleichtert.\p"
	.string "Er sagt, auf dich sei Verlass.$"

RustboroCity_DevonCorp_1F_Text_StoryAfterB:
	.string "Vielen Dank nochmal. MR. TRUMM war\n"
	.string "sehr erleichtert.\p"
	.string "Und … behalte für dich, was in den\n"
	.string "Unterlagen stand, ja?$"

RustboroCity_DevonCorp_1F_Text_StoryAfterC:
	.string "Vielen Dank nochmal. MR. TRUMM war\n"
	.string "sehr erleichtert.\p"
	.string "Er hat die Seiten genau geprüft.\n"
	.string "Seitdem wirkt er etwas nachdenklich.$"
