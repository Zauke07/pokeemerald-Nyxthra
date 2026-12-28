Route111_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route111_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Route111_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Route111_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route111_OnFrame
	.byte 0

Route111_OnLoad:
	call_if_unset FLAG_REGI_DOORS_OPENED, Route111_EventScript_CloseDesertRuins
	call_if_eq VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_ShowTemporaryMirageTower
	end

Route111_EventScript_CloseDesertRuins::
	setmetatile 29, 86, METATILE_General_RockWall_RockBase, TRUE
	setmetatile 29, 87, METATILE_General_RockWall_SandBase, TRUE
	return

@ Show Mirage Tower just prior to disintegration. Mirage Tower is otherwise handled by the map layout
Route111_EventScript_ShowTemporaryMirageTower::
	setmetatile 18, 53, METATILE_Mauville_MirageTower_Tile0, FALSE
	setmetatile 19, 53, METATILE_Mauville_MirageTower_Tile1, FALSE
	setmetatile 20, 53, METATILE_Mauville_MirageTower_Tile2, FALSE
	setmetatile 18, 54, METATILE_Mauville_MirageTower_Tile3, FALSE
	setmetatile 19, 54, METATILE_Mauville_MirageTower_Tile4, FALSE
	setmetatile 20, 54, METATILE_Mauville_MirageTower_Tile5, FALSE
	setmetatile 18, 55, METATILE_Mauville_MirageTower_Tile6, FALSE
	setmetatile 19, 55, METATILE_Mauville_MirageTower_Tile7, FALSE
	setmetatile 20, 55, METATILE_Mauville_MirageTower_Tile8, FALSE
	setmetatile 18, 56, METATILE_Mauville_MirageTower_Tile9, FALSE
	setmetatile 19, 56, METATILE_Mauville_MirageTower_TileA, FALSE
	setmetatile 20, 56, METATILE_Mauville_MirageTower_TileB, FALSE
	setmetatile 18, 57, METATILE_Mauville_MirageTower_TileC, FALSE
	setmetatile 19, 57, METATILE_Mauville_MirageTower_TileD, FALSE
	setmetatile 20, 57, METATILE_Mauville_MirageTower_TileE, FALSE
	setmetatile 18, 58, METATILE_Mauville_MirageTower_TileF, FALSE
	setmetatile 19, 58, METATILE_Mauville_MirageTower_Tile10, FALSE
	setmetatile 20, 58, METATILE_Mauville_MirageTower_Tile11, FALSE
	return

Route111_OnTransition:
	setvar VAR_TRAINER_HILL_IS_ACTIVE, 0
	call_if_eq VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_SetFallingPlayerGfx
	call_if_eq VAR_MIRAGE_TOWER_STATE, 2, Route111_EventScript_SetMirageTowerGone
	call Route111_EventScript_CheckSetSandstorm
	call GabbyAndTy_EventScript_UpdateLocation
	call Route111_EventScript_TryShowWarren
	call Route111_EventScript_StoryN2SetupTracker
	goto_if_not_defeated TRAINER_VICKY, Route111_EventScript_SetWinstratesNotDefeated
	end

Route111_EventScript_SetFallingPlayerGfx::
	getplayerstyle
	goto_if_eq VAR_RESULT, STYLE_BRENDAN, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_MAY, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_RED, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_LEAF, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_ETHAN, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_LYRA, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_LUCAS, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_DAWN, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_HILBERT, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_HILDA, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_NATE, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_ROSA, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_CALEM, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_SERENA, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_ELIO, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_SELENE, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_VICTOR, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_GLORIA, Route111_EventScript_SetFallingPlayerGfxFemale
	goto_if_eq VAR_RESULT, STYLE_FLORIAN, Route111_EventScript_SetFallingPlayerGfxMale
	goto_if_eq VAR_RESULT, STYLE_JULIANA, Route111_EventScript_SetFallingPlayerGfxFemale
	return

Route111_EventScript_SetFallingPlayerGfxMale::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

Route111_EventScript_SetFallingPlayerGfxFemale::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

Route111_EventScript_CheckSetSandstorm::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_lt VAR_TEMP_1, 34, Route111_EventScript_EndCheckSetSandstorm
	goto_if_gt VAR_TEMP_1, 107, Route111_EventScript_EndCheckSetSandstorm
	goto_if_gt VAR_TEMP_1, 72, Route111_EventScript_SetSandstorm
	goto_if_gt VAR_TEMP_0, 2000, Route111_EventScript_EndCheckSetSandstorm
	goto_if_lt VAR_TEMP_0, 8, Route111_EventScript_EndCheckSetSandstorm
Route111_EventScript_SetSandstorm::
	setweather WEATHER_SANDSTORM
Route111_EventScript_EndCheckSetSandstorm::
	return

Route111_EventScript_SetWinstratesNotDefeated::
	clearflag FLAG_HIDE_ROUTE_111_VICTOR_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VICTORIA_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VIVI_WINSTRATE
	setflag FLAG_HIDE_ROUTE_111_VICKY_WINSTRATE
	cleartrainerflag TRAINER_VICTOR
	cleartrainerflag TRAINER_VICTORIA
	cleartrainerflag TRAINER_VIVI
	end

Route111_EventScript_SetLayoutNoMirageTower::
	setmaplayoutindex LAYOUT_ROUTE111_NO_MIRAGE_TOWER
	return

Route111_EventScript_SetMirageTowerGone::
	setvar VAR_MIRAGE_TOWER_STATE, 3
	return

Route111_OnWarp:
	map_script_2 VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_HidePlayerForMirageTower
	.2byte 0

Route111_EventScript_HidePlayerForMirageTower::
	hideobjectat LOCALID_PLAYER, MAP_LITTLEROOT_TOWN
	end

Route111_OnFrame:
	map_script_2 VAR_MIRAGE_TOWER_STATE, 1, Route111_EventScript_MirageTowerDisappear
	.2byte 0

Route111_EventScript_MirageTowerDisappear::
	lockall
	special StartMirageTowerShake
	delay 24
	playse SE_FALL
	addobject LOCALID_ROUTE111_PLAYER_FALLING
	special StartPlayerDescendMirageTower
	showobjectat LOCALID_PLAYER, MAP_LITTLEROOT_TOWN
	removeobject LOCALID_ROUTE111_PLAYER_FALLING
	delay 16
	turnobject LOCALID_PLAYER, DIR_NORTH
	delay 16
	special StartMirageTowerDisintegration
	special StartMirageTowerFossilFallAndSink
	setvar VAR_MIRAGE_TOWER_STATE, 2
	clearflag FLAG_HIDE_DESERT_UNDERPASS_FOSSIL
	goto_if_set FLAG_CHOSE_CLAW_FOSSIL, Route111_EventScript_RootFossilDisappeared
	msgbox Route111_Text_ClawFossilDisappeared, MSGBOX_DEFAULT
	releaseall
	end

