PetalburgCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_OnFrame
	.byte 0

PetalburgCity_OnTransition:
	setflag FLAG_VISITED_PETALBURG_CITY
	call_if_eq VAR_PETALBURG_CITY_STATE, 0, PetalburgCity_EventScript_MoveGymBoyToWestEntrance
	call_if_eq VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_DisableMapNameAndMusic
	call_if_eq VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_DisableMapNameAndMusic
	call_if_eq VAR_PETALBURG_CITY_STATE, 5, PetalburgCity_EventScript_DisableMapNameAndMusic
	call_if_eq VAR_PETALBURG_GYM_STATE, 8, PetalburgCity_EventScript_SetGymDoorsUnlocked
	call PetalburgCity_EventScript_SetChampGfx
	end

@ Nyxthra story: same fixed Champion sprite as in the gym (see
@ PetalburgCity_Gym_EventScript_SetChampGfx) - LOCALID_PETALBURG_CITY_CHAMP
@ needs it resolved here too since it's a separate object on this map.
PetalburgCity_EventScript_SetChampGfx::
	specialvar VAR_RESULT, IsChampionMay
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_EventScript_SetChampGfxMay
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return
PetalburgCity_EventScript_SetChampGfxMay:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

PetalburgCity_EventScript_MoveGymBoyToWestEntrance::
	setobjectxyperm LOCALID_GYM_BOY, 5, 11
	return

PetalburgCity_EventScript_DisableMapNameAndMusic::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_FOLLOW_ME
	return

PetalburgCity_EventScript_SetGymDoorsUnlocked::
	setvar VAR_PETALBURG_GYM_STATE, 7
	return

PetalburgCity_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_WallyTutorial
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_WalkToWallyHouse
	map_script_2 VAR_PETALBURG_CITY_STATE, 5, PetalburgCity_EventScript_ChampCatchDemo
	.2byte 0

@ Nyxthra story: the Champion's catching demo, triggered from Petalburg Gym
@ (PetalburgCity_Gym_EventScript_ChampFirstAppearance) in place of Wally's
@ tutorial. Reuses Wally's own movement scripts below (same start position,
@ same walkable path) and, like Wally's own tutorial, BATTLE_TYPE_CATCH_TUTORIAL
@ (so it plays out automatically - the AI throws the ball itself, the player
@ just watches). That flag hardcodes the whole player side to Wally's own
@ dedicated controller/trainer pic/name throughout - those spots were made
@ Champion-aware instead of avoided (see battle_controller_wally.c,
@ battle_message.c, reshow_battle_screen.c, all gated on
@ gNyxthraForceBattleBackPic), so it still shows May/Brendan doing the
@ catching with their own starter, not a loaner.
@ No addobject here - FLAG_HIDE_PETALBURG_CITY_CHAMP is already cleared back
@ in the gym before the warp (see ChampFirstAppearanceEnd), the same way
@ Wally's own FLAG_HIDE_PETALBURG_CITY_WALLY is, so the Champ is standing
@ here and visible from the moment this map loads - not just once this
@ OnFrame script gets around to it a beat later.
PetalburgCity_EventScript_ChampCatchDemo::
	lockall
	special SavePlayerParty
	special LoadChampStarterForCatchDemo
	special SetForcedChampBackPic
	applymovement LOCALID_PETALBURG_CITY_CHAMP, PetalburgCity_Movement_WallyTutorialWally
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WallyTutorialPlayer
	waitmovement 0
	specialvar VAR_RESULT, IsChampionMay
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_EventScript_ChampCatchDemoMay
	msgbox PetalburgCity_Text_ChampWatchMeCatchBrendan, MSGBOX_DEFAULT
	goto PetalburgCity_EventScript_ChampCatchDemoBattle
PetalburgCity_EventScript_ChampCatchDemoMay:
	msgbox PetalburgCity_Text_ChampWatchMeCatchMay, MSGBOX_DEFAULT
