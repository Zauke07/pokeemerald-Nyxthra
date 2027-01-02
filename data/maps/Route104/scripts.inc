Route104_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route104_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, Route104_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route104_OnLoad
	.byte 0

Route104_OnFrame:
	map_script_2 VAR_BOARD_BRINEY_BOAT_STATE, 1, Route104_EventScript_StartSailToDewford
	.2byte 0

Route104_EventScript_StartSailToDewford::
	lockall
	goto Route104_EventScript_SailToDewford
	end

Route104_OnTransition:
	call Common_EventScript_SetupRivalGfxId_FromPlayerStyle
	call Route104_EventScript_TrySetRivalPos
	call Route104_EventScript_ShowOrHideWhiteHerbFlorist
	call_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, Route104_EventScript_SetDroughtWeather
	end

@ Runs on MAP_SCRIPT_ON_LOAD (after InitMap() has already copied the raw,
@ unmodified layout data into the render grid) rather than ON_TRANSITION.
@ ON_TRANSITION fires BEFORE that copy (see LoadMapFromWarp/InitMapView in
@ overworld.c: RunOnTransitionMapScript() runs, then InitMap() unconditionally
@ overwrites the grid from the stored map.bin) - a metatile edit made during
@ ON_TRANSITION gets silently wiped out a moment later and never renders.
Route104_OnLoad:
	call_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, Route104_EventScript_DryUpLake
	end

@ Nyxthra story: Groudon's awakening dries up the lake by the flower shop
@ for good. Re-applied on every visit while the flag is set (cheap - it's
@ just a metatile swap).
Route104_EventScript_DryUpLake::
	special Nyxthra_DryUpRoute104Lake
	return

@ Same permanent-drought weather Groudon's awakening causes region-wide in
@ vanilla Emerald, mirroring how SootopolisCity_EventScript_SetDownpour
@ pins WEATHER_DOWNPOUR for Kyogre. Re-applied every visit since the map's
@ own default weather (WEATHER_SUNNY_CLOUDS) would otherwise take over
@ again on a fresh map load.
Route104_EventScript_SetDroughtWeather::
	setweather WEATHER_DROUGHT
	return

Route104_EventScript_ShowOrHideWhiteHerbFlorist::
	goto_if_unset FLAG_MET_PRETTY_PETAL_SHOP_OWNER, Route104_EventScript_HideWhiteHerbFlorist
	goto_if_unset FLAG_BADGE03_GET, Route104_EventScript_HideWhiteHerbFlorist
	clearflag FLAG_HIDE_ROUTE_104_WHITE_HERB_FLORIST
	return

Route104_EventScript_HideWhiteHerbFlorist::
	setflag FLAG_HIDE_ROUTE_104_WHITE_HERB_FLORIST
	return

Route104_EventScript_TrySetRivalPos::
	goto_if_ge VAR_BOARD_BRINEY_BOAT_STATE, 1, Route104_EventScript_DontSetRivalPos
	goto_if_set FLAG_MET_RIVAL_RUSTBORO, Route104_EventScript_DontSetRivalPos
	goto_if_unset FLAG_REGISTER_RIVAL_POKENAV, Route104_EventScript_DontSetRivalPos
	setobjectxyperm LOCALID_ROUTE104_RIVAL, 17, 52
	return

Route104_EventScript_DontSetRivalPos::
	return

Route104_EventScript_Rival::
	lockall
	setvar VAR_0x8008, 1
	applymovement LOCALID_ROUTE104_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	goto Route104_EventScript_RivalEncounter

Route104_EventScript_RivalTrigger::
	lockall
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_ROUTE104_STATE, 2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 10
	setvar VAR_0x8004, LOCALID_ROUTE104_RIVAL
	spawnrival_style
	clearflag FLAG_HIDE_ROUTE_104_RIVAL
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerBackUp
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalExitBrineysCottage
	waitmovement 0
	delay 20
	setvar VAR_0x8008, 0
	call RustboroCity_EventScript_PlayRivalMusic
	playse SE_PIN
	applymovement LOCALID_ROUTE104_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Common_Movement_Delay48
	waitmovement 0
	goto Route104_EventScript_RivalEncounter

Route104_EventScript_HaleyLongRangeTriggerX10::
	lockall
	goto_if_defeated TRAINER_HALEY_1, Route104_EventScript_HaleyLongRangeNoBattle
	playse SE_PIN
	special PlayTrainerEncounterMusic
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_ROUTE104_HALEY, Common_Movement_ExclamationMark
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Route104_Movement_CameraPanToHaleyFast
	waitmovement 0
	goto Route104_EventScript_HaleyApproachLeftTrigger