Route111_EventScript_RootFossilDisappeared::
	msgbox Route111_Text_RootFossilDisappeared, MSGBOX_DEFAULT
	releaseall
	end

@ Unused
Route111_Movement_PlayerFall::
	lock_anim
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Route111_EventScript_Girl::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_ROUTE_111_RECEIVED_BERRY, Route111_EventScript_ReceivedBerry
	msgbox Route111_Text_WateredPlantsEveryDayTakeBerry, MSGBOX_DEFAULT
	giveitem ITEM_RAZZ_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_ROUTE_111_RECEIVED_BERRY
	special GetPlayerBigGuyGirlString
	msgbox Route111_Text_GoingToTryToMakeDifferentColorBerries, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_ReceivedBerry::
	msgbox Route111_Text_WhatColorBerriesToLookForToday, MSGBOX_DEFAULT
	release
	end

@ Unused
Route111_EventScript_ViciousSandstormTriggerUp::
	lockall
	setvar VAR_0x8004, 0
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTriggerDown::
	lockall
	setvar VAR_0x8004, 1
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTriggerLeft::
	lockall
	setvar VAR_0x8004, 2
	goto Route111_EventScript_ViciousSandstormTrigger
	end

@ Unused
Route111_EventScript_ViciousSandstormTriggerRight::
	lockall
	setvar VAR_0x8004, 3
	goto Route111_EventScript_ViciousSandstormTrigger
	end

Route111_EventScript_ViciousSandstormTrigger::
	checkitem ITEM_GO_GOGGLES
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_PreventRouteAccess
	setvar VAR_TEMP_3, 1
	releaseall
	end

Route111_EventScript_PreventRouteAccess::
	msgbox gText_SandstormIsVicious, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8004, 0, Route111_EventScript_PushUpFromRoute
	call_if_eq VAR_0x8004, 1, Route111_EventScript_PushDownFromRoute
	call_if_eq VAR_0x8004, 2, Route111_EventScript_PushLeftFromRoute
	call_if_eq VAR_0x8004, 3, Route111_EventScript_PushRightFromRoute
	releaseall
	end

Route111_EventScript_PushUpFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushUpFromRoute
	waitmovement 0
	return

Route111_EventScript_PushDownFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushDownFromRoute
	waitmovement 0
	return

Route111_EventScript_PushLeftFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushLeftFromRoute
	waitmovement 0
	return

Route111_EventScript_PushRightFromRoute::
	applymovement LOCALID_PLAYER, Route111_Movement_PushRightFromRoute
	waitmovement 0
	return

Route111_Movement_PushUpFromRoute:
	walk_up
	step_end

Route111_Movement_PushDownFromRoute:
	walk_down
	step_end

Route111_Movement_PushLeftFromRoute:
	walk_left
	step_end

Route111_Movement_PushRightFromRoute:
	walk_right
	step_end

Route111_EventScript_SunTrigger::
	setweather WEATHER_SUNNY
	fadenewbgm MUS_ROUTE110
	doweather
	setvar VAR_TEMP_3, 0
	end

Route111_EventScript_SandstormTrigger::
	setweather WEATHER_SANDSTORM
	fadenewbgm MUS_DESERT
	doweather
	end

Route111_EventScript_Victor::
	lock
	faceplayer
	setflag FLAG_LANDMARK_WINSTRATE_FAMILY
	msgbox Route111_Text_BattleOurFamily, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route111_EventScript_BattleWinstrates
	msgbox Route111_Text_IsThatSo, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_BattleWinstrates::
	msgbox Route111_Text_VictorIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICTOR, Route111_Text_VictorDefeat
	applymovement LOCALID_ROUTE111_VICTOR, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_VictorPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICTOR, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICTOR
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VICTORIA
	applymovement LOCALID_ROUTE111_VICTORIA, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_VictoriaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICTORIA, Route111_Text_VictoriaDefeat
	applymovement LOCALID_ROUTE111_VICTORIA, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_VictoriaPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICTORIA, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICTORIA
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VIVI
	applymovement LOCALID_ROUTE111_VIVI, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_ViviIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VIVI, Route111_Text_ViviDefeat
	applymovement LOCALID_ROUTE111_VIVI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	msgbox Route111_Text_ViviPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VIVI, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VIVI
	call Route111_EventScript_CloseWinstrateDoor
	applymovement LOCALID_PLAYER, Route111_Movement_WaitForNextWinstrate
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	addobject LOCALID_ROUTE111_VICKY
	applymovement LOCALID_ROUTE111_VICKY, Route111_Movement_WinstrateExitHouse
	waitmovement 0
	call Route111_EventScript_CloseWinstrateDoor
	msgbox Route111_Text_VickyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_VICKY, Route111_Text_VickyDefeat
	msgbox Route111_Text_VickyPostBattle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_VICKY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call Route111_EventScript_OpenWinstrateDoor
	applymovement LOCALID_ROUTE111_VICKY, Route111_Movement_WinstrateEnterHouse
	waitmovement 0
	removeobject LOCALID_ROUTE111_VICKY
	call Route111_EventScript_CloseWinstrateDoor
	release
	end

Route111_EventScript_OpenWinstrateDoor::
	opendoor 13, 113
	waitdooranim
	return

Route111_EventScript_CloseWinstrateDoor::
	closedoor 13, 113
	waitdooranim
	return

Route111_Movement_WinstrateEnterHouse:
	walk_in_place_faster_up
	walk_up
	step_end

Route111_Movement_WinstrateExitHouse:
	walk_down
	step_end

Route111_Movement_WaitForNextWinstrate:
	delay_16
	delay_16
	delay_16
	step_end

Route111_EventScript_RouteSignMauville::
	msgbox Route111_Text_RouteSignMauville, MSGBOX_SIGN
	end

Route111_EventScript_WinstrateHouseSign::
	msgbox Route111_Text_WinstrateHouseSign, MSGBOX_SIGN
	end