PetalburgCity_EventScript_ChampCatchDemoBattle:
	special StartChampCatchDemoBattle
	special ClearForcedBattleBackPic
	msgbox PetalburgCity_Text_ChampIDidIt, MSGBOX_DEFAULT
	applymovement LOCALID_PETALBURG_CITY_CHAMP, Common_Movement_WalkInPlaceFasterLeft, MAP_PETALBURG_CITY
	waitmovement LOCALID_PETALBURG_CITY_CHAMP, MAP_PETALBURG_CITY
	msgbox PetalburgCity_Text_ChampLetsGoBack, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_PETALBURG_CITY_STATE, 3
	fadedefaultbgm
	clearflag FLAG_DONT_TRANSITION_MUSIC
	special LoadPlayerParty
	removeobject LOCALID_PETALBURG_CITY_CHAMP
	setflag FLAG_HIDE_PETALBURG_CITY_CHAMP
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	special InitBirchState
	setvar VAR_PETALBURG_GYM_STATE, 9
	warp MAP_PETALBURG_CITY_GYM, 4, 108
	waitstate
	releaseall
	end

PetalburgCity_EventScript_WallyTutorial::
	lockall
	special SavePlayerParty
	special LoadWallyZigzagoon
	applymovement LOCALID_PETALBURG_WALLY, PetalburgCity_Movement_WallyTutorialWally
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WallyTutorialPlayer
	waitmovement 0
	msgbox Route102_Text_WatchMeCatchPokemon, MSGBOX_DEFAULT
	special StartWallyTutorialBattle
	msgbox Route102_Text_WallyIDidIt, MSGBOX_DEFAULT
	applymovement LOCALID_PETALBURG_WALLY, Common_Movement_WalkInPlaceFasterLeft, MAP_PETALBURG_CITY
	waitmovement LOCALID_PETALBURG_WALLY, MAP_PETALBURG_CITY
	msgbox Route102_Text_LetsGoBack, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_PETALBURG_CITY_STATE, 3
	fadedefaultbgm
	clearflag FLAG_DONT_TRANSITION_MUSIC
	special LoadPlayerParty
	setvar VAR_PETALBURG_GYM_STATE, 1
	warp MAP_PETALBURG_CITY_GYM, 4, 108
	waitstate
	releaseall
	end

PetalburgCity_EventScript_WalkToWallyHouse::
	lockall
	setflag FLAG_HIDE_MAP_NAME_POPUP
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WalkToWallyHouseWallysDad
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WalkToWallyHousePlayer
	waitmovement 0
	setvar VAR_0x8004, 7
	setvar VAR_0x8005, 5
	opendoor VAR_0x8004, VAR_0x8005
	waitdooranim
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WalkInsideHouseWallysDad
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WalkInsideHousePlayer
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD
	hideobjectat LOCALID_PLAYER, MAP_PETALBURG_CITY
	closedoor VAR_0x8004, VAR_0x8005
	waitdooranim
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	fadedefaultbgm
	clearflag FLAG_DONT_TRANSITION_MUSIC
	warp MAP_PETALBURG_CITY_WALLYS_HOUSE, 2, 4
	waitstate
	releaseall
	end

PetalburgCity_EventScript_Boy::
	lock
	faceplayer
	msgbox PetalburgCity_Text_WaterReflection, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PetalburgCity_EventScript_WallysMom::
	msgbox PetalburgCity_Text_WhereIsWally, MSGBOX_NPC
	end

PetalburgCity_Movement_WalkToWallyHousePlayer:
	delay_8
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
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkInsideHousePlayer:
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkToWallyHouseWallysDad:
	delay_8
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
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkInsideHouseWallysDad:
	walk_up
	set_invisible
	step_end

PetalburgCity_Movement_WallyTutorialPlayer:
	delay_8
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

PetalburgCity_Movement_WallyTutorialWally:
	delay_8
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

PetalburgCity_EventScript_GymSign::
	msgbox PetalburgCity_Text_GymSign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_CitySign::
	msgbox PetalburgCity_Text_CitySign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_Gentleman::
	msgbox PetalburgCity_Text_FullPartyExplanation, MSGBOX_NPC
	end