Route104_EventScript_HaleyLongRangeTriggerX11::
	lockall
	goto_if_defeated TRAINER_HALEY_1, Route104_EventScript_HaleyLongRangeNoBattle
	playse SE_PIN
	special PlayTrainerEncounterMusic
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_ROUTE104_HALEY, Common_Movement_ExclamationMark
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Route104_Movement_CameraPanToHaleyFast
	waitmovement 0
	goto Route104_EventScript_HaleyApproachRightTrigger

Route104_EventScript_HaleyApproachLeftTrigger::
	applymovement LOCALID_ROUTE104_HALEY, Route104_Movement_HaleyApproachFromLongRange_LeftTrigger
	applymovement LOCALID_CAMERA, Route104_Movement_CameraFollowHaley_LeftTrigger
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	goto Route104_EventScript_HaleyLongRangeBattle

Route104_EventScript_HaleyApproachRightTrigger::
	applymovement LOCALID_ROUTE104_HALEY, Route104_Movement_HaleyApproachFromLongRange_RightTrigger
	applymovement LOCALID_CAMERA, Route104_Movement_CameraFollowHaley_RightTrigger
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	goto Route104_EventScript_HaleyLongRangeBattle

Route104_EventScript_HaleyLongRangeBattle::
	goto Route104_EventScript_HaleyLongRange

Route104_EventScript_HaleyLongRangeNoBattle::
	releaseall
	end

@ Unused, shares script with Rustboro encounter instead
Route104_EventScript_PlayRivalMusic::
    lockall
    call Common_EventScript_SetupRivalMusic
	return

Route104_EventScript_RivalEncounter::
    getplayerstyle
	goto_if_eq VAR_RESULT, STYLE_BRENDAN, Route104_EventScript_MayEncounter
	goto_if_eq VAR_RESULT, STYLE_MAY, Route104_EventScript_BrendanEncounter
	goto_if_eq VAR_RESULT, STYLE_RED, Route104_EventScript_MayEncounter
	goto_if_eq VAR_RESULT, STYLE_LEAF, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_ETHAN, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_LYRA, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_LUCAS, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_DAWN, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_HILBERT, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_HILDA, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_NATE, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_ROSA, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_CALEM, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_SERENA, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_ELIO, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_SELENE, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_VICTOR, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_GLORIA, Route104_EventScript_BrendanEncounter
    goto_if_eq VAR_RESULT, STYLE_FLORIAN, Route104_EventScript_MayEncounter
    goto_if_eq VAR_RESULT, STYLE_JULIANA, Route104_EventScript_BrendanEncounter
	end

Route104_EventScript_MayEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_ROUTE_104, Route104_EventScript_MayDefeated
	goto_if_set FLAG_REGISTER_RIVAL_POKENAV, Route104_EventScript_MayAskToBattle
	setflag FLAG_REGISTER_RIVAL_POKENAV
	msgbox Route104_Text_MayWeShouldRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox Route104_Text_RegisteredMay, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerFaceRival
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalWalkSlowLeft
	msgbox Route104_Text_MayHowsYourPokedex, MSGBOX_DEFAULT
	closemessage
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalApproachPlayer
	waitmovement 0
	copyobjectxytoperm LOCALID_ROUTE104_RIVAL
	msgbox Route104_Text_MayMinesDecentLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleMay
	msgbox Route104_Text_MayHaventRaisedPokemon, MSGBOX_DEFAULT
	call Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_Movement_RivalWalkSlowLeft:
	walk_slow_left
	step_end

Route104_Movement_RivalApproachPlayer:
	walk_down
	face_right
	step_end

Route104_Movement_PlayerFaceRival:
	delay_4
	walk_in_place_faster_left
	step_end

Route104_EventScript_MayAskToBattle::
	msgbox Route104_Text_MayLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleMay
	msgbox Route104_Text_MayHaventRaisedPokemon, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_BattleMay::
	msgbox Route104_Text_MayIntro, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, Route104_EventScript_BattleMayTreecko
	case 1, Route104_EventScript_BattleMayTorchic
	case 2, Route104_EventScript_BattleMayMudkip
	end

Route104_EventScript_MayDefeated::
	msgbox Route104_Text_MayPostBattle, MSGBOX_DEFAULT
	call_if_eq VAR_0x8008, 0, Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_EventScript_RestoreMusic::
	savebgm MUS_DUMMY
	fadedefaultbgm
	return

