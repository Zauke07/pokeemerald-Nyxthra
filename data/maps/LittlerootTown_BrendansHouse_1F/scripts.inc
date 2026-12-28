LittlerootTown_BrendansHouse_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LittlerootTown_BrendansHouse_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_BrendansHouse_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_BrendansHouse_1F_OnFrame
	.byte 0

LittlerootTown_BrendansHouse_1F_OnLoad:
	call_if_lt VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_SetMovingBoxes
	call_if_set FLAG_RECEIVED_RUNNING_SHOES, LittlerootTown_BrendansHouse_1F_EventScript_CheckShowShoesManual
	end

LittlerootTown_BrendansHouse_1F_OnTransition:
	call Common_EventScript_SetupRivalGfxId_FromPlayerStyle
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 3, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToDoor
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 5, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToStairs
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToTV
	call_if_lt VAR_LITTLEROOT_RIVAL_STATE, 2, LittlerootTown_BrendansHouse_1F_EventScript_SetReadyToMeetBrendan
	end

LittlerootTown_BrendansHouse_1F_EventScript_SetReadyToMeetBrendan::
	getplayerstyle
	goto_if_eq VAR_RESULT, STYLE_MAY, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_LEAF, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_LYRA, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_DAWN, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_HILDA, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_ROSA, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_SERENA, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_SELENE, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_GLORIA, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	goto_if_eq VAR_RESULT, STYLE_JULIANA, LittlerootTown_BrendansHouse_1F_EventScript_Ready
	return

LittlerootTown_BrendansHouse_1F_EventScript_Ready::
	setvar VAR_LITTLEROOT_RIVAL_STATE, 2
	return

LittlerootTown_BrendansHouse_1F_EventScript_SetMovingBoxes:
	setmetatile 5, 4, METATILE_BrendansMaysHouse_MovingBox_Open, TRUE
	setmetatile 5, 2, METATILE_BrendansMaysHouse_MovingBox_Closed, TRUE
	return

LittlerootTown_BrendansHouse_1F_EventScript_CheckShowShoesManual:
	getplayerstyle
	goto_if_eq VAR_RESULT, STYLE_BRENDAN, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_MAY, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_RED, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_LEAF, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_ETHAN, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_LYRA, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_LUCAS, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_DAWN, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_HILBERT, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	goto_if_eq VAR_RESULT, STYLE_HILDA, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	return

LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual:
	setmetatile 3, 7, METATILE_BrendansMaysHouse_BookOnTable, TRUE
	return

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToDoor:
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 9, 8
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToStairs:
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 8, 4
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToTV:
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 4, 5
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_BrendansHouse_1F_OnFrame:
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 3, LittlerootTown_BrendansHouse_1F_EventScript_EnterHouseMovingIn
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 5, LittlerootTown_BrendansHouse_1F_EventScript_GoUpstairsToSetClock
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_PetalburgGymReport
	map_script_2 VAR_LITTLEROOT_HOUSES_STATE_MAY, 1, LittlerootTown_BrendansHouse_1F_EventScript_YoureNewNeighbor
	map_script_2 VAR_LITTLEROOT_HOUSES_STATE_MAY, 3, PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV
	.2byte 0

LittlerootTown_BrendansHouse_1F_EventScript_GoUpstairsToSetClock::
	lockall
	msgbox PlayersHouse_1F_Text_GoSetTheClock, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs
	waitmovement 0
	warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 7, 1
	waitstate
	releaseall
	end

LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs:
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_EnterHouseMovingIn::
	lockall
	setvar VAR_0x8004, LOCALID_PLAYERS_HOUSE_1F_MOM
	setvar VAR_0x8005, MALE
	goto PlayersHouse_1F_EventScript_EnterHouseMovingIn
	end

LittlerootTown_BrendansHouse_1F_EventScript_PetalburgGymReport::
	lockall
	setvar VAR_0x8004, MALE
	setvar VAR_0x8005, LOCALID_PLAYERS_HOUSE_1F_MOM
	goto PlayersHouse_1F_EventScript_PetalburgGymReportMale
	end

LittlerootTown_BrendansHouse_1F_EventScript_YoureNewNeighbor::
	lockall
@	getplayerstyle
@	compare VAR_RESULT, STYLE_BRENDAN
@	goto_if_eq LittlerootTown_BrendansHouse_1F_EventScript_SkipNeighbor
@	compare VAR_RESULT, STYLE_RED
@	goto_if_eq LittlerootTown_BrendansHouse_1F_EventScript_SkipNeighbor
@	compare VAR_RESULT, STYLE_ETHAN
@	goto_if_eq LittlerootTown_BrendansHouse_1F_EventScript_SkipNeighbor
@	compare VAR_RESULT, STYLE_HILBERT
@	goto_if_eq LittlerootTown_BrendansHouse_1F_EventScript_SkipNeighbor
	playse SE_PIN
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, LittlerootTown_BrendansHouse_1F_Movement_RivalMomApproach
	waitmovement 0
	special GetRivalSonDaughterString
	msgbox RivalsHouse_1F_Text_OhYoureTheNewNeighbor, MSGBOX_DEFAULT
	setflag FLAG_MET_RIVAL_MOM
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	releaseall
	end

