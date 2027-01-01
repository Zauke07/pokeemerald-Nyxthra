MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	.byte 0

MauvilleCity_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	setvar VAR_MAUVILLE_GYM_STATE, 0
	call_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_MoveWattsonBackToGym
	end

MauvilleCity_EventScript_MoveWattsonBackToGym::
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_WATTSON_REMATCH_AVAILABLE
	return

MauvilleCity_EventScript_Boy::
	msgbox MauvilleCity_Text_NurseHurtMonBackToHealth, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	msgbox MauvilleCity_Text_AllSortsOfPeopleComeThrough, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	msgbox MauvilleCity_Text_RydelVeryGenerous, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	msgbox MauvilleCity_Text_PokemonCanJumpYouOnBike, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign::
	msgbox MauvilleCity_Text_GameCornerSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_UncleAskPlayerToBattleWally
	msgbox MauvilleCity_Text_UncleHesTooPeppy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_UncleAskPlayerToBattleWally::
	msgbox MauvilleCity_Text_UncleCanYouBattleWally, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_Wally::
	lockall
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_WallyRequestBattleAgain
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWantToChallengeGym, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_UncleYourePushingIt, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_WallyWeCanBeatAnyone, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_Delay48
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWillYouBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_EventScript_BattleWallyPrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_BattleWally
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DeclineWallyBattle
	closemessage
	switch VAR_FACING
	case DIR_NORTH, MauvilleCity_EventScript_WallyAndUncleExitNorth
	case DIR_EAST, MauvilleCity_EventScript_WallyAndUncleExitEast
	end

MauvilleCity_EventScript_WallyAndUncleExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerFaceUncleNorth
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerNorth
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_WallyAndUncleExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerEast
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_DefeatedWally::
	removeobject LOCALID_MAUVILLE_WALLY
	removeobject LOCALID_MAUVILLE_WALLYS_UNCLE
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE
	setflag FLAG_DEFEATED_WALLY_MAUVILLE
	setvar VAR_WALLY_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottApproachPlayerNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottApproachPlayerEast
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MauvilleCity_Text_ScottYouDidntHoldBack, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SCOTT_STATE, 1
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottExitEast
	removeobject LOCALID_MAUVILLE_SCOTT
	releaseall
	end

MauvilleCity_EventScript_ScottApproachPlayerNorth::
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottApproachPlayerEast::
	setobjectxyperm LOCALID_MAUVILLE_SCOTT, 12, 13
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerEast
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitNorth
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitEast
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitEast
	waitmovement 0
	return

MauvilleCity_EventScript_BattleWally::
	msgbox MauvilleCity_Text_WallyHereICome, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_MAUVILLE, MauvilleCity_Text_WallyDefeat
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyIllGoBackToVerdanturf, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_ThankYouNotEnoughToBattle, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_UncleNoNeedToBeDown, MSGBOX_DEFAULT
	return

MauvilleCity_EventScript_DeclineWallyBattle::
	setflag FLAG_DECLINED_WALLY_BATTLE_MAUVILLE
	msgbox MauvilleCity_Text_WallyMyUncleWontKnowImStrong, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallyRequestBattleAgain::
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_WallyPleaseBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_Movement_WallyExitNorth1:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	step_end

MauvilleCity_Movement_WallyExitEast1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallyExitNorth2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_WallyExitEast2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast2:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitNorth:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitEast:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast1:
	delay_16
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth1:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_WallysUncleExitNorth1:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

MauvilleCity_Movement_WallysUncleExitEast1:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_PlayerFaceUncleNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerNorth:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerEast:
	walk_right
	walk_up
	step_end

MauvilleCity_Movement_WallysUncleExitNorth2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallysUncleExitEast2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_ScottApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

MauvilleCity_Movement_ScottExitNorth:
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

MauvilleCity_Movement_ScottExitEast:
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
	step_end

