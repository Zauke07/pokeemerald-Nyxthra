MeteorFalls_1F_1R_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MeteorFalls_1F_1R_OnLoad
	.byte 0

MeteorFalls_1F_1R_OnLoad:
	call_if_set FLAG_SYS_GAME_CLEAR, MeteorFalls_1F_1R_EventScript_OpenStevensCave
	end

MeteorFalls_1F_1R_EventScript_OpenStevensCave::
	setmetatile 4, 1, METATILE_MeteorFalls_CaveEntrance_Top, TRUE
	setmetatile 3, 2, METATILE_MeteorFalls_CaveEntrance_Left, TRUE
	setmetatile 4, 2, METATILE_MeteorFalls_CaveEntrance_Bottom, FALSE
	setmetatile 5, 2, METATILE_MeteorFalls_CaveEntrance_Right, TRUE
	return

MeteorFalls_1F_1R_EventScript_MagmaStealsMeteoriteScene::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	delay 30
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, Common_Movement_WalkInPlaceDown
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_WithThisMeteorite, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_2, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, Common_Movement_Delay48
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_DontExpectMercyFromMagma, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, MeteorFalls_1F_1R_Movement_MagmaGruntApproachPlayer
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_HoldItRightThereMagma, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	addobject LOCALID_METEOR_FALLS_ARCHIE
	addobject LOCALID_METEOR_FALLS_AQUA_GRUNT_1
	addobject LOCALID_METEOR_FALLS_AQUA_GRUNT_2
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_METEOR_FALLS_ARCHIE, MeteorFalls_1F_1R_Movement_ArchieArrive
	applymovement LOCALID_METEOR_FALLS_AQUA_GRUNT_1, MeteorFalls_1F_1R_Movement_AquaGrunt1Arrive
	applymovement LOCALID_METEOR_FALLS_AQUA_GRUNT_2, MeteorFalls_1F_1R_Movement_AquaGrunt2Arrive
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_BeSeeingYouTeamAqua, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MeteorFalls_1F_1R_Movement_PushPlayerOutOfWay
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_1, MeteorFalls_1F_1R_Movement_MagmaGrunt1Exit
	applymovement LOCALID_METEOR_FALLS_MAGMA_GRUNT_2, MeteorFalls_1F_1R_Movement_MagmaGrunt2Exit
	waitmovement 0
	removeobject LOCALID_METEOR_FALLS_MAGMA_GRUNT_1
	removeobject LOCALID_METEOR_FALLS_MAGMA_GRUNT_2
	applymovement LOCALID_METEOR_FALLS_ARCHIE, MeteorFalls_1F_1R_Movement_ArchieApproachPlayer
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_ArchieSeenYouBefore, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_AQUA_GRUNT_1, MeteorFalls_1F_1R_Movement_AquaGrunt1ApproachArchie
	applymovement LOCALID_METEOR_FALLS_AQUA_GRUNT_2, MeteorFalls_1F_1R_Movement_AquaGrunt2ApproachArchie
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_BossWeShouldChaseMagma, MSGBOX_DEFAULT
	applymovement LOCALID_METEOR_FALLS_ARCHIE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_ArchieYesNoTellingWhatMagmaWillDo, MSGBOX_DEFAULT
	applymovement LOCALID_METEOR_FALLS_ARCHIE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MeteorFalls_1F_1R_Text_ArchieFarewell, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_ARCHIE, MeteorFalls_1F_1R_Movement_ArchieExit
	applymovement LOCALID_METEOR_FALLS_AQUA_GRUNT_1, MeteorFalls_1F_1R_Movement_AquaGrunt1Exit
	applymovement LOCALID_METEOR_FALLS_AQUA_GRUNT_2, MeteorFalls_1F_1R_Movement_AquaGrunt2Exit
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_METEOR_FALLS_ARCHIE
	removeobject LOCALID_METEOR_FALLS_AQUA_GRUNT_1
	removeobject LOCALID_METEOR_FALLS_AQUA_GRUNT_2
	setflag FLAG_HIDE_ROUTE_112_TEAM_MAGMA
	setflag FLAG_MET_ARCHIE_METEOR_FALLS
	setflag FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT
	setvar VAR_METEOR_FALLS_STATE, 1
	releaseall
	end

MeteorFalls_1F_1R_Movement_MagmaGruntApproachPlayer:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MeteorFalls_1F_1R_Movement_MagmaGrunt1Exit:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

MeteorFalls_1F_1R_Movement_MagmaGrunt2Exit:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

MeteorFalls_1F_1R_Movement_ArchieArrive:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MeteorFalls_1F_1R_Movement_AquaGrunt1Arrive:
	delay_16
	delay_16
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MeteorFalls_1F_1R_Movement_AquaGrunt2Arrive:
	delay_16
	delay_16
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MeteorFalls_1F_1R_Movement_ArchieExit:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MeteorFalls_1F_1R_Movement_ArchieApproachPlayer:
	walk_right
	walk_right
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

MeteorFalls_1F_1R_Movement_AquaGrunt1Exit:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MeteorFalls_1F_1R_Movement_AquaGrunt1ApproachArchie:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MeteorFalls_1F_1R_Movement_AquaGrunt2Exit:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MeteorFalls_1F_1R_Movement_AquaGrunt2ApproachArchie:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MeteorFalls_1F_1R_Movement_PushPlayerOutOfWay:
	walk_in_place_faster_down
	delay_4
	walk_in_place_faster_right
	lock_facing_direction
	walk_left
	unlock_facing_direction
	face_right
	step_end