Route104_EventScript_BattleMayTreecko::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TREECKO, Route104_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_MayDefeated
	end

Route104_EventScript_BattleMayTorchic::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TORCHIC, Route104_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_MayDefeated
	end

Route104_EventScript_BattleMayMudkip::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_MUDKIP, Route104_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_MayDefeated
	end

Route104_EventScript_BrendanEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_ROUTE_104, Route104_EventScript_BrendanDefeated
	goto_if_set FLAG_REGISTER_RIVAL_POKENAV, Route104_EventScript_BrendanAskToBattle
	setflag FLAG_REGISTER_RIVAL_POKENAV
	msgbox Route104_Text_BrendanWeShouldRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox Route104_Text_RegisteredBrendan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerFaceRival
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalWalkSlowLeft
	msgbox Route104_Text_BrendanHowsYourPokedex, MSGBOX_DEFAULT
	closemessage
	waitmovement 0
	applymovement LOCALID_ROUTE104_RIVAL, Route104_Movement_RivalApproachPlayer
	waitmovement 0
	copyobjectxytoperm LOCALID_ROUTE104_RIVAL
	msgbox Route104_Text_BrendanDoingGreatLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleBrendan
	msgbox Route104_Text_BrendanNoConfidence, MSGBOX_DEFAULT
	call Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_EventScript_BrendanAskToBattle::
	msgbox Route104_Text_BrendanLetsBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route104_EventScript_BattleBrendan
	msgbox Route104_Text_BrendanNoConfidence, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_BattleBrendan::
	msgbox Route104_Text_BrendanIntro, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, Route104_EventScript_BattleBrendanTreecko
	case 1, Route104_EventScript_BattleBrendanTorchic
	case 2, Route104_EventScript_BattleBrendanMudkip
	end

Route104_EventScript_BrendanDefeated::
	msgbox Route104_Text_BrendanPostBattle, MSGBOX_DEFAULT
	call_if_eq VAR_0x8008, 0, Route104_EventScript_RestoreMusic
	releaseall
	end

Route104_EventScript_BattleBrendanTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TREECKO, Route104_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_BrendanDefeated
	end

Route104_EventScript_BattleBrendanTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TORCHIC, Route104_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_BrendanDefeated
	end

Route104_EventScript_BattleBrendanMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_MUDKIP, Route104_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	goto Route104_EventScript_BrendanDefeated
	end

Route104_Movement_PlayerBackUp:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

Route104_Movement_RivalExitBrineysCottage:
	walk_down
	step_end

Route104_EventScript_ExpertF::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104, Route104_EventScript_ReceivedBerry
	msgbox Route104_Text_PlantBerriesInSoilTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_CHESTO_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104
	msgbox Route104_Text_TrainersOftenMakeMonHoldBerries, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_ReceivedBerry::
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, Route104_EventScript_ExpertFLakeDriedUp
	msgbox Route104_Text_TrainersOftenMakeMonHoldBerries, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_ExpertFLakeDriedUp::
	msgbox Route104_Text_ExpertFLakeDriedUp, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_WhiteHerbFlorist::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_WHITE_HERB, Route104_EventScript_ReceivedWhiteHerb
	msgbox Route104_Text_DontNeedThisTakeIt, MSGBOX_DEFAULT
	giveitem ITEM_WHITE_HERB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_WHITE_HERB
	release
	end

Route104_EventScript_ReceivedWhiteHerb::
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, Route104_EventScript_FlowerShopDriedUp
	msgbox Route104_Text_FlowerShopSellingSaplings, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_FlowerShopDriedUp::
	msgbox Route104_Text_FlowerShopDriedUp, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_Girl1::
	msgbox Route104_Text_BrineyLivesInSeasideCottage, MSGBOX_NPC
	end

Route104_EventScript_BugCatcher::
	msgbox Route104_Text_WhatsItLikeAtBottomOfSea, MSGBOX_SIGN
	end

Route104_EventScript_BrineysCottageSign::
	msgbox Route104_Text_MrBrineysCottage, MSGBOX_SIGN
	end

Route104_EventScript_RouteSignPetalburg::
	msgbox Route104_Text_RouteSignPetalburg, MSGBOX_SIGN
	end

Route104_EventScript_RouteSignRustboro::
	msgbox Route104_Text_RouteSignRustboro, MSGBOX_SIGN
	end

Route104_EventScript_FlowerShopSign::
	msgbox Route104_Text_PrettyPetalFlowShop, MSGBOX_SIGN
	end