Route111_EventScript_RouteSign112::
	msgbox Route111_Text_RouteSign112, MSGBOX_SIGN
	end

Route111_EventScript_RouteSign113::
	msgbox Route111_Text_RouteSign113, MSGBOX_SIGN
	end

Route111_EventScript_OldLadysRestStopSign::
	msgbox Route111_Text_OldLadysRestStopSign, MSGBOX_SIGN
	end

Route111_EventScript_TrainerTipsSpAtkSpDef::
	msgbox Route111_Text_TrainerTipsSpAtkSpDef, MSGBOX_SIGN
	end

Route111_EventScript_Man1::
	msgbox Route111_Text_ToughToKeepWinningUpTheRanks, MSGBOX_NPC
	end

Route111_EventScript_Man2::
	msgbox Route111_Text_WinstrateFamilyDestroyedMe, MSGBOX_NPC
	end

Route111_EventScript_Hiker::
	lock
	faceplayer
	goto_if_eq VAR_MIRAGE_TOWER_STATE, 3, Route111_EventScript_HikerMirageTowerGone
	goto_if_eq VAR_MIRAGE_TOWER_STATE, 2, Route111_EventScript_HikerMirageTowerDisintegrated
	goto_if_set FLAG_MIRAGE_TOWER_VISIBLE, Route111_EventScript_HikerMirageTowerVisible
	msgbox Route111_Text_ShouldBeMirageTowerAroundHere, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_HikerMirageTowerGone::
	msgbox Route111_Text_MirageTowerHasntBeenSeenSince, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_HikerMirageTowerDisintegrated::
	msgbox Route111_Text_ThatWasShockingSandRainedDown, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_HikerMirageTowerVisible::
	msgbox Route111_Text_MirageTowerClearlyVisible, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RockSmashTipFatMan::
	lockall
	applymovement LOCALID_ROUTE111_ROCK_SMASH_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route111_Text_MauvilleUncleToldMeToTakeRockSmash, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE111_ROCK_SMASH_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

Route111_EventScript_Drew::
	trainerbattle_single TRAINER_DREW, Route111_Text_DrewIntro, Route111_Text_DrewDefeat
	msgbox Route111_Text_DrewPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Heidi::
	trainerbattle_single TRAINER_HEIDI, Route111_Text_HeidiIntro, Route111_Text_HeidiDefeat
	msgbox Route111_Text_HeidiPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Beau::
	trainerbattle_single TRAINER_BEAU, Route111_Text_BeauIntro, Route111_Text_BeauDefeat
	msgbox Route111_Text_BeauPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Becky::
	trainerbattle_single TRAINER_BECKY, Route111_Text_BeckyIntro, Route111_Text_BeckyDefeat
	msgbox Route111_Text_BeckyPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Dusty::
	trainerbattle_single TRAINER_DUSTY_1, Route111_Text_DustyIntro, Route111_Text_DustyDefeat, Route111_EventScript_RegisterDusty
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchDusty
	msgbox Route111_Text_DustyPostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterDusty::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_DustyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DUSTY_1
	release
	end

Route111_EventScript_RematchDusty::
	trainerbattle_rematch TRAINER_DUSTY_1, Route111_Text_DustyRematchIntro, Route111_Text_DustyRematchDefeat
	msgbox Route111_Text_DustyPostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Travis::
	trainerbattle_single TRAINER_TRAVIS, Route111_Text_TravisIntro, Route111_Text_TravisDefeat
	msgbox Route111_Text_TravisPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Irene::
	trainerbattle_single TRAINER_IRENE, Route111_Text_IreneIntro, Route111_Text_IreneDefeat
	msgbox Route111_Text_IrenePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Daisuke::
	trainerbattle_single TRAINER_DAISUKE, Route111_Text_DaisukeIntro, Route111_Text_DaisukeDefeat
	msgbox Route111_Text_DaisukePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Wilton::
	trainerbattle_single TRAINER_WILTON_1, Route111_Text_WiltonIntro, Route111_Text_WiltonDefeat, Route111_EventScript_RegisterWilton
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchWilton
	msgbox Route111_Text_WiltonPostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterWilton::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_WiltonRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_WILTON_1
	release
	end

Route111_EventScript_RematchWilton::
	trainerbattle_rematch TRAINER_WILTON_1, Route111_Text_WiltonRematchIntro, Route111_Text_WiltonRematchDefeat
	msgbox Route111_Text_WiltonPostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Brooke::
	trainerbattle_single TRAINER_BROOKE_1, Route111_Text_BrookeIntro, Route111_Text_BrookeDefeat, Route111_EventScript_RegisterBrooke
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_RematchBrooke
	msgbox Route111_Text_BrookePostBattle, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_RegisterBrooke::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route111_Text_BrookeRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_BROOKE_1
	release
	end

Route111_EventScript_RematchBrooke::
	trainerbattle_rematch TRAINER_BROOKE_1, Route111_Text_BrookeRematchIntro, Route111_Text_BrookeRematchDefeat
	msgbox Route111_Text_BrookePostRematch, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Hayden::
	trainerbattle_single TRAINER_HAYDEN, Route111_Text_HaydenIntro, Route111_Text_HaydenDefeat
	msgbox Route111_Text_HaydenPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Bianca::
	trainerbattle_single TRAINER_BIANCA, Route111_Text_BiancaIntro, Route111_Text_BiancaDefeat
	msgbox Route111_Text_BiancaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Tyron::
	trainerbattle_single TRAINER_TYRON, Route111_Text_TyronIntro, Route111_Text_TyronDefeat
	msgbox Route111_Text_TyronPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Celina::
	trainerbattle_single TRAINER_CELINA, Route111_Text_CelinaIntro, Route111_Text_CelinaDefeat
	msgbox Route111_Text_CelinaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Celia::
	trainerbattle_single TRAINER_CELIA, Route111_Text_CeliaIntro, Route111_Text_CeliaDefeat
	msgbox Route111_Text_CeliaPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Bryan::
	trainerbattle_single TRAINER_BRYAN, Route111_Text_BryanIntro, Route111_Text_BryanDefeat
	msgbox Route111_Text_BryanPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_Branden::
	trainerbattle_single TRAINER_BRANDEN, Route111_Text_BrandenIntro, Route111_Text_BrandenDefeat
	msgbox Route111_Text_BrandenPostBattle, MSGBOX_AUTOCLOSE
	end

Route111_EventScript_TrainerHillSign::
	msgbox Route111_Text_TrainerHillSign, MSGBOX_SIGN
	end

