CaveOfOrigin_B1F_MapScripts::
	.byte 0

CaveOfOrigin_B1F_EventScript_Wallace::
	lock
	faceplayer
	msgbox CaveOfOrigin_B1F_Text_WallaceStory, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 60
	playse SE_PIN
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_Delay48
	waitmovement 0
	delay 30
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	waitmovement 0
	message CaveOfOrigin_B1F_Text_WhereIsRayquaza
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_WheresRayquaza::
	multichoice 0, 0, MULTI_WHERES_RAYQUAZA, FALSE
	switch VAR_RESULT
	case 0, CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin
	case 1, CaveOfOrigin_B1F_EventScript_AtMtPyre
	case 2, CaveOfOrigin_B1F_EventScript_AtSkyPillar
	case 3, CaveOfOrigin_B1F_EventScript_DontRemember
	goto CaveOfOrigin_B1F_EventScript_DontRemember
	end

CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin::
	message CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtMtPyre::
	message CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_DontRemember::
	message CaveOfOrigin_B1F_Text_CantYouRememberSomehow
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtSkyPillar::
	msgbox CaveOfOrigin_B1F_Text_WellHeadToSkyPillar, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreenspeed FADE_TO_BLACK, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setvar VAR_SOOTOPOLIS_CITY_STATE, 3
	removeobject LOCALID_CAVE_OF_ORIGIN_WALLACE
	clearflag FLAG_HIDE_SKY_PILLAR_WALLACE
	fadescreen FADE_FROM_BLACK
	release
	end

CaveOfOrigin_B1F_Text_WallaceStory:
	.string "WASSILI: {PLAYER}… Danke, dass du\n"
	.string "so schnell gekommen bist.\p"
	.string "GROUDON und KYOGRE wurden nicht aus\n"
	.string "eigenem Willen geweckt - ein fremdes\l"
	.string "Summen hat sie im Schlaf aufgewühlt,\l"
	.string "und die getrennten KUGELN taten den\l"
	.string "Rest.\p"
	.string "Nur ein einziges POKéMON kann ihren\n"
	.string "Zorn noch bändigen: RAYQUAZA, der\l"
	.string "Wächter des Himmels.$"

CaveOfOrigin_B1F_Text_WhereIsRayquaza:
	.string "WASSILI: Sag mir, {PLAYER} - weißt du,\n"
	.string "wo RAYQUAZA der Legende nach ruht?$"

CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin:
	.string "WASSILI: Wir stehen bereits in der\n"
	.string "URZEITHÖHLE… Nein, RAYQUAZA wacht\l"
	.string "hoch über dem Meer.$"

CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat:
	.string "WASSILI: Nein… Denk an einen uralten\n"
	.string "Turm draußen auf dem Meer, nahe\l"
	.string "ROUTE 131.$"

CaveOfOrigin_B1F_Text_CantYouRememberSomehow:
	.string "WASSILI: Überlege noch einmal -\n"
	.string "hoch in den Wolken über ROUTE 131…$"

CaveOfOrigin_B1F_Text_WellHeadToSkyPillar:
	.string "WASSILI: Genau - der HIMMELTURM!\p"
	.string "Ich eile voraus und öffne das Siegel\n"
	.string "am Eingang. Folge mir sofort, {PLAYER}!$"