Route104_EventScript_TrainerTipsDoubleBattles::
	msgbox Route104_Text_TrainerTipsDoubleBattles, MSGBOX_SIGN
	end

Route104_EventScript_Boy1::
	msgbox Route104_Text_ThrowBallAtWeakenedPokemon, MSGBOX_NPC
	end

Route104_EventScript_Woman::
	msgbox Route104_Text_OnlyThrowBallAtWildPokemon, MSGBOX_NPC
	end

Route104_EventScript_Boy2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_BULLET_SEED, Route104_EventScript_ReceivedBulletSeed
	msgbox Route104_Text_LikeFillingMouthWithSeedsTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_BULLET_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_BULLET_SEED
	release
	end

Route104_EventScript_ReceivedBulletSeed::
	msgbox Route104_Text_TMsAreOneTimeUse, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_Girl2::
	msgbox Route104_Text_ImNotATrainer, MSGBOX_NPC
	end

Route104_EventScript_SailToDewford::
	setobjectsubpriority LOCALID_ROUTE104_BRINEY, MAP_ROUTE104, 0
	setobjectsubpriority LOCALID_PLAYER, MAP_ROUTE104, 0
	applymovement LOCALID_ROUTE104_BRINEY, Route104_Movement_BrineyBoardBoat
	waitmovement 0
	removeobject LOCALID_ROUTE104_BRINEY
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerBoardBoat
	waitmovement 0
	hideobjectat LOCALID_PLAYER, MAP_ROUTE104
	call Common_EventScript_PlayBrineysBoatMusic
	goto_if_set FLAG_ENABLE_NORMAN_MATCH_CALL, Route104_EventScript_SailToDewfordNoCall
	goto_if_unset FLAG_ENABLE_NORMAN_MATCH_CALL, Route104_EventScript_SailToDewfordDadCalls
	end

Route104_EventScript_SailToDewfordNoCall::
	applymovement LOCALID_ROUTE104_BOAT, Route104_Movement_SailToDewford
	applymovement LOCALID_PLAYER, Route104_Movement_SailToDewford
	waitmovement 0
	goto Route104_EventScript_ArriveInDewford

Route104_EventScript_SailToDewfordDadCalls::
	applymovement LOCALID_ROUTE104_BOAT, Route104_Movement_SailToDewfordBeforeDadCalls
	applymovement LOCALID_PLAYER, Route104_Movement_SailToDewfordBeforeDadCalls
	waitmovement 0
	pokenavcall Route104_Text_DadPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox Route104_Text_RegisteredDadInPokenav, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_NORMAN_MATCH_CALL
	applymovement LOCALID_PLAYER, Route104_Movement_SailToDewfordAfterDadCalls
	applymovement LOCALID_ROUTE104_BOAT, Route104_Movement_SailToDewfordAfterDadCalls, MAP_ROUTE104
	waitmovement LOCALID_ROUTE104_BOAT, MAP_ROUTE104
	waitmovement 0
	goto Route104_EventScript_ArriveInDewford

Route104_EventScript_ArriveInDewford::
	delay 50
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerExitBoat
	waitmovement 0
	call Common_EventScript_StopBrineysBoatMusic
	showobjectat LOCALID_PLAYER, MAP_DEWFORD_TOWN
	applymovement LOCALID_PLAYER, Route104_Movement_PlayerMoveForBriney
	waitmovement 0
	setobjectxyperm LOCALID_DEWFORD_BRINEY, 12, 8
	addobject LOCALID_DEWFORD_BRINEY
	setobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN, 0
	clearflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	applymovement LOCALID_DEWFORD_BRINEY, Route104_Movement_BrineyExitBoat
	waitmovement 0
	addobject LOCALID_DEWFORD_BOAT
	clearflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	call Common_EventScript_StopBrineysBoatMusic
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	hideobjectat LOCALID_ROUTE104_BOAT, MAP_ROUTE104
	copyvar VAR_BRINEY_LOCATION, VAR_0x8008
	resetobjectsubpriority LOCALID_PLAYER, MAP_ROUTE104
	resetobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN
	copyobjectxytoperm LOCALID_DEWFORD_BRINEY
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 0
	goto_if_unset FLAG_DELIVERED_STEVEN_LETTER, Route104_EventScript_DeliverLetterReminder
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, Route104_EventScript_LandedInDewford
	end

Route104_EventScript_DeliverLetterReminder::
	msgbox Route104_Text_LandedInDewfordDeliverLetter, MSGBOX_DEFAULT
	releaseall
	end