Route111_EventScript_BillTrainerHillNotice::
	lock
	faceplayer
	msgbox Route111_Text_BillTrainerHillNotice, MSGBOX_DEFAULT
	release
	end

Route111_Text_BattleOurFamily::
	.string "Na, du kleiner Landstreicher?\p"
	.string "Lust auf ’ne ordentliche Tracht Prügel?\n"
	.string "Traust du dich, gegen meine ganze\l"
	.string "Sippe nacheinander anzutreten?$"

Route111_Text_IsThatSo::
	.string "Tzz, hab ich’s mir doch gedacht.\n"
	.string "Komm wieder, wenn du Eier hast!$"

Route111_Text_VictorIntro::
	.string "Endlich mal ein Opfer mit Mut!\n"
	.string "Ich polier dir jetzt die Fresse!$"

Route111_Text_VictorDefeat::
	.string "Aiyah!\n"
	.string "Woher hast du diese POKéMON? Geklaut?!$"

Route111_Text_VictorPostBattle::
	.string "Ey, ihr Flaschen! Kommt mal raus!\n"
	.string "Hier ist einer, der nicht sofort umkippt!$"

Route111_Text_VictoriaIntro::
	.string "Oh, sieh mal an! Ein kleiner Zwerg!\p"
	.string "Mein Mann ist wohl alt geworden, wenn\n"
	.string "er gegen so ein Kind verliert.\p"
	.string "Jetzt zeig ich dir mal, wer hier\n"
	.string "wirklich die Hosen anhat!$"

Route111_Text_VictoriaDefeat::
	.string "Was zur Hölle?!\n"
	.string "Du kleiner Giftzwerg!$"

Route111_Text_VictoriaPostBattle::
	.string "Hier draußen lungert ein brutaler\n"
	.string "TRAINER rum! Passt bloß auf!$"

Route111_Text_ViviIntro::
	.string "Du hast Mami besiegt? Bestimmt nur,\n"
	.string "weil sie dich bemitleidet hat!\p"
	.string "Ich mach dich jetzt platt!\n"
	.string "Ohne Gnade! Echt jetzt!$"

Route111_Text_ViviDefeat::
	.string "Bäh! Das zählt nicht!$"

Route111_Text_ViviPostBattle::
	.string "Du bist so gemein…\p"
	.string "… Schluchz… OMAAAA! Der blöde\n"
	.string "Typ da ist voll fies! Schluchz…$"

Route111_Text_VickyIntro::
	.string "Welcher Penner bringt hier meine\n"
	.string "Enkelin zum Heulen? Schäm dich!\p"
	.string "Dafür stampf ich dich ungespitzt in\n"
	.string "den Boden. Mach dein Testament!$"

Route111_Text_VickyDefeat::
	.string "Uaah! Verdammt…\n"
	.string "Das kleine Balg hatte Recht…$"

Route111_Text_VickyPostBattle::
	.string "Wenn du noch nicht genug hast,\n"
	.string "komm ruhig wieder vorbei.\l"
	.string "Irgendwann erwischen wir dich!$"

Route111_Text_ToughToKeepWinningUpTheRanks::
	.string "Wenn du deine Viecher weiter so\n"
	.string "schlampig trainierst, krepierst du\l"
	.string "spätestens in der Wüste.\p"
	.string "Die TOP VIER der LIGA lachen sich\n"
	.string "über Typen wie dich kaputt.$"

Route111_Text_WinstrateFamilyDestroyedMe::
	.string "Diese SIHGERS-Sippe hat mich völlig\n"
	.string "auseinandergenommen… viermal Stress\l"
	.string "hintereinander… ich bin bedient.$"

Route111_Text_RouteSignMauville::
	.string "ROUTE 111\n"
	.string "{DOWN_ARROW} MALVENFROH CITY (Zocker-Loch)$"

Route111_Text_WinstrateHouseSign::
	.string "DAS HAUS DER SIHGERS\n"
	.string "“Wir klatschen jeden, der blöd guckt!”$"

Route111_Text_RouteSign112::
	.string "ROUTE 111\n"
	.string "{LEFT_ARROW} ROUTE 112 (Noch mehr Ödnis)$"

Route111_Text_RouteSign113::
	.string "ROUTE 111\n"
	.string "{LEFT_ARROW} ROUTE 113 (Asche-Dreck überall)$"

Route111_Text_OldLadysRestStopSign::
	.string "ABSTEIGE DER ALTEN HEXE\n"
	.string "“Komm rein und zahl für ’n Bett.”$"

Route111_Text_TrainerTipsSpAtkSpDef::
	.string "TIPPS FÜR DUMMIES\p"
	.string "SP. ANG. heißt: Deine Spezial-Attacken\n"
	.string "machen vielleicht mal Schaden.\p"
	.string "SP. VER. heißt: Deine Verteidigung ist\n"
	.string "vielleicht nicht ganz so mies.$"

Route111_Text_ShouldBeMirageTowerAroundHere::
	.string "Hier soll irgendwo ein Turm aus Sand\n"
	.string "rumstehen, sagen die Legenden.\p"
	.string "Aber wer das glaubt, säuft wahrscheinlich\n"
	.string "auch Salzwasser. Ich seh nix.$"

Route111_Text_MirageTowerClearlyVisible::
	.string "Alter, ich fass es nicht!\n"
	.string "Da steht echt ein Sandturm!\p"
	.string "Das Ding sieht aber so aus, als würde\n"
	.string "es beim nächsten Pups einstürzen!\p"
	.string "Ich würd ja reingehen, aber ich häng\n"
	.string "an meinem Leben. Geh du doch vor!$"

Route111_Text_ThatWasShockingSandRainedDown::
	.string "Whoa…\n"
	.string "Das war mal ’ne staubige Angelegenheit!\p"
	.string "Plötzlich ist das Ding einfach weggepofft.\p"
	.string "Und? Warst du drin? Hast du außer\n"
	.string "Sand in den Augen was gefunden?$"

Route111_Text_MirageTowerHasntBeenSeenSince::
	.string "Seit dem Einsturz ist der Turm weg.\n"
	.string "War wohl doch nur ’ne Fata Morgana.\p"
	.string "Oder du hast ihn einfach kaputt gemacht!$"

Route111_Text_ClawFossilDisappeared::
	.string "Das KLAUENFOSSIL ist im Sand\n"
	.string "abgetaucht… Pech gehabt!$"