@LittlerootTown_BrendansHouse_1F_EventScript_SkipNeighbor:
	releaseall
	end

LittlerootTown_BrendansHouse_1F_Movement_RivalMomApproach:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_GoSeeRoom::
	lockall
	setvar VAR_0x8004, LOCALID_PLAYERS_HOUSE_1F_MOM
	setvar VAR_0x8005, MALE
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto PlayersHouse_1F_EventScript_MomGoSeeRoom
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival0::
	lockall
	setvar VAR_0x8008, 0
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival1::
	lockall
	setvar VAR_0x8008, 1
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival2::
	lockall
	setvar VAR_0x8008, 2
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival::
	lockall
	setvar VAR_0x8004, LOCALID_BRENDANSHOUSE_1F_RIVAL
	getplayerstyle
	goto LittlerootTown_BrendansHouse_1F_ContinueMeetRival

LittlerootTown_BrendansHouse_1F_ContinueMeetRival::
	playse SE_EXIT
	delay 10
	setvar VAR_0x8004, LOCALID_BRENDANSHOUSE_1F_RIVAL
	spawnrival_style
	delay 30
	playse SE_PIN
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call LittlerootTown_BrendansHouse_1F_EventScript_PlayerFaceBrendan
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	call_if_eq VAR_0x8008, 0, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer0
	call_if_eq VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer1
	call_if_eq VAR_0x8008, 2, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer2
	msgbox RivalsHouse_1F_Text_BrendanWhoAreYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs0
	call_if_eq VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs1
	call_if_eq VAR_0x8008, 2, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs2

	@ HIER NEU:
	setflag FLAG_FIX_RIVAL_DOOR_RAN_BRENDAN

	playse SE_EXIT
	removeobject LOCALID_BRENDANSHOUSE_1F_RIVAL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_BRENDAN
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	delay 30
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LittlerootTown_BrendansHouse_1F_EventScript_PlayerFaceBrendan::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer0::
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer0
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer1::
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer1
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer2::
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer2
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer0:
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer1:
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer2:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs0::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit0
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs0
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs1::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit1
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs1
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs2::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit2
	applymovement LOCALID_BRENDANSHOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs2
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit0:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit1:
	delay_16
	delay_8
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs0:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs1:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs2:
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	walk_up
	step_end

PlayersHouse_1F_Text_IsntItNiceInHere:
	.string "OPA: Na immerhin - trocken, stabil\n"
	.string "und kein Schimmel an der Wand.\p"
	.string "Willkommen im neuen Zuhause,\n"
	.string "{PLAYER}.$"

PlayersHouse_1F_Text_MoversPokemonGoSetClock:
	.string "Die Umzugs-Pokémon haben den Rest\n"
	.string "schon reingeschleppt.\p"
	.string "Dein Zimmer ist oben, {PLAYER}.\n"
	.string "Die Wanduhr hängt auch schon.\p"
	.string "Stell sie kurz ein, bevor wir\n"
	.string "hier den Überblick verlieren.$"

PlayersHouse_1F_Text_ArentYouInterestedInRoom:
	.string "OPA: Willst du dir dein Zimmer\n"
	.string "oben nicht erst mal ansehen,\l"
	.string "{PLAYER}?$"

PlayersHouse_1F_Text_GoSetTheClock:
	.string "OPA: {PLAYER}, stell erst die Uhr\n"
	.string "oben ein. Ohne Zeitgefühl kommen\l"
	.string "wir hier nicht weit.$"

PlayersHouse_1F_Text_OhComeQuickly:
	.string "OPA: {PLAYER}! Komm schnell runter!\p"
	.string "Im Fernsehen läuft gerade ein\n"
	.string "Sonderbericht aus HOENN!$"

PlayersHouse_1F_Text_MaybeDadWillBeOn:
	.string "OPA: Schau hin - die senden schon\n"
	.string "wieder über damals.$"

PlayersHouse_1F_Text_ChampRevealMay:
	.string "OPA: MAY…\p"
	.string "Ohne sie wäre HOENN damals bei der\n"
	.string "Katastrophe untergegangen.\p"
	.string "Deine Eltern haben das alles noch\n"
	.string "mit eigenen Augen erlebt.\p"
	.string "…\p"
	.string "Und jetzt melden sie schon wieder\n"
	.string "seltsame Störungen im Süden.$"

PlayersHouse_1F_Text_ChampRevealBrendan:
	.string "OPA: BRENDAN…\p"
	.string "Ohne ihn wäre HOENN damals bei der\n"
	.string "Katastrophe untergegangen.\p"
	.string "Deine Eltern haben das alles noch\n"
	.string "mit eigenen Augen erlebt.\p"
	.string "…\p"
	.string "Und jetzt melden sie schon wieder\n"
	.string "seltsame Störungen im Süden.$"

