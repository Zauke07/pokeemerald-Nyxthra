Route118_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route118_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route118_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route118_OnFrame
	.byte 0

Route118_OnTransition:
	gettimeofday
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq Route118_OnTransition_ShowNightRocket
	setflag FLAG_TEMP_1F
	goto Route118_OnTransition_AfterNightRocket
Route118_OnTransition_ShowNightRocket:
	clearflag FLAG_TEMP_1F
Route118_OnTransition_AfterNightRocket:
	call GabbyAndTy_EventScript_UpdateLocation
	call_if_eq VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_HideMapNamePopup
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_EAST, AbnormalWeather_StartGroudonWeather
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_WEST, AbnormalWeather_StartGroudonWeather
	end

Route118_OnLoad:
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_EAST, AbnormalWeather_EventScript_PlaceTilesRoute118East
	call_if_eq VAR_ABNORMAL_WEATHER_LOCATION, ABNORMAL_WEATHER_ROUTE_118_WEST, AbnormalWeather_EventScript_PlaceTilesRoute118West
	end

Route118_OnFrame:
	map_script_2 VAR_SHOULD_END_ABNORMAL_WEATHER, 1, AbnormalWeather_EventScript_EndEventAndCleanup_1
	.2byte 0

Route118_EventScript_GoodRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_GOOD_ROD, Route118_EventScript_ReceivedGoodRod
	msgbox Route118_Text_YouAgreeGoodRodIsGood, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route118_EventScript_ReceiveGoodRod
	goto_if_eq VAR_RESULT, NO, Route118_EventScript_DeclineGoodRod
	end

Route118_EventScript_ReceiveGoodRod::
	msgbox Route118_Text_IdenticalMindsTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_GOOD_ROD
	msgbox Route118_Text_TryYourLuckFishing, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_DeclineGoodRod::
	msgbox Route118_Text_DontYouLikeToFish, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_ReceivedGoodRod::
	msgbox Route118_Text_TryCatchingMonWithGoodRod, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_Girl::
	msgbox Route118_Text_CanCrossRiversWithSurf, MSGBOX_NPC
	end

Route118_EventScript_RouteSignMauville::
	msgbox Route118_Text_RouteSignMauville, MSGBOX_SIGN
	end

Route118_EventScript_RouteSign119::
	msgbox Route118_Text_RouteSign119, MSGBOX_SIGN
	end

Route118_EventScript_StevenTrigger0::
	lockall
	setvar VAR_0x8008, 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenApproachLedge0
	waitmovement 0
	goto Route118_EventScript_StevenTrigger
	end

Route118_EventScript_StevenTrigger1::
	lockall
	setvar VAR_0x8008, 1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	goto Route118_EventScript_StevenTrigger
	end

Route118_EventScript_StevenTrigger2::
	lockall
	setvar VAR_0x8008, 2
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenApproachLedge2
	waitmovement 0
	goto Route118_EventScript_StevenTrigger
	end

Route118_EventScript_StevenTrigger::
	playse SE_LEDGE
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenJumpLedge
	waitmovement 0
	delay 30
	msgbox Route118_Text_StevenQuestions, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, Route118_EventScript_StevenExit0
	call_if_eq VAR_0x8008, 1, Route118_EventScript_StevenExit1
	call_if_eq VAR_0x8008, 2, Route118_EventScript_StevenExit2
	setvar VAR_ROUTE118_STATE, 1
	removeobject LOCALID_ROUTE118_STEVEN
	releaseall
	end

Route118_EventScript_StevenExit0::
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit0
	waitmovement 0
	return

Route118_EventScript_StevenExit1::
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit1
	waitmovement 0
	return

Route118_EventScript_StevenExit2::
	applymovement LOCALID_PLAYER, Route118_Movement_PlayerWatchStevenExit
	applymovement LOCALID_ROUTE118_STEVEN, Route118_Movement_StevenExit2
	waitmovement 0
	return

Route118_Movement_PlayerWatchStevenExit:
	delay_16
	walk_in_place_faster_right
	step_end

Route118_Movement_StevenApproachLedge0:
	walk_left
	step_end

Route118_Movement_StevenApproachLedge2:
	walk_right
	step_end

Route118_Movement_StevenJumpLedge:
	jump_2_down
	delay_16
	walk_down
	step_end

Route118_Movement_StevenExit0:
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
	step_end