Route111_Text_RootFossilDisappeared::
	.string "Das WURZELFOSSIL ist weg…\n"
	.string "Hättest wohl schneller sein müssen!$"

Route111_Text_MauvilleUncleToldMeToTakeRockSmash::
	.string "Verdammt!\p"
	.string "Mein Onkel in MALVENFROH hat mich noch\n"
	.string "gewarnt, dass ich ZERTRÜMMERER brauche.\p"
	.string "Dieser durchgeknallte Typ gegenüber\n"
	.string "vom Radladen… er hatte Recht!$"

Route111_Text_TrainerHillSign::
	.string "{RIGHT_ARROW} TRAINERBERG-EINGANG\p"
	.string "“Komm hoch, wenn du kein Lappen bist!”$"

Route111_Text_BillTrainerHillNotice::
	.string "Yo, hier kurz als Hinweis:\p"
	.string "Der DUELLTURM/TRAINERBERG ist in dieser\n"
	.string "Version noch nicht bearbeitet und wird\l"
	.string "später ersetzt oder entfernt.\p"
	.string "Mit dem Debug-Menü kommst du zwar rein,\n"
	.string "aber das führt aktuell nur zu Fehlern\l"
	.string "und Softlocks.\p"
	.string "Lass den Eingang lieber in Ruhe.$"

Route111_EventScript_Ende::
	msgbox Route111_Text_Ende, MSGBOX_SIGN
	end

Route111_Text_Ende::
	.string "Hey {PLAYER} wie gehts?\p"
	.string "Leider hört die Atkuelle Version\n"
	.string "hier auf. Für das Nächste Update\l"
	.string "musst du folgendes tun:\p"
	.string "Speichere IMMER vor einem update\n"
	.string "in dieser Höhle hier neben mir.\p"
	.string "Falls sich die map ändern sollte.$"

Route111_EventScript_MesslagerSign::
	msgbox Route111_Text_MesslagerSign, MSGBOX_SIGN
	end

Route111_Text_MesslagerSign:
	.string "Messstation - Zutritt verboten.$"

@ Nyxthra: Grabung am alten Bachbett (Route 111 Süd)
Route111_EventScript_GrabungSign::
	msgbox Route111_Text_GrabungSign, MSGBOX_SIGN
	end

Route111_EventScript_GrabungHiker::
	lock
	faceplayer
	goto_if_set FLAG_ROUTE111_GRABUNG_ITEM, Route111_EventScript_GrabungHikerAfter
	msgbox Route111_Text_GrabungHikerIntro, MSGBOX_DEFAULT
	giveitem ITEM_HARD_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ROUTE111_GRABUNG_ITEM
	msgbox Route111_Text_GrabungHikerAfter, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_GrabungHikerAfter::
	msgbox Route111_Text_GrabungHikerAfter, MSGBOX_DEFAULT
	release
	end

Route111_Text_GrabungSign:
	.string "GRABUNG AM ALTEN BACHBETT\n"
	.string "Bitte keine Funde mitnehmen!$"

Route111_Text_GrabungHikerIntro:
	.string "Früher floss hier ein Bach aus dem\n"
	.string "Teich nach Süden.\p"
	.string "Jetzt ist er ausgetrocknet, und wir\n"
	.string "graben im alten Bachbett.\p"
	.string "Ständig finden wir Granitsteine.\n"
	.string "Hier, nimm einen mit!$"

Route111_Text_GrabungHikerAfter:
	.string "Das Bachbett ist ein guter\n"
	.string "Schleichweg nach MALVENFROH.\p"
	.string "Nur pass auf, dass du nicht in\n"
	.string "meine Grube fällst!$"

@ Nyxthra: Warren (fester Gegner, Gen 5) blockiert nach Flavias Orden die Engstelle am Wüstenrand.
Route111_EventScript_TryShowWarren::
	goto_if_set FLAG_DEFEATED_ROUTE111_WARREN, Route111_EventScript_WarrenDone
	goto_if_unset FLAG_BADGE04_GET, Route111_EventScript_WarrenNotYet
	clearflag FLAG_HIDE_ROUTE111_WARREN
	setvar VAR_ROUTE111_WARREN_STATE, 1
	return

Route111_EventScript_WarrenNotYet::
	setflag FLAG_HIDE_ROUTE111_WARREN
	setvar VAR_ROUTE111_WARREN_STATE, 0
	return

Route111_EventScript_WarrenDone::
	setflag FLAG_HIDE_ROUTE111_WARREN
	setvar VAR_ROUTE111_WARREN_STATE, 2
	return

Route111_EventScript_WarrenTrigger::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	goto Route111_EventScript_WarrenScene
	end

Route111_EventScript_Warren::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ROUTE111_WARREN, Route111_EventScript_WarrenPost
	goto Route111_EventScript_WarrenScene
	end

Route111_EventScript_WarrenPost:
	release
	end

Route111_EventScript_WarrenScene::
	applymovement LOCALID_ROUTE111_WARREN, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_ROUTE111_WARREN, Common_Movement_ExclamationMark
	waitmovement 0
	delay 16
	playbgm MUS_ENCOUNTER_MALE, FALSE
	msgbox Route111_Text_WarrenIntro, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_ROUTE111_WARREN
	trainerbattle_no_intro TRAINER_ROUTE111_WARREN, Route111_Text_WarrenDefeat
	msgbox Route111_Text_WarrenAfter, MSGBOX_DEFAULT
	call_if_set FLAG_NYX_STORY_N2_DONE, Route111_EventScript_WarrenStoryN2React
	closemessage
	fadedefaultbgm
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_gt VAR_TEMP_1, 74, Route111_EventScript_WarrenLeaveUp
	call_if_le VAR_TEMP_1, 74, Route111_EventScript_WarrenLeaveDown
	removeobject LOCALID_ROUTE111_WARREN
	setflag FLAG_HIDE_ROUTE111_WARREN
	setflag FLAG_DEFEATED_ROUTE111_WARREN
	setvar VAR_ROUTE111_WARREN_STATE, 2
	releaseall
	end

Route111_EventScript_WarrenLeaveUp::
	applymovement LOCALID_ROUTE111_WARREN, Route111_Movement_WarrenLeaveUp
	waitmovement 0
	return

Route111_EventScript_WarrenLeaveDown::
	applymovement LOCALID_ROUTE111_WARREN, Route111_Movement_WarrenLeaveDown
	waitmovement 0
	return