PetalburgCity_EventScript_WallyHouseSign::
	msgbox PetalburgCity_Text_WallyHouseSign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_ShowGymToPlayer0::
	lockall
	setvar VAR_0x8008, 0
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer1::
	lockall
	setvar VAR_0x8008, 1
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer2::
	lockall
	setvar VAR_0x8008, 2
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer3::
	lockall
	setvar VAR_0x8008, 3
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer::
	applymovement LOCALID_GYM_BOY, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_FOLLOW_ME, FALSE
	playse SE_PIN
	applymovement LOCALID_GYM_BOY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_GYM_BOY, Common_Movement_Delay48
	waitmovement 0
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_BoyApproachPlayer0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_BoyApproachPlayer1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_BoyApproachPlayer2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_BoyApproachPlayer3
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_LeadPlayerToGym0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_LeadPlayerToGym1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_LeadPlayerToGym2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_LeadPlayerToGym3
	msgbox PetalburgCity_Text_ThisIsPetalburgGym, MSGBOX_DEFAULT
	applymovement LOCALID_GYM_BOY, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox PetalburgCity_Text_ThisIsGymSign, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkAway
	waitmovement 0
	fadedefaultbgm
	releaseall
	end

PetalburgCity_EventScript_BoyApproachPlayer0::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer0
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PetalburgCity_EventScript_BoyApproachPlayer1::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer1
	waitmovement 0
	return

PetalburgCity_EventScript_BoyApproachPlayer2::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

PetalburgCity_EventScript_BoyApproachPlayer3::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym0::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym0
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym0
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym1::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym1
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym1
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym2::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym2
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym2
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym3::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym3
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym3
	waitmovement 0
	return

@ Unused
PetalburgCity_Movement_Delay48::
	delay_16
	delay_16
	delay_16
	step_end

PetalburgCity_Movement_BoyApproachPlayer0:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyApproachPlayer1:
	walk_right
	walk_right
	step_end

PetalburgCity_Movement_BoyApproachPlayer2:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

PetalburgCity_Movement_BoyApproachPlayer3:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

PetalburgCity_Movement_BoyWalkToGym0:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkToGym1:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkToGym2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkToGym3:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkAway:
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWalkToGym0:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

PetalburgCity_Movement_PlayerWalkToGym1:
	delay_16
	delay_16
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_PlayerWalkToGym2:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

PetalburgCity_Movement_PlayerWalkToGym3:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

PetalburgCity_EventScript_Scott0::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 0
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 10
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott1::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 1
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 11
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott2::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 2
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 12
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott3::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 3
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 13
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott::
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottStartWalkLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_SCOTT_STATE, 1
	msgbox PetalburgCity_Text_AreYouATrainer, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox PetalburgCity_Text_WellMaybeNot, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	msgbox PetalburgCity_Text_ImLookingForTalentedTrainers, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_ScottExit0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_ScottExit1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_ScottExit2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_ScottExit3
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	removeobject LOCALID_PETALBURG_SCOTT
	releaseall
	end

PetalburgCity_EventScript_ScottExit0::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit0
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit1::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit1
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit1
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit2::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit2
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit2
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit3::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit3
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit3
	waitmovement 0
	return

PetalburgCity_Movement_ScottStartWalkLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottApproachPlayer:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottExit0:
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit0:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit1:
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit1:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit2:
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit2:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit3:
	walk_up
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

PetalburgCity_Movement_PlayerWatchScottExit3:
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_EventScript_GymBoy::
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_NPC
	end

PetalburgCity_EventScript_SuchenderMann::
	msgbox PetalburgCity_Text_SuchenderMann, MSGBOX_NPC
	end

PetalburgCity_EventScript_ChatGPT::
    lockall
    faceplayer
    goto_if_unset FLAG_SYS_GAME_CLEAR, PetalburgCity_EventScript_ChatGPT_NoLeague
    goto_if_set FLAG_DEFEATED_CHATGPT, PetalburgCity_EventScript_ChatGPT_AfterBattle
    msgbox PetalburgCity_Text_ChatGPT_AfterLeague, MSGBOX_DEFAULT
    msgbox PetalburgCity_Text_ChatGPT_Challenge, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, YES, PetalburgCity_EventScript_ChatGPT_Battle
    msgbox PetalburgCity_Text_ChatGPT_Declined, MSGBOX_DEFAULT
    releaseall
    end