Route118_Movement_StevenExit1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Route118_Movement_StevenExit2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Route118_EventScript_Rose::
	trainerbattle_single TRAINER_ROSE_1, Route118_Text_RoseIntro, Route118_Text_RoseDefeat, Route118_EventScript_RegisterRose
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route118_EventScript_RematchRose
	msgbox Route118_Text_RosePostBattle, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_RegisterRose::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route118_Text_RoseRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ROSE_1
	release
	end

Route118_EventScript_RematchRose::
	trainerbattle_rematch TRAINER_ROSE_1, Route118_Text_RoseRematchIntro, Route118_Text_RoseRematchDefeat
	msgbox Route118_Text_RosePostRematch, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Barny::
	trainerbattle_single TRAINER_BARNY, Route118_Text_BarnyIntro, Route118_Text_BarnyDefeat
	msgbox Route118_Text_BarnyPostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Wade::
	trainerbattle_single TRAINER_WADE, Route118_Text_WadeIntro, Route118_Text_WadeDefeat
	msgbox Route118_Text_WadePostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Dalton::
	trainerbattle_single TRAINER_DALTON_1, Route118_Text_DaltonIntro, Route118_Text_DaltonDefeat, Route118_EventScript_RegisterDalton
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route118_EventScript_RematchDalton
	msgbox Route118_Text_DaltonPostBattle, MSGBOX_DEFAULT
	release
	end

Route118_EventScript_RegisterDalton::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route118_Text_DaltonRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DALTON_1
	release
	end

Route118_EventScript_RematchDalton::
	trainerbattle_rematch TRAINER_DALTON_1, Route118_Text_DaltonRematchIntro, Route118_Text_DaltonRematchDefeat
	msgbox Route118_Text_DaltonPostRematch, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Perry::
	trainerbattle_single TRAINER_PERRY, Route118_Text_PerryIntro, Route118_Text_PerryDefeat
	msgbox Route118_Text_PerryPostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Chester::
	trainerbattle_single TRAINER_CHESTER, Route118_Text_ChesterIntro, Route118_Text_ChesterDefeat
	msgbox Route118_Text_ChesterPostBattle, MSGBOX_AUTOCLOSE
	end

Route118_EventScript_Deandre::
	trainerbattle_single TRAINER_DEANDRE, Route118_Text_DeandreIntro, Route118_Text_DeandreDefeat
	msgbox Route118_Text_DeandrePostBattle, MSGBOX_AUTOCLOSE
	end

Route111_Text_StevenQuestions::
	.string "TROY: Oh, du bist’s wieder, {PLAYER}{KUN}.\p"
	.string "Erinnerst du dich? Ich bin TROY. Wir sind\n"
	.string "uns in dieser staubigen Höhle bei\l"
	.string "FAUSTAUHAVEN über den Weg gelaufen.\p"
	.string "Hast du seitdem eigentlich mal was\n"
	.string "Brauchbares vor die Flinte bekommen?\p"
	.string "Die Welt ist voll von POKéMON, aber das\n"
	.string "meiste davon ist nutzloser Abfall.\p"
	.string "Wenn du nur deine süßen Lieblinge\n"
	.string "hätscheln willst, bitte. Das ist genau\l"
	.string "das, was ich von einem Amateur erwarte.\p"
	.string "Aber wenn du jemals ernst genommen\n"
	.string "werden willst, solltest du anfangen,\l"
	.string "auf Qualität statt auf Optik zu setzen.\p"
	.string "Was sagst du? Hast du überhaupt den\n"
	.string "Verstand, um das zu begreifen?\p"
	.string "Ach, vergiss es. Warum verschwende ich\n"
	.string "meine Zeit mit dir?\p"
	.string "Wir sehen uns sicher wieder. Versuch bis\n"
	.string "dahin, nicht komplett zu versagen.$"

Route118_Text_YouAgreeGoodRodIsGood::
	.string "Hmm!\n"
	.string "Die PROFIANGEL ist das einzig Wahre!\p"
	.string "Oder willst du etwa behaupten, dass du\n"
	.string "mit dem alten Schrott zufrieden bist?$"

Route118_Text_IdenticalMindsTakeThis::
	.string "Hmm!\n"
	.string "Wenigstens in diesem Punkt bist du\n"
	.string "kein totaler Volltrottel!\p"
	.string "Hmm!\n"
	.string "Hier, nimm diese PROFIANGEL, damit du\n"
	.string "nicht länger wie ein Penner aussiehst!$"

Route118_Text_TryYourLuckFishing::
	.string "Wo immer Wasser ist, kannst du deine\n"
	.string "Zeit mit Angeln verschwenden.\l"
	.string "Vielleicht ziehst du ja mal keinen Müll raus.$"