Route111_Movement_WarrenLeaveUp:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	set_invisible
	step_end

Route111_Movement_WarrenLeaveDown:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	set_invisible
	step_end

Route111_Text_WarrenIntro:
	.string "WARREN: Halt, nicht so schnell!\p"
	.string "Du bist {PLAYER}, oder? Man erzählt\n"
	.string "sich, du hast FLAVIA besiegt.\p"
	.string "Ich bin aus EINALL hergekommen, um\n"
	.string "die Wüste hier zu erforschen.\p"
	.string "Aber vorher will ich wissen, ob die\n"
	.string "Gerüchte stimmen. Los geht's!$"

Route111_Text_WarrenDefeat:
	.string "WARREN: Wahnsinn… die Gerüchte\n"
	.string "waren noch untertrieben!$"

Route111_Text_WarrenAfter:
	.string "WARREN: Mein ZWOTTRONIN und ich\n"
	.string "haben noch viel zu lernen.\p"
	.string "Ich wage mich jetzt in den\n"
	.string "Sandsturm. Pass auf dich auf!$"

@ =====================================================================
@ Nyxthra: Story-Verzweigung Entscheidung 2 - "Das Crypto-Absol"
@ Spurenleser an der Grabung am alten Bachbett (Route 111 Sued, 8,132).
@ Erscheint erst, wenn die Crypto-Szene im Messlager vorbei ist
@ (FLAG_DEFEATED_MESSLAGER). Wahl in Bits 2-3 von VAR_NYX_STORY_CHOICES:
@ 0 offen, 1 A (Absol beruhigen), 2 B (Warren & Lyra warnen), 3 C (Sender anzapfen).
@ FLAG_NYX_STORY_N2_DONE 0x2A0, FLAG_NYX_STORY_N2_REWARD 0x2A1,
@ FLAG_HIDE_NYX_STORY_N2_TRACKER 0x2A2.
@ Alte Spielstaende: Wer das Messlager schon abgeschlossen hat, findet den
@ Spurenleser einfach an der Grabung und kann die Entscheidung normal treffen.
@ =====================================================================

Route111_EventScript_StoryN2SetupTracker::
	goto_if_unset FLAG_DEFEATED_MESSLAGER, Route111_EventScript_StoryN2HideTracker
	clearflag FLAG_HIDE_NYX_STORY_N2_TRACKER
	return

Route111_EventScript_StoryN2HideTracker::
	setflag FLAG_HIDE_NYX_STORY_N2_TRACKER
	return

Route111_EventScript_StoryN2Tracker::
	lock
	faceplayer
	goto_if_set FLAG_NYX_STORY_N2_DONE, Route111_EventScript_StoryN2After
	msgbox Route111_Text_StoryN2Intro, MSGBOX_DEFAULT
Route111_EventScript_StoryN2Choice::
	multichoice 0, 0, MULTI_NYX_STORY_CRYPTO_ABSOL, FALSE
	switch VAR_RESULT
	case 0, Route111_EventScript_StoryN2ChoiceA
	case 1, Route111_EventScript_StoryN2ChoiceB
	case 2, Route111_EventScript_StoryN2ChoiceC
	goto Route111_EventScript_StoryN2AskAgain   @ B-Taste: nochmal fragen, nichts wird gespeichert

Route111_EventScript_StoryN2AskAgain::
	msgbox Route111_Text_StoryN2AskAgain, MSGBOX_DEFAULT
	goto Route111_EventScript_StoryN2Choice

@ A: Absol beruhigen - es flieht, laesst aber ein Bueschel Fell zurueck.
Route111_EventScript_StoryN2ChoiceA::
	msgbox Route111_Text_StoryN2ChoiceA_Follow, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route111_Movement_StoryN2WalkDown
	waitmovement 0
	delay 20
	msgbox Route111_Text_StoryN2ChoiceA_Absol, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 16
	msgbox Route111_Text_StoryN2ChoiceA_Flee, MSGBOX_DEFAULT
	setvar VAR_0x8006, 1
	goto Route111_EventScript_StoryN2ChoiceDone

@ B: Warren & Lyra warnen.
Route111_EventScript_StoryN2ChoiceB::
	msgbox Route111_Text_StoryN2ChoiceB, MSGBOX_DEFAULT
	setvar VAR_0x8006, 2
	goto Route111_EventScript_StoryN2ChoiceDone

@ C: Cipher-Sender anzapfen. Wer die Devon-Unterlagen gelesen (1B) oder
@ kopiert (1C) hat, erkennt die Begriffe wieder.
Route111_EventScript_StoryN2ChoiceC::
	msgbox Route111_Text_StoryN2ChoiceC_Tap, MSGBOX_DEFAULT
	call Route111_EventScript_StoryReadNode1
	goto_if_eq VAR_RESULT, 2, Route111_EventScript_StoryN2ChoiceC_Known
	goto_if_eq VAR_RESULT, 3, Route111_EventScript_StoryN2ChoiceC_Known
	goto Route111_EventScript_StoryN2ChoiceC_End
Route111_EventScript_StoryN2ChoiceC_Known::
	msgbox Route111_Text_StoryN2ChoiceC_Known, MSGBOX_DEFAULT
Route111_EventScript_StoryN2ChoiceC_End::
	msgbox Route111_Text_StoryN2ChoiceC_After, MSGBOX_DEFAULT
	setvar VAR_0x8006, 3

Route111_EventScript_StoryN2ChoiceDone::
	call Route111_EventScript_StoryWriteNode2
	setflag FLAG_NYX_STORY_N2_DONE
	goto Route111_EventScript_StoryN2Reward

Route111_Movement_StoryN2WalkDown:
	walk_in_place_slow_down
	delay_16
	delay_16
	step_end

@ Nach der Wahl: Belohnung nachreichen, falls der Beutel voll war,
@ sonst passender Folgedialog je Weg.
Route111_EventScript_StoryN2After::
	goto_if_unset FLAG_NYX_STORY_N2_REWARD, Route111_EventScript_StoryN2Reward
	call Route111_EventScript_StoryReadNode2
	goto_if_eq VAR_RESULT, 2, Route111_EventScript_StoryN2AfterB
	goto_if_eq VAR_RESULT, 3, Route111_EventScript_StoryN2AfterC
	msgbox Route111_Text_StoryN2AfterA, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_StoryN2AfterB::
	msgbox Route111_Text_StoryN2AfterB, MSGBOX_DEFAULT
	release
	end