MauvilleCity_EventScript_Wattson::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_ReceivedThunderbolt
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, MauvilleCity_EventScript_CompletedNewMauville
	goto_if_set FLAG_GOT_BASEMENT_KEY_FROM_WATTSON, MauvilleCity_EventScript_BegunNewMauville
	msgbox MauvilleCity_Text_WattsonNeedFavorTakeKey, MSGBOX_DEFAULT
	giveitem ITEM_BASEMENT_KEY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_BASEMENT_KEY_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_BegunNewMauville::
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CompletedNewMauville::
	msgbox MauvilleCity_Text_WattsonThanksTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ReceivedThunderbolt::
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end

MauvilleCity_Text_UncleHesTooPeppy::
	.string "ONKEL: Seit dieser Unruhe in HOENN\n"
	.string "ist HEIKO kaum noch zu bremsen…\p"
	.string "Er will unbedingt stärker werden,\n"
	.string "um nicht einfach nur zuzusehen.$"

MauvilleCity_Text_WallyWantToChallengeGym::
	.string "HEIKO: Bitte, ONKEL! Lass mich die\n"
	.string "ARENA herausfordern!\p"
	.string "Sogar in WIESENFLUR war dieses\n"
	.string "seltsame Summen zu spüren, und TRASLA\l"
	.string "wurde ganz unruhig. Ich will stark\l"
	.string "genug sein, um zu helfen!$"

MauvilleCity_Text_UncleYourePushingIt::
	.string "ONKEL: Langsam, HEIKO… Es ist ja\n"
	.string "wunderbar, dass du so mutig geworden\l"
	.string "bist.\p"
	.string "Aber WALTERs ARENA ist kein Ort für\n"
	.string "einen übereilten Versuch.$"

MauvilleCity_Text_WallyWeCanBeatAnyone::
	.string "HEIKO: Ich überstürze nichts!\n"
	.string "TRASLA und ich haben jeden Tag\l"
	.string "trainiert - wir schaffen das!$"

MauvilleCity_Text_WallyWillYouBattleMe::
	.string "HEIKO: Oh! {PLAYER}!\n"
	.string "Was für ein Glück, dich zu treffen!\p"
	.string "Seit wir TRASLA gefangen haben, hat\n"
	.string "sich viel verändert. Ich will nicht\l"
	.string "mehr nur hinterherlaufen, während\l"
	.string "überall in HOENN Dinge passieren.\p"
	.string "Bitte, {PLAYER} - kämpfe gegen mich,\n"
	.string "damit mein ONKEL sieht, wie weit\l"
	.string "TRASLA und ich gekommen sind!$"

MauvilleCity_Text_WallyMyUncleWontKnowImStrong::
	.string "HEIKO: Oh… bitte, {PLAYER}. Ohne\n"
	.string "einen echten Kampf glaubt mir mein\l"
	.string "ONKEL nie, dass ich bereit bin…$"

MauvilleCity_Text_UncleCanYouBattleWally::
	.string "ONKEL: {PLAYER}{KUN}, richtig?\n"
	.string "Würdest du HEIKO den Gefallen tun\l"
	.string "und ehrlich gegen ihn kämpfen?\p"
	.string "Auf mich hört er gerade nicht…$"

MauvilleCity_Text_WallyPleaseBattleMe::
	.string "HEIKO: Bitte, {PLAYER}!\n"
	.string "Kämpfe gegen mich - halt dich nicht\l"
	.string "zurück!$"

MauvilleCity_Text_WallyHereICome::
	.string "HEIKO: Danke, {PLAYER}!\n"
	.string "Zeig mir alles, was du kannst -\l"
	.string "TRASLA und ich sind bereit!$"

MauvilleCity_Text_WallyDefeat::
	.string "HEIKO: … … … … … …\p"
	.string "Ich verstehe… Du bist wirklich schon\n"
	.string "so viel weiter als ich…$"

MauvilleCity_Text_WallyIllGoBackToVerdanturf::
	.string "HEIKO: ONKEL… Du hattest recht.\n"
	.string "Ich gehe erst mal zurück nach\l"
	.string "WIESENFLUR.$"

MauvilleCity_Text_ThankYouNotEnoughToBattle::
	.string "{PLAYER}, danke für den ehrlichen\n"
	.string "Kampf. Jetzt sehe ich, was mir noch\l"
	.string "fehlt.\p"
	.string "Nur der Wille allein reicht nicht -\n"
	.string "ich muss meine POKéMON noch besser\l"
	.string "verstehen. Aber ich gebe nicht auf!$"