PlayersHouse_1F_Text_GoIntroduceYourselfNextDoor:
	.string "OPA: Nebenan wohnt PROF. BIRK.\n"
	.string "Er untersucht genau diese neuen\l"
	.string "Phänomene in HOENN.\p"
	.string "Geh rüber und stell dich vor.\n"
	.string "Wenn jemand weiß, was hier los ist,\l"
	.string "dann er.$"

PlayersHouse_1F_Text_SeeYouHoney:
	.string "OPA: Ich ruhe meine Knie kurz aus.\n"
	.string "Bleib auf den Wegen, {PLAYER}.$"

PlayersHouse_1F_Text_DidYouMeetProfBirch:
	.string "OPA: Hast du schon nebenan bei\n"
	.string "PROF. BIRK vorbeigeschaut?$"

PlayersHouse_1F_Text_YouShouldRestABit:
	.string "OPA: Du siehst erschöpft aus,\n"
	.string "{PLAYER}. Ruh dich kurz aus.\p"
	.string "Die Welt da draußen wartet auch\n"
	.string "fünf Minuten auf dich.$"

PlayersHouse_1F_Text_TakeCareHoney:
	.string "OPA: Pass gut auf dich und dein\n"
	.string "Team auf. Ich hab dich 15 Jahre\l"
	.string "durchgebracht - bleib heil.$"

PlayersHouse_1F_Text_GotDadsBadgeHeresSomethingFromMom:
	.string "OPA: Ein weiterer Orden?\p"
	.string "Du schlägst dich besser, als ich\n"
	.string "zu hoffen gewagt habe, {PLAYER}.\p"
	.string "Hier, nimm das mit. Das liegt bei\n"
	.string "mir ohnehin nur im Schrank.$"

PlayersHouse_1F_Text_DontPushYourselfTooHard:
	.string "Übertreib es da draußen nicht.\p"
	.string "Deine Eltern würden mir sonst\n"
	.string "gehörig die Leviten lesen.$"

PlayersHouse_1F_Text_IsThatAPokenav:
	.string "OPA: Ist das ein POKéNAV von\n"
	.string "der DEVON CORP.?\p"
	.string "Speicher meine Nummer ein. Falls\n"
	.string "unterwegs etwas ist, melde dich.$"

PlayersHouse_1F_Text_RegisteredMom:
	.string "OPA wurde im POKéNAV gespeichert.$"

PlayersHouse_1F_Text_Vigoroth1:
	.string "Fugiiiiih!$"

PlayersHouse_1F_Text_Vigoroth2:
	.string "Huggoh, uggo uggo…$"

PlayersHouse_1F_Text_ReportFromPetalburgGym:
	.string "REPORTER: Heute jährt sich erneut\n"
	.string "die Katastrophe, die HOENN beinahe\l"
	.string "zerstört hätte.\p"
	.string "Der damalige Champ rettete die\n"
	.string "Region - doch Forscher warnen vor\l"
	.string "neuen Energie-Rissen im Süden…$"

PlayersHouse_1F_Text_TheresAMovieOnTV:
	.string "Im Fernsehen läuft ein kurzer\n"
	.string "Wetterbericht für Süd-Hoenn:\p"
	.string "“Vereinzelte dunkle Nebelbänke\n"
	.string "rund um ROUTE 101 und ROSALTSTADT.”$"

PlayersHouse_1F_Text_RunningShoesManual:
	.string "Die Anleitung der TURBOTRETER:\p"
	.string "“Drücke B zum Umschalten zwischen\n"
	.string "Gehen und Rennen - oder ändere den\l"
	.string "Modus in den Optionen.”$"

PlayersHouse_1F_Text_TicketFromBrineyCameForYou:
	.string "OPA: {PLAYER}, hier ist Post für\n"
	.string "dich angekommen.\p"
	.string "Ein alter Seemann hat es geschickt.\n"
	.string "Nein, ich hab es nicht geöffnet.$"

PlayersHouse_1F_Text_PortsInSlateportLilycove:
	.string "OPA: Ein Fährticket?\p"
	.string "Die Fähre legt in GRAPHITPORT\n"
	.string "oder SEEGRASULB ab. Pass auf dich\l"
	.string "auf da draußen auf See.$"

PlayersHouse_1F_Text_IsThatABreakingStory:
	.string "OPA: Still mal kurz.\n"
	.string "Da kommt eine Eilmeldung rein.$"

PlayersHouse_1F_Text_LatiEmergencyNewsFlash:
	.string "EILMELDUNG: Über der HOENN-Region\n"
	.string "wurde soeben ein GRSSSS…\l"
	.string "farbenes Pokémon gesichtet.\p"
	.string "Unsere Sensoren konnten die genaue\n"
	.string "Signatur nicht zuordnen.\p"
	.string "Wir halten Sie auf dem Laufenden.$"

PlayersHouse_1F_Text_WhatColorDidTheySay:
	.string "OPA: Hast du das gehört, {PLAYER}?\p"
	.string "Welche Farbe hatte das Pokémon\n"
	.string "noch gleich?$"

PlayersHouse_1F_Text_StillUnknownPokemon:
	.string "OPA: Schon wieder eine Sichtung,\n"
	.string "die kein Gerät richtig erfasst.\p"
	.string "Diese Region steckt voller Rätsel.$"