Route111_EventScript_StoryN2AfterC::
	msgbox Route111_Text_StoryN2AfterC, MSGBOX_DEFAULT
	release
	end

@ Belohnung je Weg. Ist der Beutel voll, bleibt sie offen und wird beim
@ naechsten Ansprechen nachgereicht.
Route111_EventScript_StoryN2Reward::
	call Route111_EventScript_StoryReadNode2
	goto_if_eq VAR_RESULT, 2, Route111_EventScript_StoryN2RewardB
	goto_if_eq VAR_RESULT, 3, Route111_EventScript_StoryN2RewardC
	checkitemspace ITEM_SOOTHE_BELL, 1
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_StoryN2RewardBagFull
	msgbox Route111_Text_StoryN2RewardA, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto Route111_EventScript_StoryN2RewardGiven

Route111_EventScript_StoryN2RewardB::
	checkitemspace ITEM_RARE_CANDY, 1
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_StoryN2RewardBagFull
	msgbox Route111_Text_StoryN2RewardB, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	goto Route111_EventScript_StoryN2RewardGiven

@ Weg C: Fluchtseil + Hypertrank. Beide muessen Platz haben, sonst wird
@ nichts gegeben. Hat der Spieler keins von beiden, braucht es zwei freie
@ Plaetze: Dann wird das Fluchtseil probeweise gegeben und bei fehlendem
@ Platz fuer den Hypertrank wieder zurueckgenommen.
Route111_EventScript_StoryN2RewardC::
	checkitemspace ITEM_ESCAPE_ROPE, 1
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_StoryN2RewardBagFull
	checkitemspace ITEM_HYPER_POTION, 1
	goto_if_eq VAR_RESULT, FALSE, Route111_EventScript_StoryN2RewardBagFull
	checkitem ITEM_ESCAPE_ROPE, 1
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_StoryN2RewardC_Give
	checkitem ITEM_HYPER_POTION, 1
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_StoryN2RewardC_Give
	additem ITEM_ESCAPE_ROPE, 1
	checkitemspace ITEM_HYPER_POTION, 1
	goto_if_eq VAR_RESULT, TRUE, Route111_EventScript_StoryN2RewardC_UndoProbe
	removeitem ITEM_ESCAPE_ROPE, 1
	goto Route111_EventScript_StoryN2RewardBagFull
Route111_EventScript_StoryN2RewardC_UndoProbe::
	removeitem ITEM_ESCAPE_ROPE, 1
Route111_EventScript_StoryN2RewardC_Give::
	msgbox Route111_Text_StoryN2RewardC, MSGBOX_DEFAULT
	giveitem ITEM_ESCAPE_ROPE
	giveitem ITEM_HYPER_POTION
Route111_EventScript_StoryN2RewardGiven::
	setflag FLAG_NYX_STORY_N2_REWARD
	release
	end

Route111_EventScript_StoryN2RewardBagFull::
	msgbox Route111_Text_StoryN2RewardBagFull, MSGBOX_DEFAULT
	release
	end

@ Liefert Entscheidung 1 (Bits 0-1 von VAR_NYX_STORY_CHOICES) in VAR_RESULT.
Route111_EventScript_StoryReadNode1::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
Route111_EventScript_StoryReadNode1Loop::
	goto_if_lt VAR_0x8007, 4, Route111_EventScript_StoryReadNode1Done
	subvar VAR_0x8007, 4
	goto Route111_EventScript_StoryReadNode1Loop
Route111_EventScript_StoryReadNode1Done::
	copyvar VAR_RESULT, VAR_0x8007
	return

@ Liefert Entscheidung 2 (Bits 2-3 von VAR_NYX_STORY_CHOICES) in VAR_RESULT.
Route111_EventScript_StoryReadNode2::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
	setvar VAR_0x8008, 0
Route111_EventScript_StoryReadNode2Div::
	goto_if_lt VAR_0x8007, 4, Route111_EventScript_StoryReadNode2Mod
	subvar VAR_0x8007, 4
	addvar VAR_0x8008, 1
	goto Route111_EventScript_StoryReadNode2Div
Route111_EventScript_StoryReadNode2Mod::
Route111_EventScript_StoryReadNode2ModLoop::
	goto_if_lt VAR_0x8008, 4, Route111_EventScript_StoryReadNode2Done
	subvar VAR_0x8008, 4
	goto Route111_EventScript_StoryReadNode2ModLoop
Route111_EventScript_StoryReadNode2Done::
	copyvar VAR_RESULT, VAR_0x8008
	return

@ Schreibt VAR_0x8006 (1 = A, 2 = B, 3 = C) in die Bits 2-3 von
@ VAR_NYX_STORY_CHOICES. Bits 0-1 (Entscheidung 1) und 4-7 bleiben erhalten.
Route111_EventScript_StoryWriteNode2::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
	setvar VAR_0x8008, 0
Route111_EventScript_StoryWriteNode2Div::
	goto_if_lt VAR_0x8007, 4, Route111_EventScript_StoryWriteNode2Low
	subvar VAR_0x8007, 4
	addvar VAR_0x8008, 1
	goto Route111_EventScript_StoryWriteNode2Div
Route111_EventScript_StoryWriteNode2Low::
	copyvar VAR_0x8009, VAR_0x8007          @ Bits 0-1
	setvar VAR_0x8005, 0
Route111_EventScript_StoryWriteNode2High::
	goto_if_lt VAR_0x8008, 4, Route111_EventScript_StoryWriteNode2Combine
	subvar VAR_0x8008, 4
	addvar VAR_0x8005, 1                    @ Bits 4-7
	goto Route111_EventScript_StoryWriteNode2High
Route111_EventScript_StoryWriteNode2Combine::
	copyvar VAR_NYX_STORY_CHOICES, VAR_0x8009
	goto_if_eq VAR_0x8006, 2, Route111_EventScript_StoryWriteNode2B
	goto_if_eq VAR_0x8006, 3, Route111_EventScript_StoryWriteNode2C
	addvar VAR_NYX_STORY_CHOICES, 4
	goto Route111_EventScript_StoryWriteNode2Upper
Route111_EventScript_StoryWriteNode2B::
	addvar VAR_NYX_STORY_CHOICES, 8
	goto Route111_EventScript_StoryWriteNode2Upper
Route111_EventScript_StoryWriteNode2C::
	addvar VAR_NYX_STORY_CHOICES, 12