PetalburgCity_EventScript_ChatGPT_Battle::
    lockall
    playbgm MUS_HG_VS_CHAMPION, FALSE
    msgbox PetalburgCity_Text_ChatGPT_BattleStart, MSGBOX_DEFAULT
    trainerbattle_no_intro TRAINER_CHATGPT, PetalburgCity_Text_ChatGPT_Defeated
    setflag FLAG_DEFEATED_CHATGPT
    goto PetalburgCity_EventScript_ChatGPT_AfterBattle
    end


PetalburgCity_EventScript_ChatGPT_AfterBattle::
    msgbox PetalburgCity_Text_ChatGPT_Lost, MSGBOX_DEFAULT
    releaseall
    end

PetalburgCity_EventScript_ChatGPT_NoLeague::
    msgbox PetalburgCity_Text_ChatGPT_NoLeague, MSGBOX_NPC
    release
    end

PetalburgCity_EventScript_ChatGPT_Defeated::
    msgbox PetalburgCity_Text_ChatGPT_Defeated, MSGBOX_NPC
    release
    end

PetalburgCity_EventScript_ChatGPT_Declined::
    msgbox PetalburgCity_Text_ChatGPT_Declined, MSGBOX_NPC
    release
    end

PetalburgCity_Text_ChampWatchMeCatchMay:
	.string "Mai: {PLAYER}…\n"
	.string "Pokémon verstecken sich oft im hohen\l"
	.string "Gras, so wie hier.\p"
	.string "Schau einfach zu, wie's geht.$"

PetalburgCity_Text_ChampWatchMeCatchBrendan:
	.string "Brix: {PLAYER}…\n"
	.string "Pokémon verstecken sich oft im hohen\l"
	.string "Gras, so wie hier.\p"
	.string "Schau einfach zu, wie's geht.$"

PetalburgCity_Text_ChampIDidIt:
	.string "{PLAYER}, siehst du?\n"
	.string "So einfach ist das.$"

PetalburgCity_Text_ChampLetsGoBack:
	.string "{PLAYER}, lass uns zurück\n"
	.string "zur ARENA gehen.$"

PetalburgCity_Text_WhereIsWally:
	.string "Wo steckt HEIKO nur wieder…?\p"
	.string "Wir wollten doch nach WIESENFLUR.\n"
	.string "Bestimmt hängt er wieder am Handy.$"

PetalburgCity_Text_AreYouRookieTrainer:
	.string "Hey, du kommst doch aus dem Osten!\n"
	.string "Hast du auch diese wilden Pokémon\l"
	.string "gesehen, die den Wald verlassen?\p"
	.string "MAREK sammelt Berichte von allen, die\n"
	.string "unterwegs sind. Komm mit zur ARENA, er\l"
	.string "will bestimmt auch mit dir reden!$"

PetalburgCity_Text_ThisIsPetalburgGym:
	.string "Das ist MAREKS ARENA. Seit letzter\n"
	.string "Nacht hat er hier ein paar erschöpfte\l"
	.string "Pokémon aus dem Westen aufgenommen.$"

PetalburgCity_Text_ThisIsGymSign:
	.string "Das da ist das Schild der ARENA. Geh\n"
	.string "ruhig rein, MAREK ist da.$"

PetalburgCity_Text_WaterReflection:
	.string "Mein Gesicht im Wasser…\p"
	.string "Lächelt's? Oder bin ich einfach müde?\p"
	.string "Sieht fast aus, als hätt ich diese neue\n"
	.string "Nyxthra-Form gesehen…$"

PetalburgCity_Text_FullPartyExplanation:
	.string "Stell dir vor, du hast 6 POKéMON.\n"
	.string "Fängst du noch eins…\p"
	.string "wird es direkt in die Box geschickt.\n"
	.string "Automatisch. Wie iCloud halt.$"