MeteorFalls_1F_1R_EventScript_ProfCozmo::
	lock
	faceplayer
	goto_if_set FLAG_MET_PROF_COZMO, MeteorFalls_1F_1R_EventScript_MetCozmo
	msgbox MeteorFalls_1F_1R_Text_MeetProfCozmo, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_CHARM
	setflag FLAG_MET_PROF_COZMO
	release
	end

MeteorFalls_1F_1R_EventScript_MetCozmo::
	msgbox MeteorFalls_1F_1R_Text_WhatsTeamMagmaDoingAtMtChimney, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_1R_Text_WithThisMeteorite:
	.string "{COLOR RED}Hehehe! Der METEORIT schwingt genau\n"
	.string "im Takt des Rufs…\p"
	.string "Mit dieser Energie am SCHLOTBERG\n"
	.string "gehört HOENN bald uns!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_DontExpectMercyFromMagma:
	.string "{COLOR RED}Nanu? Wer schleicht da herum?\p"
	.string "Wenn du dich {COLOR LIGHT_RED}TEAM MAGMA{COLOR RED} in den Weg\n"
	.string "stellst, kennst du keine Gnade!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_HoldItRightThereMagma:
	.string "{COLOR BLUE}Halt! {COLOR LIGHT_RED}TEAM MAGMA{COLOR BLUE}, keinen Schritt\n"
	.string "weiter!\p"
	.string "Ihr wollt mit dem METEORITEN am\n"
	.string "SCHLOTBERG spielen? Das lassen wir\l"
	.string "nicht zu!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_BeSeeingYouTeamAqua:
	.string "{COLOR RED}Hehehe! Sogar {COLOR LIGHT_BLUE}TEAM AQUA{COLOR RED} taucht\n"
	.string "hier auf!\p"
	.string "Zu spät! Wir haben den METEORITEN\n"
	.string "bereits - und MARC wartet oben am\l"
	.string "SCHLOTBERG!\p"
	.string "Bleibt ruhig in eurem Wasser, ihr\n"
	.string "{COLOR LIGHT_BLUE}TEAM AQUA{COLOR RED}-Narren!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_ArchieSeenYouBefore:
	.string "{COLOR BLUE}ADRIAN: Du schon wieder… Aus dem\n"
	.string "OZEANMUSEUM in GRAPHITPORT.\p"
	.string "{PLAYER}, richtig? Dann weißt du\n"
	.string "inzwischen, was auf dem Spiel steht.\p"
	.string "{COLOR LIGHT_RED}TEAM MAGMA{COLOR BLUE} will die Energie dieses\n"
	.string "METEORITEN in den SCHLOTBERG leiten,\l"
	.string "um den Ruf aus der Tiefe mit Gewalt\l"
	.string "zu ersticken!\p"
	.string "Wenn der Vulkan dabei ausbricht,\n"
	.string "reißen diese Wahnsinnigen ganz HOENN\l"
	.string "mit sich!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_BossWeShouldChaseMagma:
	.string "{COLOR BLUE}BOSS, wir müssen {COLOR LIGHT_RED}TEAM MAGMA{COLOR BLUE} sofort\n"
	.string "zum SCHLOTBERG folgen!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_ArchieYesNoTellingWhatMagmaWillDo:
	.string "{COLOR BLUE}ADRIAN: Ganz recht! Keine Sekunde\n"
	.string "verlieren!\p"
	.string "Wenn MARC seine Maschine auf dem\n"
	.string "Gipfel startet, ist es zu spät!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_ArchieFarewell:
	.string "{COLOR BLUE}ADRIAN: {PLAYER} - wenn dir an HOENN\n"
	.string "etwas liegt, folge uns zum SCHLOTBERG.\l"
	.string "Bis gleich!{COLOR WHITE}$"

MeteorFalls_1F_1R_Text_MeetProfCozmo:
	.string "I-ich bin PROF. KOSMO…\p"
	.string "{COLOR LIGHT_RED}TEAM MAGMA{COLOR DARK_GRAY}{SHADOW LIGHT_GRAY} versprach mir gemeinsame\n"
	.string "Messungen zu diesem seltsamen Summen\l"
	.string "- und hier haben sie mir einfach den\l"
	.string "METEORITEN geraubt!\p"
	.string "Zum Glück haben sie im Durcheinander\n"
	.string "mit {COLOR LIGHT_BLUE}TEAM AQUA{COLOR DARK_GRAY}{SHADOW LIGHT_GRAY} meinen\l"
	.string "{COLOR LIGHT_BLUE}{SHADOW BLUE}SCHILLERPIN{COLOR DARK_GRAY}{SHADOW LIGHT_GRAY} übersehen.\p"
	.string "Bitte nimm diesen {COLOR LIGHT_BLUE}{SHADOW BLUE}SCHILLERPIN{COLOR DARK_GRAY}{SHADOW LIGHT_GRAY} -\n"
	.string "und halte TEAM MAGMA am SCHLOTBERG\l"
	.string "auf, bevor etwas Schlimmes passiert!$"

MeteorFalls_1F_1R_Text_WhatsTeamMagmaDoingAtMtChimney:
	.string "PROF. KOSMO: Der METEORIT reagierte\n"
	.string "stark auf das Summen… Was hat\l"
	.string "{COLOR LIGHT_RED}TEAM MAGMA{COLOR DARK_GRAY}{SHADOW LIGHT_GRAY} am SCHLOTBERG vor?!$"