Route104_EventScript_LandedInDewford::
	msgbox DewfordTown_Text_BrineyLandedInDewford, MSGBOX_DEFAULT
	releaseall
	end

Route104_Movement_SailToDewfordBeforeDadCalls:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

Route104_Movement_SailToDewfordAfterDadCalls:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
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
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_down
	walk_down
	step_end

Route104_Movement_SailToDewford:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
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
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_down
	walk_down
	step_end

Route104_Movement_PlayerBoardBoat:
	walk_left
	walk_down
	walk_down
	step_end

Route104_Movement_PlayerExitBoat:
	walk_down
	step_end

Route104_Movement_PlayerMoveForBriney:
	walk_down
	walk_left
	walk_in_place_faster_right
	step_end

Route104_Movement_BrineyBoardBoat:
	walk_down
	walk_down
	step_end

Route104_Movement_BrineyExitBoat:
	walk_down
	walk_in_place_faster_left
	step_end

Route104_Movement_CameraPanToHaleyFast:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Route104_Movement_CameraFollowHaley_LeftTrigger:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route104_Movement_CameraFollowHaley_RightTrigger:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route104_Movement_HaleyApproachFromLongRange_LeftTrigger:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route104_Movement_HaleyApproachFromLongRange_RightTrigger:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route104_EventScript_Ivan::
	trainerbattle_single TRAINER_IVAN, Route104_Text_IvanIntro, Route104_Text_IvanDefeat
	msgbox Route104_Text_IvanPostBattle, MSGBOX_AUTOCLOSE
	end

Route104_EventScript_Billy::
	trainerbattle_single TRAINER_BILLY, Route104_Text_BillyIntro, Route104_Text_BillyDefeat
	msgbox Route104_Text_BillyPostBattle, MSGBOX_AUTOCLOSE
	end

Route104_EventScript_Haley::
	trainerbattle_single TRAINER_HALEY_1, Route104_Text_HaleyIntro, Route104_Text_HaleyDefeat, Route104_EventScript_TryRegisterHaleyAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_RematchHaley
	setvar VAR_0x8004, TRAINER_HALEY_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, Route104_EventScript_TryRegisterHaley
	msgbox Route104_Text_HaleyPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_HaleyLongRange::
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox Route104_Text_HaleyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HALEY_1, Route104_Text_HaleyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_RematchHaley
	setvar VAR_0x8004, TRAINER_HALEY_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, Route104_EventScript_TryRegisterHaley
	msgbox Route104_Text_HaleyPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_TryRegisterHaleyAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterHaleyAfterBattle
	release
	end

Route104_EventScript_RegisterHaleyAfterBattle::
	msgbox Route104_Text_HaleyRegister2, MSGBOX_DEFAULT
	register_matchcall TRAINER_HALEY_1
	release
	end

Route104_EventScript_TryRegisterHaley::
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterHaley
	msgbox Route104_Text_HaleyPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_RegisterHaley::
	msgbox Route104_Text_HaleyRegister1, MSGBOX_DEFAULT
	register_matchcall TRAINER_HALEY_1
	release
	end

Route104_EventScript_RematchHaley::
	trainerbattle_rematch TRAINER_HALEY_1, Route104_Text_HaleyRematchIntro, Route104_Text_HaleyRematchDefeat
	msgbox Route104_Text_HaleyPostRematch, MSGBOX_AUTOCLOSE
	end

Route104_EventScript_Winston::
	trainerbattle_single TRAINER_WINSTON_1, Route104_Text_WinstonIntro, Route104_Text_WinstonDefeat, Route104_EventScript_TryRegisterWinstonAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_RematchWinston
	setvar VAR_0x8004, TRAINER_WINSTON_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, Route104_EventScript_TryRegisterWinston
	msgbox Route104_Text_WinstonPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_TryRegisterWinstonAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterWinstonAfterBattle
	release
	end

Route104_EventScript_RegisterWinstonAfterBattle::
	msgbox Route104_Text_WinstonRegister2, MSGBOX_DEFAULT
	register_matchcall TRAINER_WINSTON_1
	release
	end

Route104_EventScript_TryRegisterWinston::
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterWinston
	msgbox Route104_Text_WinstonPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_RegisterWinston::
	msgbox Route104_Text_WinstonRegister1, MSGBOX_DEFAULT
	register_matchcall TRAINER_WINSTON_1
	release
	end