Route111_EventScript_StoryWriteNode2Upper::
	goto_if_eq VAR_0x8005, 0, Route111_EventScript_StoryWriteNode2Done
	addvar VAR_NYX_STORY_CHOICES, 16
	subvar VAR_0x8005, 1
	goto Route111_EventScript_StoryWriteNode2Upper
Route111_EventScript_StoryWriteNode2Done::
	return

Route111_Text_StoryN2Intro:
	.string "SPURENLESER: Pst! Sieh dir das an.\n"
	.string "Hier im alten Bachbett sind Spuren.\p"
	.string "Große Pfoten, tief eingedrückt.\n"
	.string "Sie kommen vom Messlager im Norden\l"
	.string "und führen in die Schlucht.\p"
	.string "Das war ein Absol. Es ist gerannt,\n"
	.string "als wäre es auf der Flucht.\p"
	.string "Was willst du jetzt tun?$"

Route111_Text_StoryN2AskAgain:
	.string "SPURENLESER: Die Spuren sind noch\n"
	.string "frisch. Entscheide dich in Ruhe.$"

Route111_Text_StoryN2ChoiceA_Follow:
	.string "Du folgst den Spuren leise in die\n"
	.string "Schlucht. Der Spurenleser bleibt\l"
	.string "ein Stück hinter dir.$"

Route111_Text_StoryN2ChoiceA_Absol:
	.string "Zwischen den Felsen steht das\n"
	.string "Absol. Sein Blick ist kalt und leer,\l"
	.string "doch es zittert am ganzen Körper.\p"
	.string "Du bleibst stehen, gehst in die\n"
	.string "Hocke und sprichst ganz leise mit\l"
	.string "ihm.$"

Route111_Text_StoryN2ChoiceA_Flee:
	.string "Das Absol weicht zurück … und flieht\n"
	.string "tiefer in die Schlucht, Richtung\l"
	.string "Mine.\p"
	.string "Im Sand bleibt ein Büschel weißes\n"
	.string "Fell liegen.\p"
	.string "Für einen Moment hat es dich\n"
	.string "angesehen. Vielleicht merkt es sich,\l"
	.string "dass du ihm nichts tun wolltest.$"

Route111_Text_StoryN2ChoiceB:
	.string "Du erzählst dem Spurenleser, was im\n"
	.string "Messlager geschehen ist, und bittest\l"
	.string "ihn, WARREN und LYRA zu warnen.\p"
	.string "SPURENLESER: Gute Idee. Vier Augen\n"
	.string "sehen mehr als zwei.\p"
	.string "Wenig später kommt eine Nachricht:\n"
	.string "Beide wissen Bescheid. Die Spur des\l"
	.string "Absols führt weiter zur Grabung und\l"
	.string "hinunter Richtung Tiefenstollen.$"

Route111_Text_StoryN2ChoiceC_Tap:
	.string "Du erinnerst dich an den Sender im\n"
	.string "Messlager und zapfst mit dem\l"
	.string "Spurenleser den Funkverkehr an.\p"
	.string "SENDER: “Transport vorbereiten.\n"
	.string "Ziel: SCHACHT 111. Die Kristalle\l"
	.string "gehen weiter nach ORRE.”$"

Route111_Text_StoryN2ChoiceC_Known:
	.string "{PLAYER}: Diese Begriffe kenne ich …\n"
	.string "In den Devon-Unterlagen stand genau\l"
	.string "das: der Resonanz-Stabilisator und\l"
	.string "eine Lieferung über den Schacht.$"

Route111_Text_StoryN2ChoiceC_After:
	.string "SPURENLESER: SCHACHT 111 … Das muss\n"
	.string "die Mine unter der Grabung sein.\p"
	.string "Pass auf. Wenn die merken, dass\n"
	.string "jemand mithört, werden sie vorsichtig.$"

Route111_Text_StoryN2RewardA:
	.string "SPURENLESER: Du warst sanft zu ihm.\n"
	.string "Nimm das hier. Es beruhigt Pokémon,\l"
	.string "die Angst haben.$"

Route111_Text_StoryN2RewardB:
	.string "SPURENLESER: WARREN hat das hier für\n"
	.string "dich dagelassen. Als Dankeschön.$"

Route111_Text_StoryN2RewardC:
	.string "SPURENLESER: In einer der Kisten am\n"
	.string "Messlager lag noch etwas. Nimm es,\l"
	.string "falls du dort unten in die Enge\l"
	.string "gerätst.$"

Route111_Text_StoryN2RewardBagFull:
	.string "SPURENLESER: Oh, dein Beutel ist\n"
	.string "voll. Ich hebe es für dich auf.\l"
	.string "Komm wieder, wenn du Platz hast.$"

Route111_Text_StoryN2AfterA:
	.string "SPURENLESER: Das Büschel Fell liegt\n"
	.string "noch hier. Das Absol ist tiefer in\l"
	.string "die Schlucht geflohen, Richtung Mine.\p"
	.string "Aber es hat dich gesehen. Ich glaube,\n"
	.string "es hat gespürt, dass du es gut meinst.$"

Route111_Text_StoryN2AfterB:
	.string "SPURENLESER: WARREN und LYRA wissen\n"
	.string "Bescheid. Sie behalten die Grabung\l"
	.string "und den Tiefenstollen im Auge.\p"
	.string "Zusammen finden wir das Absol.$"

Route111_Text_StoryN2AfterC:
	.string "SPURENLESER: Der Funkverkehr nennt\n"
	.string "immer wieder SCHACHT 111.\p"
	.string "Dort unten bringen sie die Kristalle\n"
	.string "für ORRE zusammen.$"

@ Weg B: Warren erinnert sich nach seinem Pflichtkampf an die Warnung.
Route111_EventScript_WarrenStoryN2React::
	call Route111_EventScript_StoryReadNode2
	goto_if_ne VAR_RESULT, 2, Route111_EventScript_WarrenStoryN2ReactEnd
	msgbox Route111_Text_WarrenStoryN2B, MSGBOX_DEFAULT
Route111_EventScript_WarrenStoryN2ReactEnd::
	return

Route111_Text_WarrenStoryN2B:
	.string "WARREN: Und danke, dass du mich vor\n"
	.string "dem Absol gewarnt hast. Ein Pokémon\l"
	.string "mit so einem leeren Blick …\p"
	.string "Ich behalte die Wüste und die\n"
	.string "Grabung im Auge. Wenn ich etwas\l"
	.string "sehe, sage ich dir Bescheid!$"