MauvilleCity_Text_UncleNoNeedToBeDown::
	.string "ONKEL: Kopf hoch, HEIKO. Niederlagen\n"
	.string "gehören dazu - genau daraus wächst\l"
	.string "echte Stärke.\p"
	.string "Komm, wir fahren nach WIESENFLUR\n"
	.string "zurück und trainieren in Ruhe weiter.$"

MauvilleCity_Text_UncleVisitUsSometime::
	.string "ONKEL: Danke, {PLAYER}{KUN}. Du warst\n"
	.string "schon damals bei HEIKOs erstem Fang\l"
	.string "eine große Hilfe für ihn.\p"
	.string "Besuch uns ruhig einmal in WIESENFLUR,\n"
	.string "wenn dein Weg dich dorthin führt.$"

MauvilleCity_Text_WallyPokenavCall::
	.string "… … … … …\n"
	.string "…\p"
	.string "HEIKO: Hallo, {PLAYER}!\n"
	.string "Mein ONKEL hat mir ein POKéNAV\l"
	.string "gegeben!\p"
	.string "Ich trainiere hier weiter - und wenn\n"
	.string "du unterwegs Hilfe brauchst oder\l"
	.string "etwas Neues hörst, meld dich einfach!\p"
	.string "… … … … …\n"
	.string "Klick!$"

MauvilleCity_Text_RegisteredWally::
	.string "HEIKO wurde im POKéNAV-Verzeichnis\n"
	.string "eingetragen.$"

MauvilleCity_Text_ScottYouDidntHoldBack::
	.string "SCOTT: Stark gemacht, {PLAYER}{KUN}.\p"
	.string "Du hast HEIKO ernst genommen und dich\n"
	.string "nicht zurückgehalten. Genau so lernt\l"
	.string "man, worauf es ankommt.\p"
	.string "Übrigens: Hier in MALVENFROH laufen\n"
	.string "alle Fäden zusammen. Neben TEAM AQUA\l"
	.string "an der Küste wurden im Norden Späher\l"
	.string "von TEAM MAGMA gesehen.\p"
	.string "Und seltsame Techniker, die niemand\n"
	.string "kennt, haben Fragen zum Stromnetz\l"
	.string "gestellt. Bleib wachsam!$"

MauvilleCity_Text_WattsonNeedFavorTakeKey::
	.string "WALTER: Ah, {PLAYER}{KUN}! Gut, dass\n"
	.string "ich dich erwische! Wahahahaha…\l"
	.string "Na ja, zum Lachen ist es kaum.\p"
	.string "Unter ROUTE 110 liegt unser altes\n"
	.string "Kraftwerk NEU MALVENFROH. Seit dieses\l"
	.string "tiefe Summen durch die Kabel zieht,\l"
	.string "läuft der GENERATOR dort heiß!\p"
	.string "Schlimmer noch: Meine Leute melden\n"
	.string "fehlende Reglerteile und Spuren von\l"
	.string "fremden Technikern ohne Erlaubnis.\p"
	.string "Bitte nimm diesen KELLERSCHLÜSSEL,\n"
	.string "geh hinunter und schalte den\l"
	.string "GENERATOR ab, bevor das Netz ausfällt!$"

MauvilleCity_Text_WattsonWontBeChallenge::
	.string "WALTER: Du erreichst NEU MALVENFROH,\n"
	.string "indem du von ROUTE 110 aus nach Osten\l"
	.string "über das Wasser surfst.\p"
	.string "Schau dich dort gut um und schalte\n"
	.string "den GENERATOR ab. Ich zähle auf dich!$"

MauvilleCity_Text_WattsonThanksTakeTM::
	.string "WALTER: Wahahahaha! Das Netz ist\n"
	.string "wieder stabil, {PLAYER}{KUN}!\p"
	.string "Aber dass dort Teile fehlten, gefällt\n"
	.string "mir überhaupt nicht… Jemand hat an\l"
	.string "der Anlage herumgeschraubt.\p"
	.string "Als Dank gehört dir diese TM mit\n"
	.string "DONNERBLITZ. Pass unterwegs auf dich\l"
	.string "auf!$"