Route104_EventScript_RematchWinston::
	trainerbattle_rematch TRAINER_WINSTON_1, Route104_Text_WinstonRematchIntro, Route104_Text_WinstonRematchDefeat
	msgbox Route104_Text_WinstonPostRematch, MSGBOX_AUTOCLOSE
	end

Route104_EventScript_Cindy::
	trainerbattle_single TRAINER_CINDY_1, Route104_Text_CindyIntro, Route104_Text_CindyDefeat, Route104_EventScript_TryRegisterCindyAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_RematchCindy
	setvar VAR_0x8004, TRAINER_CINDY_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, Route104_EventScript_TryRegisterCindy
	msgbox Route104_Text_CindyPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_TryRegisterCindyAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterCindyAfterBattle
	release
	end

Route104_EventScript_RegisterCindyAfterBattle::
	msgbox Route104_Text_CindyRegister2, MSGBOX_DEFAULT
	register_matchcall TRAINER_CINDY_1
	release
	end

Route104_EventScript_TryRegisterCindy::
	goto_if_set FLAG_HAS_MATCH_CALL, Route104_EventScript_RegisterCindy
	msgbox Route104_Text_CindyPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_RegisterCindy::
	msgbox Route104_Text_CindyRegister1, MSGBOX_DEFAULT
	register_matchcall TRAINER_CINDY_1
	release
	end

Route104_EventScript_RematchCindy::
	trainerbattle_rematch TRAINER_CINDY_1, Route104_Text_CindyRematchIntro, Route104_Text_CindyRematchDefeat
	msgbox Route104_Text_CindyPostRematch, MSGBOX_AUTOCLOSE
	end

Route104_EventScript_Gina::
	trainerbattle_double TRAINER_GINA_AND_MIA_1, Route104_Text_GinaIntro, Route104_Text_GinaDefeat, Route104_Text_GinaNotEnoughMons
	special GetPlayerBigGuyGirlString
	msgbox Route104_Text_GinaPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_Mia::
	trainerbattle_double TRAINER_GINA_AND_MIA_1, Route104_Text_MiaIntro, Route104_Text_MiaDefeat, Route104_Text_MiaNotEnoughMons
	special GetPlayerBigGuyGirlString
	msgbox Route104_Text_MiaPostBattle, MSGBOX_DEFAULT
	release
	end

Route104_EventScript_Darian::
	trainerbattle_single TRAINER_DARIAN, Route104_Text_DarianIntro, Route104_Text_DarianDefeat
	msgbox Route104_Text_DarianPostBattle, MSGBOX_AUTOCLOSE
	end

Route104_Text_BrineyLivesInSeasideCottage:
	.string "Der alte MR. BRACK in der Hütte da\n"
	.string "vorn? Früher fand er sich sogar im\l"
	.string "Sturm zurecht. Seit ein paar Nächten\l"
	.string "bleibt er allerdings lieber an Land.$"

Route104_Text_WhatsItLikeAtBottomOfSea:
	.string "Ey… Schon mal überlegt, was unten im\n"
	.string "Meer so abgeht?\p"
	.string "Bestimmt ist da einfach nur… WLAN-frei.$"

Route104_Text_ThrowBallAtWeakenedPokemon:
	.string "Tipp vom King: Schwäch das Pokémon,\n"
	.string "bevor du 'nen BALL wirfst.\p"
	.string "Noch besser: Schlaf, Gift, Burn - wirkt\n"
	.string "wie n fetter Rabatt auf Fangquote.$"

Route104_Text_OnlyThrowBallAtWildPokemon:
	.string "Willst du Trainer Pokémon fangen?!\n"
	.string "Bro… das ist Diebstahl.\p"
	.string "Schmeiß deine BÄLLE auf wilde\n"
	.string "Pokémon - nicht auf Trainer Pokémon.$"

Route104_Text_ImNotATrainer:
	.string "Ich? TRAINER? Ich hab nicht mal'n\n"
    .string "ZIGZACHS.\p"
	.string "Aber wenn dich einer anstarrt - zack,\n"
	.string "Kampf. Guck also lieber auf'n Boden.$"

Route104_Text_LikeFillingMouthWithSeedsTakeThis:
	.string "Kennst du das Gefühl, wenn du zu viele\n"
	.string "Sonnenblumenkerne kaust?\p"
	.string "Und dann einfach alles rausschleuderst?\n"
	.string "Geil. Dein Pokémon kann das jetzt auch.$"

Route104_Text_TMsAreOneTimeUse:
	.string "Kleiner Lifehack: TMs sind wie Einweg-.\p"
	.string "sachen. Einmal genutzt - nie wieder.\n"
	.string "Also überleg gut, wem du's gibst.$"