Route118_Text_DontYouLikeToFish::
	.string "Was ist los? Zu fein, um sich die Hände\n"
	.string "schmutzig zu machen?$"

Route118_Text_TryCatchingMonWithGoodRod::
	.string "Versuch wenigstens mit der PROFIANGEL\n"
	.string "ein paar POKéMON zu fangen, die nicht\l"
	.string "nach zwei Sekunden umkippen.$"

Route118_Text_CanCrossRiversWithSurf::
	.string "Mit SURFER überquerst du selbst breite\n"
	.string "Flüsse - aber bleib wachsam, die\l"
	.string "Strömung im Osten hat zugenommen.$"

Route118_Text_RouteSignMauville::
	.string "ROUTE 118\n"
	.string "{LEFT_ARROW} MALVENFROH CITY$"

Route118_Text_RouteSign119::
	.string "ROUTE 118\n"
	.string "{UP_ARROW} ROUTE 119$"

Route118_EventScript_Ottaro::
	specialvar VAR_RESULT, IsWildRandomizerEnabled
	goto_if_eq VAR_RESULT, TRUE, Route118_EventScript_Ottaro_RandomizerText
	msgbox Route118_Text_Ottaro, MSGBOX_NPC
	end

Route118_EventScript_Ottaro_RandomizerText::
	msgbox Route118_Text_OttaroRandomizer, MSGBOX_NPC
	end

Route118_Text_Ottaro:
	.string "Tipp:\p"
	.string "Auf dieser Route versteckt sich ein\n"
	.string "Starter aus der 5 Generation mit\l"
	.string "einer Spawnrate von 1%!\p"
	.string "Welches es ist, musst du selbst\n"
	.string "herausfinden :D !$"

Route118_Text_OttaroRandomizer:
	.string "Tipp:\p"
	.string "Wild-Randomizer ist aktiv.\n"
	.string "Der feste 1%-Starter-Hinweis\l"
	.string "gilt deshalb hier nicht.\p"
	.string "Die Wild-Spawns werden über deinen\n"
	.string "Seed neu gemappt!$"

Route118_Text_StevenQuestions::
	.string "TROY: {PLAYER}{KUN}! Gut, dich auf der\n"
	.string "Ostseite wiederzusehen.\p"
	.string "Ich habe gehört, was auf dem\n"
	.string "SCHLOTBERG geschehen ist. MARC wollte\l"
	.string "den Ruf mit Vulkanenergie ersticken -\l"
	.string "und seitdem kippt das Wetter im Osten.\p"
	.string "Vom KLIMA-INSTITUT auf ROUTE 119\n"
	.string "kommen beunruhigende Meldungen. Und\l"
	.string "letzte Nacht wurde auf dieser Straße\l"
	.string "ein dunkler Lastwagen ohne Kennung\l"
	.string "gesehen…\p"
	.string "Behalte die Augen offen, {PLAYER}{KUN}.\n"
	.string "Wir sehen uns bald wieder.$"

Route118_EventScript_RocketTruck::
	lock
	msgbox Route118_Text_RocketTruck, MSGBOX_DEFAULT
	release
	end

Route118_Text_RocketTruck:
	.string "Ein dunkler Lastwagen ohne Kennung.\n"
	.string "Auf der Plane schimmert ein\l"
	.string "verblasstes rotes R…$"

Route118_EventScript_RocketAgentFabian::
	trainerbattle_single TRAINER_NYX_ROCKET_AGENT_FABIAN, Route118_Text_RocketAgentFabianIntro, Route118_Text_RocketAgentFabianDefeat
	msgbox Route118_Text_RocketAgentFabianPostBattle, MSGBOX_AUTOCLOSE
	end

Route118_Text_RocketAgentFabianIntro:
	.string "Guten Abend. Keine Sorge, ich\n"
	.string "beobachte hier lediglich die\l"
	.string "Messwerte dieses merkwürdigen Rufs.\p"
	.string "Mein Auftraggeber interessiert sich\n"
	.string "sehr für dieses Summen…\p"
	.string "Da du so neugierig bist, gestattest\n"
	.string "du mir doch sicher einen kurzen Test?$"

Route118_Text_RocketAgentFabianDefeat:
	.string "Bemerkenswert. Deine Pokémon reagieren\n"
	.string "erstaunlich ruhig auf die Frequenz.$"

Route118_Text_RocketAgentFabianPostBattle:
	.string "Lass dich nicht aufhalten. Wir sind\n"
	.string "vor Morgengrauen ohnehin wieder fort.\p"
	.string "Mein Auftraggeber wird deine Daten\n"
	.string "höchst aufschlussreich finden…$"