MauvilleCity_Text_WattsonYoungTakeCharge::
	.string "WALTER: Wahahahaha! Gut zu wissen,\n"
	.string "dass man sich in unruhigen Zeiten auf\l"
	.string "junge TRAINER wie dich verlassen kann!$"

MauvilleCity_Text_NurseHurtMonBackToHealth::
	.string "In MALVENFROH kreuzen sich alle Routen\n"
	.string "HOENNs. Lass deine POKéMON rechtzeitig\l"
	.string "im POKéMON-CENTER heilen!$"

MauvilleCity_Text_AllSortsOfPeopleComeThrough::
	.string "Hier kommen täglich Reisende aus allen\n"
	.string "Richtungen durch.\p"
	.string "Gestern sprachen einige von TEAM MAGMA\n"
	.string "im Norden - und von Technikern in\l"
	.string "dunkler Kleidung am Flussufer.$"

MauvilleCity_Text_RydelVeryGenerous::
	.string "Warst du schon bei RADLA? Seine Räder\n"
	.string "sind in ganz HOENN berühmt - gerade\l"
	.string "jetzt, wo man schnell unterwegs sein\l"
	.string "muss.$"

MauvilleCity_Text_PokemonCanJumpYouOnBike::
	.string "Selbst auf dem Fahrrad können wilde\n"
	.string "POKéMON plötzlich aus dem Gras\l"
	.string "springen. Seit Kurzem sind sie noch\l"
	.string "schreckhafter als sonst.$"

MauvilleCity_Text_CitySign::
	.string "MALVENFROH CITY\n"
	.string "“Das strahlende Herz des Stromnetzes”$"

MauvilleCity_Text_GymSign::
	.string "POKéMON-ARENA MALVENFROH CITY\n"
	.string "LEITER: WALTER\l"
	.string "“Der Mann unter Hochspannung!”$"

MauvilleCity_Text_BikeShopSign::
	.string "RADLAS RÄDER\n"
	.string "“Schnell unterwegs durch ganz HOENN!”$"

MauvilleCity_Text_GameCornerSign::
	.string "MALVENFROH CITY SPIELHALLE\n"
	.string "“Spaß und Spannung für alle!”$"

MauvilleCity_Text_ExplainTV::
	.string "Schaust du manchmal fern?\p"
	.string "Neulich lief ein Bericht über\n"
	.string "Stromschwankungen in MALVENFROH und\l"
	.string "seltsame Signale an der Küste.\p"
	.string "Die Moderatoren haben das Thema aber\n"
	.string "auffällig schnell wieder abgewürgt…$"

MauvilleCity_Text_BeenCheckingOutTV::
	.string "Läuft heute wieder etwas über die\n"
	.string "Stromschwankungen im Fernsehen?$"

MauvilleCity_EventScript_QuestBlockPensionEntry::
	@ Nur aktiv, nachdem der boese Pensionsleiter mit dem Ei abgehauen ist.
	goto_if_unset FLAG_PENDING_DAYCARE_EGG, MauvilleCity_EventScript_QuestBlockPensionEntry_End
	goto_if_unset FLAG_HIDE_ROUTE117_EVIL_NPC, MauvilleCity_EventScript_QuestBlockPensionEntry_End
	goto_if_set FLAG_DEFEATED_DAYCARE_KIDNAPPER, MauvilleCity_EventScript_QuestBlockPensionEntry_End
	lockall
	msgbox MauvilleCity_Text_PlayerCheckDaycareManFirst, MSGBOX_DEFAULT
	releaseall
	end

MauvilleCity_EventScript_QuestBlockPensionEntry_End:
	end

MauvilleCity_Text_PlayerCheckDaycareManFirst:
	.string "{COLOR PLAYER_CLR}{PLAYER}: Das stinkt doch bis\n"
	.string "zum Himmel…\p"
	.string "Bevor ich hier weiter laufe, check\n"
	.string "ich lieber, was mit dem Pensionsleiter\n"
	.string "abgeht.{COLOR WHITE}$"

