SootopolisCity_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SootopolisCity_Gym_1F_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_Gym_1F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, SootopolisCity_Gym_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_Gym_1F_OnTransition
	.byte 0

SootopolisCity_Gym_1F_OnTransition:
	setvar VAR_ICE_STEP_COUNT, 1
	end

SootopolisCity_Gym_1F_OnResume:
	setstepcallback STEP_CB_SOOTOPOLIS_ICE
	end

SootopolisCity_Gym_1F_OnLoad:
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special SetSootopolisGymCrackedIceMetatiles
	end

SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles::
	goto_if_lt VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_StopCheckingStairs  @ All stairs ice
	goto_if_lt VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_OpenFirstStairs
	goto_if_lt VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs
	setmetatile 8, 4, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 5, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs::
	setmetatile 8, 10, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 11, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstStairs::
	setmetatile 8, 15, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 16, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_StopCheckingStairs::
	return

SootopolisCity_Gym_1F_OnFrame:
	map_script_2 VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs
	map_script_2 VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs
	map_script_2 VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs
	map_script_2 VAR_ICE_STEP_COUNT, 0, SootopolisCity_Gym_1F_EventScript_FallThroughIce
	.2byte 0

SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_FallThroughIce::
	lockall
	delay 20
	applymovement LOCALID_PLAYER, SootopolisCity_Gym_1F_Movement_FallThroughIce
	waitmovement 0
	playse SE_FALL
	delay 60
	warphole MAP_SOOTOPOLIS_CITY_GYM_B1F
	waitstate
	end

SootopolisCity_Gym_1F_Movement_FallThroughIce:
	set_invisible
	step_end

SootopolisCity_Gym_1F_EventScript_Juan::
	trainerbattle_single TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanIntro, SootopolisCity_Gym_1F_Text_JuanDefeat, SootopolisCity_Gym_1F_EventScript_JuanDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_Gym_1F_EventScript_JuanRematch
	goto_if_unset FLAG_RECEIVED_TM_WATER_PULSE, SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2
	goto_if_unset FLAG_BADGE06_GET, SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge
	msgbox SootopolisCity_Gym_1F_Text_JuanPostBattle, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanDefeated::
	message SootopolisCity_Gym_1F_Text_ReceivedRainBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_BADGE08_GET
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	setvar VAR_SOOTOPOLIS_CITY_STATE, 6
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setvar VAR_0x8008, 8
	call Common_EventScript_SetGymTrainers
	call SootopolisCity_Gym_1F_EventScript_GiveWaterPulse
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox SootopolisCity_Gym_1F_Text_RegisteredJuan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_JUAN_MATCH_CALL
	release
	end

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	return

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	release
	end

SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge::
	msgbox SootopolisCity_Gym_1F_Text_GoGetFortreeBadge, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanRematch::
	trainerbattle_rematch_double TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanPreRematch, SootopolisCity_Gym_1F_Text_JuanRematchDefeat, SootopolisCity_Gym_1F_Text_JuanRematchNeedTwoMons
	msgbox SootopolisCity_Gym_1F_Text_JuanPostRematch, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SOOTOPOLIS_GYM, SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory
	msgbox SootopolisCity_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox SootopolisCity_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_GymStatueCertified::
	msgbox SootopolisCity_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_EventScript_GymStatue::
	msgbox SootopolisCity_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_Text_GymGuideAdvice:
	.string "Yo! Was geht, du Tryharder?\n"
	.string "Auf dem Weg zum Champ, {PLAYER}?\p"
	.string "Juans Arena ist komplett auf Wasser\n"
	.string "aufgebaut, also pass auf deinen Arsch auf.\p"
	.string "Um zu dem Schönling zu kommen, musst du\n"
	.string "über so einen beschissenen Eisboden…\p"
	.string "Sorry, mehr Tipps hab ich nicht für dich.\n"
	.string "Rutsch einfach nicht aus, du Noob!\p"
	.string "Den Rest musst du schon selbst carrien!$"

SootopolisCity_Gym_1F_Text_GymGuidePostVictory:
	.string "Krank! Du hast einfach Juan in den\n"
	.string "Boden gestampft. Der Typ hielt sich\l"
	.string "echt für den King von Hoenn!\p"
	.string "Check mal deine Trainer-Card ab!\p"
	.string "Wenn du alle Orden hast, kannst du\n"
	.string "direkt in die Pokémon-Liga reinpushen!$"