Route104_Text_ExpertFLakeDriedUp:
	.string "Seit GROUDON aufgewacht ist, knallt\n"
	.string "hier non-stop die Sonne.\p"
	.string "Der See? Komplett ausgetrocknet.\n"
	.string "Nur noch rissiger Boden übrig.\p"
	.string "Meine Beeren nehmen's locker - die\n"
	.string "sind härter im Nehmen als ich.$"

Route104_Text_DontNeedThisTakeIt:
	.string "Der BLUMENLADEN verkauft jetzt kleine\n"
	.string "Bäume. Ich war übermotiviert…\p"
	.string "Hab zu viele gekauft. Hier, nimm\n"
	.string "dieses SCHLOHKRAUT. Was soll's.$"

Route104_Text_FlowerShopSellingSaplings:
	.string "Der BLUMENLADEN hat jetzt Bäume im\n"
	.string "Angebot. Richtig cute, aber wohin damit?\p"
	.string "Vielleicht züchte ich ne Plantage.$"

Route104_Text_FlowerShopDriedUp:
	.string "Seit der See ausgetrocknet ist, wird's\n"
	.string "hart für den BLUMENLADEN.\p"
	.string "Ohne Wasser nebenan welkt hier\n"
	.string "leider so einiges.\p"
	.string "GROUDON hat echt keine Ahnung, was\n"
	.string "er der Gärtnerei angetan hat.$"

Route104_Text_MrBrineysCottage:
	.string "MR. BRACKS MÖWEN-VILLA$"

Route104_Text_RouteSignPetalburg:
	.string "ROUTE 104\n"
	.string "{RIGHT_ARROW} BLÜTENBURG CITY - WLAN da!$"

Route104_Text_RouteSignRustboro:
	.string "ROUTE 104\n"
	.string "{UP_ARROW} METAROST CITY - Urban Jungle$"

Route104_Text_PrettyPetalFlowShop:
	.string "BLÜTENTRAUM BLUMENLADEN\n"
	.string "- Jetzt auch mit NFT-Pflanzen!$"

Route104_Text_TrainerTipsDoubleBattles:
	.string "TRAINER-TIPPS 101:\p"
	.string "In HOENN gibt’s DOPPEL-KÄMPFE.\n"
	.string "Zwei gegen zwei. Chaos deluxe.\p"
	.string "Links oben in der Liste = rein ins\n"
	.string "Getümmel. Achte auf dein Line-up!$"

Route104_Text_MayWeShouldRegister:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Yo {PLAYER}{KUN}!\p"
	.string "Dein POKéNAV hat jetzt Bluetooth, huh?\p"
	.string "Lass mich dich adden - so Insta-mäßig.\n"
	.string "Dann können wir stalken!{COLOR DARK_GRAY}$"

Route104_Text_RegisteredMay:
	.string "{PLAYER} added Brigitte als Kontakt.\n"
	.string "Jetzt seid ihr Rivals auf Snapchat.$"

Route104_Text_MayHowsYourPokedex:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Ich hab an der Küste\n"
	.string "zugehört. Das Summen kommt in\l"
	.string "regelmäßigen Abständen, wie ein\l"
	.string "Signal.{COLOR DARK_GRAY}$"

Route104_Text_MayMinesDecentLetsBattle:
	.string "Meiner? Stabil. TikTok-ready.\n"
	.string "Bock auf’n Insta-Kampf?$"

Route104_Text_MayHaventRaisedPokemon:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Oha - du hast deine Pokémon\n"
	.string "nicht mal gefüttert? Uncool.\p"
	.string "Und du willst TRAINER sein? Lol.{COLOR DARK_GRAY}$"

Route104_Text_MayLetsBattle:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Na los, zeig mir deine Skills!\n"
	.string "Oder ragequit gleich jetzt.{COLOR DARK_GRAY}$"

Route104_Text_MayIntro:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Frisch gebackener TRAINER?\n"
	.string "Ich back dich gleich um!{COLOR DARK_GRAY}$"

Route104_Text_MayDefeat:
	.string "Whoa - okay, du hast Skills.\n"
	.string "Respekt… oder Glück? Hmmm.$"

Route104_Text_MayPostBattle:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Du bist nicht schlecht…\p"
	.string "Aber denk dran: Pokémon sind nicht\n"
	.string "nur Kampfmaschinen, sondern auch\n"
	.string "Knuddelbuddys. Frag BRACK!{COLOR DARK_GRAY}$"