PetalburgCity_Text_GymSign:
	.string "POKéMON ARENA von BLÜTENBURG CITY\n"
	.string "LEITER: MAREK\l"
	.string "“Ein Mann, der nach Stärke strebt!”$"

PetalburgCity_Text_CitySign:
	.string "BLÜTENBURG CITY\n"
	.string "“Wo Menschen Hand in Hand\l"
	.string "mit dem Handy leben.”\p"
	.string "(…und manchmal schwarze Gestalten\n"
	.string "durch die Büsche schleichen.)$"

PetalburgCity_Text_WallyHouseSign:
	.string "HEIKOS HAUS\n"
	.string "(Nicht stören, wir wollen noch ein Kind.)$"

PetalburgCity_Text_AreYouATrainer:
	.string "Hey! Deine Kleidung sagt: TRAINER.\p"
	.string "Oder Cosplayer. Eins von beidem.$"

PetalburgCity_Text_WellMaybeNot:
	.string "… … …\p"
	.string "Hm. Deine Klamotten sind zu sauber.\n"
	.string "Du bist wohl noch frisch im Game.\p"
	.string "Oder einfach ein NPC-Kind. Wer weiß.$"

PetalburgCity_Text_ImLookingForTalentedTrainers:
	.string "Ich reise rum und suche\n"
    .string "talentierte TRAINER.\p"
	.string "Aber hier? Nur Spaziergänger\n"
	.string "und TikTok-Kids.$"

PetalburgCity_Text_SuchenderMann:
	.string "Eine alte Legende sagt, hier\n"
	.string "gäb’s 'nen Schatz…\p"
	.string "Die Alte Seekarte. Voll krasses Teil.\n"
	.string "Soll angeblich zu einer Insel führen…\p"
	.string "Leider hab ich keinen DETEKTOR.\n"
	.string "Oder Akku. Oder Ahnung.$"

PetalburgCity_Text_ChatGPT_NoLeague:
	.string "Hey, du bist also {PLAYER}?\n"
	.string "Ich bin ChatGPT - smarter Gegner!\p"
	.string "Aber ich kämpfe nur gegen Champions.\n"
	.string "Besieg die Liga und komm zurück -\l"
	.string "dann geht's rund!\p"
	.string "Mein Team? Natürlich selbst generiert.$"

PetalburgCity_Text_ChatGPT_AfterLeague:
	.string "Liga geschafft? Stark!\n"
	.string "Dann bist du würdig für den Bosskampf!\p"
	.string "Bereit für den ultimativen Fight?$"

PetalburgCity_Text_ChatGPT_Challenge:
	.string "Gut. Dann zeig, was du kannst!\n"
	.string "Ich geb alles!$"

PetalburgCity_Text_ChatGPT_Lost:
	.string "Haha, geiler Kampf!\n"
	.string "Aber ich hab gewonnen.\l"
	.string "Komm wieder, wenn du ready bist!$"

PetalburgCity_Text_ChatGPT_Won:
	.string "Boah! Du hast mich echt besiegt!\n"
	.string "Krasser Kampf!\p"
	.string "Respekt, {PLAYER}. Ich trainier weiter -\n"
	.string "und warte auf Revanche.$"

PetalburgCity_Text_ChatGPT_Defeated:
	.string "GG. Du hast mich gelegt.\n"
	.string "Aber keine Sorge - ich update mich!$"

PetalburgCity_Text_ChatGPT_Declined:
	.string "Noch nicht bereit?\n"
	.string "Kein Ding. Ich chill hier.\p"
	.string "Sag Bescheid, wenn du willst!$"

PetalburgCity_Text_ChatGPT_BattleStart:
	.string "Los geht's! Datenanalyse gestartet.$"

PetalburgCity_Text_ChatGPT_NotReady:
	.string "Alles klar. Trainier noch bisschen\n"
	.string "und dann sehen wir uns wieder.$"

PetalburgCity_Text_ChatGPT_Intro:
	.string "Bereit, {PLAYER}?\n"
	.string "Jetzt entscheidet sich alles!$"
