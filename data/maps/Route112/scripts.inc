Route112_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route112_OnTransition
	.byte 0

Route112_OnTransition:
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	end

Route112_EventScript_MagmaGrunts::
	lockall
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox Route112_Text_LeaderGoingToAwakenThing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox Route112_Text_YeahWeNeedMeteorite, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox Route112_Text_OhThatsWhyCrewWentToFallarbor, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	delay 40
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox Route112_Text_CantLetAnyonePassUntilTheyreBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE112_GRUNT_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

Route112_EventScript_MtChimneyCableCarSign::
	msgbox Route112_Text_MtChimneyCableCarSign, MSGBOX_SIGN
	end

Route112_EventScript_MtChimneySign::
	msgbox Route112_Text_MtChimneySign, MSGBOX_SIGN
	end

Route112_EventScript_RouteSignLavaridge::
	msgbox Route112_Text_RouteSignLavaridge, MSGBOX_SIGN
	end

Route112_EventScript_Hiker::
	msgbox Route112_Text_NotEasyToGetBackToLavaridge, MSGBOX_NPC
	end

Route112_EventScript_Brice::
	trainerbattle_single TRAINER_BRICE, Route112_Text_BriceIntro, Route112_Text_BriceDefeat
	msgbox Route112_Text_BricePostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Trent::
	trainerbattle_single TRAINER_TRENT_1, Route112_Text_TrentIntro, Route112_Text_TrentDefeat, Route112_EventScript_RegisterTrent
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route112_EventScript_RematchTrent
	msgbox Route112_Text_TrentPostBattle, MSGBOX_DEFAULT
	release
	end

Route112_EventScript_RegisterTrent::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route112_Text_TrentRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_TRENT_1
	release
	end

Route112_EventScript_RematchTrent::
	trainerbattle_rematch TRAINER_TRENT_1, Route112_Text_TrentRematchIntro, Route112_Text_TrentRematchDefeat
	msgbox Route112_Text_TrentRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Larry::
	trainerbattle_single TRAINER_LARRY, Route112_Text_LarryIntro, Route112_Text_LarryDefeat
	msgbox Route112_Text_LarryPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Carol::
	trainerbattle_single TRAINER_CAROL, Route112_Text_CarolIntro, Route112_Text_CarolDefeat
	msgbox Route112_Text_CarolPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Bryant::
	trainerbattle_single TRAINER_BRYANT, Route112_Text_BryantIntro, Route112_Text_BryantDefeat
	msgbox Route112_Text_BryantPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_EventScript_Shayla::
	trainerbattle_single TRAINER_SHAYLA, Route112_Text_ShaylaIntro, Route112_Text_ShaylaDefeat
	msgbox Route112_Text_ShaylaPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_Text_LeaderGoingToAwakenThing::
	.string "Meinst du, MARC zieht das am\n"
	.string "SCHLOTBERG wirklich durch, um diesem\l"
	.string "Ruf aus dem Meer etwas entgegenzu-\l"
	.string "setzen?$"

Route112_Text_YeahWeNeedMeteorite::
	.string "Klar! TEAM AQUA gräbt am Meer herum,\n"
	.string "und wir brauchen diesen METEORITEN,\l"
	.string "um die Energie des Vulkans zu bündeln.$"

Route112_Text_OhThatsWhyCrewWentToFallarbor::
	.string "Deshalb sind unsere Leute also nach\n"
	.string "LAUBWECHSELFELD zu PROF. KOSMO\l"
	.string "aufgebrochen!$"

Route112_Text_CantLetAnyonePassUntilTheyreBack::
	.string "Genau. Und bis der METEORIT hier ist,\n"
	.string "kommt niemand zur SEILBAHN durch -\l"
	.string "weder DEVON noch sonst wer!$"

Route112_Text_NotEasyToGetBackToLavaridge::
	.string "Ich wollte eigentlich zurück nach\n"
	.string "MALVENFROH, aber wenn ich diese\l"
	.string "Stufen hinunterspringe, ist der Weg\l"
	.string "zurück nach BAD LAVASTADT weit.$"

Route112_Text_MtChimneyCableCarSign::
	.string "SEILBAHN ZUM SCHLOTBERG\n"
	.string "“Bequem hinauf zum Gipfel! {UP_ARROW}”$"

Route112_Text_MtChimneySign::
	.string "SCHLOTBERG\n"
	.string "“Heimat des Vulkans - Weg nach\l"
	.string "BAD LAVASTADT und zum Gipfel.”$"

Route112_Text_RouteSignLavaridge::
	.string "ROUTE 112\n"
	.string "{LEFT_ARROW} BAD LAVASTADT$"

Route112_EventScript_Plinfa::
	specialvar VAR_RESULT, IsWildRandomizerEnabled
	goto_if_eq VAR_RESULT, TRUE, Route112_EventScript_Plinfa_RandomizerText
	msgbox Route112_Text_Plinfa, MSGBOX_NPC
	end

Route112_EventScript_Plinfa_RandomizerText::
	msgbox Route112_Text_PlinfaRandomizer, MSGBOX_NPC
	end

Route112_Text_Plinfa:
	.string "Tipp:\p"
	.string "Auf dieser Route versteckt sich ein\n"
	.string "Starter aus der 4 Generation mit\l"
	.string "einer Spawnrate von 1%!\p"
	.string "Welches es ist, musst du selbst\n"
	.string "herausfinden :D !$"

Route112_Text_PlinfaRandomizer:
	.string "Tipp:\p"
	.string "Wild-Randomizer ist aktiv.\n"
	.string "Der feste 1%-Starter-Hinweis\l"
	.string "gilt deshalb hier nicht.\p"
	.string "Die Wild-Spawns werden über deinen\n"
	.string "Seed neu gemappt!$"

Route112_EventScript_MagmaCrate::
	lockall
	msgbox Route112_Text_MagmaCrate, MSGBOX_DEFAULT
	releaseall
	end

Route112_EventScript_MagmaSurveyor::
	msgbox Route112_Text_MagmaSurveyor, MSGBOX_NPC
	end

Route112_Text_MagmaSurveyor:
	.string "Wir vermessen hier den Vulkan.\n"
	.string "Dafür braucht Team MAGMA Ruhe!\p"
	.string "Komisch ist nur: Im FEURIGEN PFAD\n"
	.string "war schon jemand vor uns.\p"
	.string "Da standen leere Käfige rum.\n"
	.string "Das waren jedenfalls nicht wir.$"

Route112_Text_MagmaCrate:
	.string "Eine Kiste von Team MAGMA.\n"
	.string "Darin liegen Seile und Messgeräte.$"

Route112_EventScript_FarmerTobias::
	trainerbattle_single TRAINER_NYX_FARMER_TOBIAS, Route112_Text_FarmerTobiasIntro, Route112_Text_FarmerTobiasDefeat
	msgbox Route112_Text_FarmerTobiasPostBattle, MSGBOX_AUTOCLOSE
	end

Route112_Text_FarmerTobiasIntro:
	.string "Frische Bergluft und harte Arbeit\n"
	.string "halten meine Hof-Pokémon topfit!\l"
	.string "Zeig mal, was du draufhast!$"

Route112_Text_FarmerTobiasDefeat:
	.string "Holla, du wirbelst ja mehr Staub auf\n"
	.string "als mein Miltank auf der Weide!$"

Route112_Text_FarmerTobiasPostBattle:
	.string "Ein fairer Kampf tut gut nach der\n"
	.string "Ernte. Gute Reise zum Schlotberg!$"