Route104_Text_BrendanWeShouldRegister:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Yo, {PLAYER}!\p"
	.string "POKéNAV hat jetzt Funkgerät-Funktion?\n"
	.string "Wir sollten uns adden, Bro.{COLOR DARK_GRAY}$"

Route104_Text_RegisteredBrendan:
	.string "{PLAYER} added Hans im POKéNAV.\n"
	.string "Follower: +1.$"

Route104_Text_BrendanHowsYourPokedex:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Weißt du was? An der Küste\n"
	.string "hab ich das Summen gezählt. Die\l"
	.string "Pausen sind jedes Mal gleich lang.\p"
	.string "Entweder ist da unten etwas sehr\n"
	.string "pünktlich, oder jemand sendet dieses\l"
	.string "Signal absichtlich.{COLOR DARK_GRAY}$"

Route104_Text_BrendanDoingGreatLetsBattle:
	.string "Ich bin ready. Du auch?\n"
	.string "Zeig, was du kannst!$"

Route104_Text_BrendanNoConfidence:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Uff. Kein Selbstvertrauen,\n"
	.string "keine Freundschaft, keine Likes…{COLOR DARK_GRAY}$"

Route104_Text_BrendanLetsBattle:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Zeit für 'nen fairen Fight!\n"
	.string "Oder auch nicht. Los geht’s!{COLOR DARK_GRAY}$"

Route104_Text_BrendanIntro:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Du bist zwar neu, aber ich\n"
	.string "spiel hier nicht mit angezogener Handbremse.{COLOR DARK_GRAY}$"

Route104_Text_BrendanDefeat:
	.string "Okay, wow. Du hast mich geklatscht.\n"
	.string "GG, Bruder.$"

Route104_Text_BrendanPostBattle:
	.string "{COLOR RIVAL_CLR}{RIVAL}: Du kannst echt mit Pokémon\n"
	.string "umgehen…\p"
	.string "Aber vergiss nicht: Freundschaft ist\n"
	.string "der wahre Cheatcode im Spiel.{COLOR DARK_GRAY}$"

Route104_EventScript_Kanimani::
	specialvar VAR_RESULT, IsWildRandomizerEnabled
	goto_if_eq VAR_RESULT, TRUE, Route104_EventScript_Kanimani_RandomizerText
	msgbox Route104_Text_Kanimani, MSGBOX_NPC
	end

Route104_EventScript_Kanimani_RandomizerText::
	msgbox Route104_Text_KanimaniRandomizer, MSGBOX_NPC
	end

Route104_Text_Kanimani:
    .string "Hey {PLAYER}, ich bin ein\n"
	.string "Bote von diesem Rom Entwickler.\l"
	.string "Sein Name ist Zauke07!\p"
	.string "Immer wenn du mich am Ende einer\n"
	.string "Route siehst, sprich mich an, denn\l"
	.string "ich habe einen heißen Tipp für dich!\p"
	.string "Tipp:\p"
	.string "Auf dieser Route versteckt sich ein\n"
	.string "Starter aus der 2 Generation mit\l"
	.string "einer Spawnrate von 1%!\p"
	.string "Welches es ist, musst du selbst\n"
	.string "herausfinden :D !$"

Route104_Text_KanimaniRandomizer:
	.string "Tipp:\p"
	.string "Wild-Randomizer ist aktiv.\n"
	.string "Der feste 1%-Starter-Hinweis\l"
	.string "gilt deshalb hier nicht.\p"
	.string "Die Wild-Spawns werden über deinen\n"
	.string "Seed neu gemappt!$"

Route104_EventScript_ForscherMoritz::
	trainerbattle_single TRAINER_NYX_FORSCHER_MORITZ, Route104_Text_ForscherMoritzIntro, Route104_Text_ForscherMoritzDefeat
	msgbox Route104_Text_ForscherMoritzPostBattle, MSGBOX_AUTOCLOSE
	end

Route104_Text_ForscherMoritzIntro:
	.string "Interessant… meine Sensoren schlagen\n"
	.string "nahe dem Blütenburgwald aus.\p"
	.string "Hilfst du mir kurz mit einer\n"
	.string "Kampf-Kalibrierung meiner Geräte?$"

Route104_Text_ForscherMoritzDefeat:
	.string "Faszinierend! Deine Kampfwerte liegen\n"
	.string "deutlich über meiner Hypothese.$"

Route104_Text_ForscherMoritzPostBattle:
	.string "Danke für die Messdaten! Im Labor\n"
	.string "in Metarost City werte ich alles aus.$"