SootopolisCity_Gym_1F_Text_JuanIntro:
	.string "Willkommen in der ARENA von\n"
	.string "XENEROVILLE. Ich bin JUAN.\p"
	.string "Du warst es also, der RAYQUAZA gerufen\n"
	.string "und unsere Stadt vor dem Untergang\l"
	.string "bewahrt hat.\p"
	.string "Doch wahre Größe zeigt sich erst, wenn\n"
	.string "der Sturm vorbei ist - und neue\l"
	.string "Schatten am Horizont aufziehen.\p"
	.string "Zeig mir die Eleganz deiner Stärke!$"

@ Text gekürzt, um den Vanilla-Buffer-Overflow zu verhindern.
SootopolisCity_Gym_1F_Text_JuanDefeat:
	.string "Brillant… Einfach atemberaubend!\p"
	.string "Eine solche Ruhe und Entschlossenheit\n"
	.string "habe ich seit WASSILI nicht gesehen.\p"
	.string "Der SCHAUERORDEN gehört ganz dir!$"

SootopolisCity_Gym_1F_Text_ReceivedRainBadge:
	.string "{PLAYER} erhält den SCHAUERORDEN von\n"
	.string "JUAN!$"

SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis:
	.string "Mit allen acht ORDEN gehorchen dir nun\n"
	.string "sämtliche POKéMON - und du darfst\l"
	.string "KASKADE außerhalb von Kämpfen nutzen.\p"
	.string "Der Weg zur POKéMON LIGA in\n"
	.string "PRACHTPOLIS CITY steht dir offen.\p"
	.string "Nimm auch noch diese TM als Zeichen\n"
	.string "meiner Anerkennung.$"

SootopolisCity_Gym_1F_Text_ExplainWaterPulse:
	.string "TM03 enthält AQUAWELLE - ein Angriff,\n"
	.string "der Gegner mit rhythmischen Wellen\l"
	.string "verwirren kann.$"

SootopolisCity_Gym_1F_Text_RegisteredJuan:
	.string "ARENALEITER JUAN wurde im POKéNAV\n"
	.string "eingetragen.$"

SootopolisCity_Gym_1F_Text_JuanPostBattle:
	.string "Die Krise von XENEROVILLE ist gebannt,\n"
	.string "doch spüre ich, dass deine eigentliche\l"
	.string "Prüfung erst noch beginnt, {PLAYER}.\p"
	.string "Trag den SCHAUERORDEN mit Stolz!$"

SootopolisCity_Gym_1F_Text_GoGetFortreeBadge:
	.string "Dir fehlt noch ein scheiß Orden aus\n"
	.string "Hoenn, du Anfänger.\p"
	.string "Wenn du in die Liga willst, musst du dir\n"
	.string "erst den Orden aus Baumhausen holen.$"

SootopolisCity_Gym_1F_Text_GymStatue:
	.string "Pokémon-Arena Xeneroville$"

SootopolisCity_Gym_1F_Text_GymStatueCertified:
	.string "POKéMON ARENA von XENEROVILLE\p"
	.string "JUANS ANERKANNTE TRAINER:\n"
	.string "{PLAYER}$"

SootopolisCity_Gym_1F_Text_JuanPreRematch:
	.string "JUAN: Ah, CHAMP {PLAYER}! Wie schön,\n"
	.string "dich wieder in XENEROVILLE zu sehen.\p"
	.string "Lass uns erneut die Kunst des Kampfes\n"
	.string "zelebrieren!$"

SootopolisCity_Gym_1F_Text_JuanRematchDefeat:
	.string "Wieder einmal makellos gespielt!$"

SootopolisCity_Gym_1F_Text_JuanPostRematch:
	.string "JUAN: Deine Stärke wächst mit jeder\n"
	.string "Begegnung. Ich freue mich schon auf\l"
	.string "unser nächstes Duell!$"

SootopolisCity_Gym_1F_Text_JuanRematchNeedTwoMons:
	.string "JUAN: Für unseren Rückkampf bringe\n"
	.string "bitte mindestens zwei kampffähige\l"
	.string "POKéMON mit, {PLAYER}.$"

