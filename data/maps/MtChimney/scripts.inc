MtChimney_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtChimney_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtChimney_OnTransition
	.byte 0

MtChimney_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 1
	end

MtChimney_OnResume:
	setstepcallback STEP_CB_ASH
	end

MtChimney_EventScript_Archie::
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieGoStopTeamMagma
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieBusyFighting
	closemessage
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_ArchieGoStopTeamMagma::
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	return

MtChimney_EventScript_ArchieBusyFighting::
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	return

MtChimney_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MtChimney_Text_MeteoriteWillActivateVolcano, MSGBOX_DEFAULT
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_Delay48
	waitmovement 0
	msgbox MtChimney_Text_MaxieIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MAXIE_MT_CHIMNEY, MtChimney_Text_MaxieDefeat
	msgbox MtChimney_Text_MaxieYouHaventSeenLastOfMagma, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_CHIMNEY_MAXIE
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_1
	removeobject LOCALID_MT_CHIMNEY_TABITHA
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_2
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA
	fadescreenswapbuffers FADE_FROM_BLACK
	setobjectxyperm LOCALID_MT_CHIMNEY_ARCHIE, 10, 12
	addobject LOCALID_MT_CHIMNEY_ARCHIE
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieApproachPlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieApproachPlayerNorth
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MtChimney_Text_ArchieThankYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieExitEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieExitNorth
	removeobject LOCALID_MT_CHIMNEY_ARCHIE
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	clearflag FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY
	releaseall
	end

MtChimney_EventScript_ArchieApproachPlayerEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieApproachPlayerNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerNorth
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitEast::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitEast
	waitmovement 0
	return

MtChimney_EventScript_ArchieExitNorth::
	applymovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitNorth
	waitmovement 0
	return

MtChimney_EventScript_LavaCookieLady::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox MtChimney_Text_LavaCookiesJust200, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_DeclineLavaCookie
	checkmoney 200
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_NotEnoughMoney
	msgbox MtChimney_Text_ThankYouDear, MSGBOX_DEFAULT
	checkitemspace ITEM_LAVA_COOKIE
	call_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RemoveMoney
.if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_OFF
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	hidemoneybox
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end
.else
	hidemoneybox
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end
.endif @ OW_SHOW_ITEM_DESCRIPTIONS


MtChimney_EventScript_RemoveMoney::
	removemoney 200
	updatemoneybox
	return

MtChimney_EventScript_DeclineLavaCookie::
	msgbox MtChimney_Text_OhFineThen, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_EventScript_NotEnoughMoney::
	msgbox MtChimney_Text_YouveNotGotTheMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_Movement_ArchieApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

MtChimney_Movement_ArchieExitEast:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_ArchieApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

MtChimney_Movement_ArchieExitNorth:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused2:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused3:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused4:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused5:
	delay_16
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused6:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused7:
	delay_16
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused8:
	delay_16
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

MtChimney_Movement_Unused9:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused10:
	walk_down
	step_end

MtChimney_Movement_Unused11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused12:
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused13:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused14:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_right
	step_end

MtChimney_Movement_Unused15:
	walk_left
	walk_in_place_faster_right
	delay_16
	step_end

MtChimney_EventScript_BusyAquaGrunt1::
	msgbox MtChimney_Text_MagmaOutnumbersUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt2::
	msgbox MtChimney_Text_LessHabitatForWaterPokemon, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt3::
	msgbox MtChimney_Text_MagmasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MT_CHIMNEY, MtChimney_Text_TabithaIntro, MtChimney_Text_TabithaDefeat
	msgbox MtChimney_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_2, MtChimney_Text_Grunt2Intro, MtChimney_Text_Grunt2Defeat
	msgbox MtChimney_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_BusyMagmaGrunt1::
	msgbox MtChimney_Text_TeamAquaAlwaysMessingWithPlans, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt2::
	msgbox MtChimney_Text_MeteoritesPackAmazingPower, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt3::
	msgbox MtChimney_Text_YouBetterNotMessWithUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt4::
	msgbox MtChimney_Text_AquasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt5::
	msgbox MtChimney_Text_DouseThemInFire, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt6::
	msgbox MtChimney_Text_KeepMakingMoreLand, MSGBOX_SIGN
	end

MtChimney_EventScript_MagmaPoochyena::
	msgbox MtChimney_Text_Bufoh, MSGBOX_SIGN
	end

MtChimney_EventScript_AquaPoochyena::
	msgbox MtChimney_Text_Bushaa, MSGBOX_SIGN
	end

MtChimney_EventScript_MeteoriteMachine::
	lockall
	goto_if_unset FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, MtChimney_EventScript_MachineOn
	goto_if_set FLAG_RECEIVED_METEORITE, MtChimney_EventScript_MachineOff
	msgbox MtChimney_Text_RemoveTheMeteorite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_LeaveMeteoriteAlone
	msgbox MtChimney_Text_PlayerRemovedMeteorite, MSGBOX_DEFAULT
	giveitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_METEORITE
	releaseall
	end

MtChimney_EventScript_LeaveMeteoriteAlone::
	msgbox MtChimney_Text_PlayerLeftMeteorite, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOff::
	msgbox MtChimney_Text_MachineMakesNoResponse, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOn::
	msgbox MtChimney_Text_MeteoriteFittedOnMachine, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_RouteSign::
	msgbox MtChimney_Text_RouteSign, MSGBOX_SIGN
	end

MtChimney_EventScript_Shelby::
	trainerbattle_single TRAINER_SHELBY_1, MtChimney_Text_ShelbyIntro, MtChimney_Text_ShelbyDefeat, MtChimney_EventScript_DefeatedShelby
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RematchShelby
	msgbox MtChimney_Text_ShelbyPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_DefeatedShelby::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_ShelbyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SHELBY_1
	release
	end

MtChimney_EventScript_RematchShelby::
	trainerbattle_rematch TRAINER_SHELBY_1, MtChimney_Text_ShelbyRematchIntro, MtChimney_Text_ShelbyRematchDefeat
	msgbox MtChimney_Text_ShelbyPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Melissa::
	trainerbattle_single TRAINER_MELISSA, MtChimney_Text_MelissaIntro, MtChimney_Text_MelissaDefeat
	msgbox MtChimney_Text_MelissaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sheila::
	trainerbattle_single TRAINER_SHEILA, MtChimney_Text_SheilaIntro, MtChimney_Text_SheilaDefeat
	msgbox MtChimney_Text_SheilaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Shirley::
	trainerbattle_single TRAINER_SHIRLEY, MtChimney_Text_ShirleyIntro, MtChimney_Text_ShirleyDefeat
	msgbox MtChimney_Text_ShirleyPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1, MtChimney_Text_Grunt1Intro, MtChimney_Text_Grunt1Defeat
	msgbox MtChimney_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sawyer::
	trainerbattle_single TRAINER_SAWYER_1, MtChimney_Text_SawyerIntro, MtChimney_Text_SawyerDefeat, MtChimney_EventScript_SawyerDefeated
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_SawyerRematch
	msgbox MtChimney_Text_SawyerPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_SawyerDefeated::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_SawyerRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SAWYER_1
	release
	end

MtChimney_EventScript_SawyerRematch::
	trainerbattle_rematch TRAINER_SAWYER_1, MtChimney_Text_SawyerRematchIntro, MtChimney_Text_SawyerRematchDefeat
	msgbox MtChimney_Text_SawyerPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_Text_MeteoriteWillActivateVolcano::
	.string "Die Resonanz dieses METEORITEN…\p"
	.string "Sobald die Maschine die Energie in den\n"
	.string "Krater bündelt, erwacht der SCHLOTBERG\l"
	.string "mit voller Wucht!\p"
	.string "Kein Ruf aus dem Abgrund wird dem\n"
	.string "Feuer der Erde standhalten…$"

MtChimney_Text_MaxieIntro::
	.string "MARC: Hm? Wer wagt es, diesen Moment\n"
	.string "zu stören?\p"
	.string "… … … … … …\p"
	.string "Ah. Du bist also der junge TRAINER,\n"
	.string "der TEAM AQUA in GRAPHITPORT die\l"
	.string "Stirn geboten hat.\p"
	.string "Dann hör mir genau zu.\n"
	.string "Seit dieser Ruf aus dem Meeresgrund\l"
	.string "dringt, verändert sich das Meer.\l"
	.string "ADRIAN will diese Macht wecken - und\l"
	.string "damit ganz HOENN ins Chaos stürzen.\p"
	.string "TEAM MAGMA wird nicht zusehen, wie\n"
	.string "das Land verschlungen wird! Mit dem\l"
	.string "METEORITEN wecken wir die Urkraft des\l"
	.string "Vulkans als Gegengewicht!\p"
	.string "Selbst wenn der Gipfel dafür bebt -\n"
	.string "ich lasse nicht zu, dass du diesen\l"
	.string "Plan aufhältst!$"

MtChimney_Text_MaxieDefeat::
	.string "Unmöglich…!\p"
	.string "Ein einziges Kind durchkreuzt meine\n"
	.string "Berechnungen am SCHLOTBERG?!$"

MtChimney_Text_MaxieYouHaventSeenLastOfMagma::
	.string "MARC: …Genug. Die Maschine ist\n"
	.string "instabil - wir ziehen uns zurück.\p"
	.string "Aber mach dir nichts vor, Kind.\n"
	.string "Der Ruf aus der Tiefe schweigt nicht,\l"
	.string "nur weil du mich aufgehalten hast.\p"
	.string "Selbst ohne den METEORITEN… sobald\n"
	.string "TEAM MAGMA die ROTE KUGEL in Händen\l"
	.string "hält, entscheiden wir über HOENNs\l"
	.string "Zukunft!$"

MtChimney_Text_TabithaIntro::
	.string "Hehehe! Den ganzen Weg bis zum Gipfel\n"
	.string "geschafft?\p"
	.string "Zu spät! MARC hat den METEORITEN\n"
	.string "bereits eingesetzt - gleich übertönt\l"
	.string "der SCHLOTBERG alles!$"

MtChimney_Text_TabithaDefeat::
	.string "Urgh… Verdammt!\n"
	.string "Du bist stärker als gedacht!$"

MtChimney_Text_TabithaPostBattle::
	.string "BOSS, beeil dich! Lass dir diesen\n"
	.string "Augenblick nicht nehmen!$"

MtChimney_Text_Grunt2Intro::
	.string "TEAM AQUA will dem Meer alles\n"
	.string "überlassen - wir von TEAM MAGMA\l"
	.string "schützen das Land!$"

MtChimney_Text_Grunt2Defeat::
	.string "Was?! So schnell geschlagen?!$"

MtChimney_Text_Grunt2PostBattle::
	.string "MARC sagt, der Vulkan ist unsere\n"
	.string "einzige Antwort auf diesen Ruf…$"

MtChimney_Text_Grunt1Intro::
	.string "Niemand stört MARC am Krater!\n"
	.string "Hier oben gehört alles TEAM MAGMA!$"

MtChimney_Text_Grunt1Defeat::
	.string "Mist… Ich konnte dich nicht stoppen…$"

MtChimney_Text_Grunt1PostBattle::
	.string "Wenn du wüsstest, was da unten im\n"
	.string "Meer erwacht, würdest du uns helfen!$"

MtChimney_Text_TeamAquaAlwaysMessingWithPlans::
	.string "Immer dieses TEAM AQUA… Sie begreifen\n"
	.string "nicht, welche Gefahr aus der Tiefe\l"
	.string "droht!$"

MtChimney_Text_MeteoritesPackAmazingPower::
	.string "Dieser METEORIT pulsiert im selben\n"
	.string "Takt wie die Beben im Berg!$"

MtChimney_Text_YouBetterNotMessWithUs::
	.string "Bleib zurück! Hier oben entscheidet\n"
	.string "sich das Schicksal des Landes!$"

MtChimney_Text_AquasNameSimilar::
	.string "TEAM MAGMA gegen TEAM AQUA - nur eine\n"
	.string "Seite kann HOENN retten!$"

MtChimney_Text_DouseThemInFire::
	.string "Haltet TEAM AQUA vom Krater fern!$"

MtChimney_Text_KeepMakingMoreLand::
	.string "Für das Land! Für TEAM MAGMA!$"

MtChimney_Text_ArchieGoStopTeamMagma::
	.string "ADRIAN: {PLAYER}! Endlich!\p"
	.string "MARC hat den Verstand verloren! Er\n"
	.string "jagt die Energie des METEORITEN direkt\l"
	.string "in den SCHLOTBERG, um dem Ruf etwas\l"
	.string "entgegenzusetzen!\p"
	.string "Wenn der Vulkan ausbricht, überlebt\n"
	.string "BAD LAVASTADT das nicht! Stopp ihn!$"

MtChimney_Text_ArchieIHaveMyHandsFull::
	.string "ADRIAN: Ich halte diese Rüpel hier\n"
	.string "in Schach - lauf vor zum Krater und\l"
	.string "halte MARC auf!$"

MtChimney_Text_ArchieThankYou::
	.string "ADRIAN: {PLAYER}! Du hast MARC\n"
	.string "tatsächlich gestoppt…\p"
	.string "Der Vulkan beruhigt sich wieder.\n"
	.string "Ohne dich hätte TEAM MAGMA hier oben\l"
	.string "eine Katastrophe ausgelöst.\p"
	.string "Sag mal… auf wessen Seite stehst du\n"
	.string "eigentlich wirklich?\p"
	.string "Vergiss nicht: Der Ruf aus der Tiefe\n"
	.string "ist noch immer da - und TEAM AQUA\l"
	.string "wird seine Quelle finden.\p"
	.string "Bis zum nächsten Mal, {PLAYER}. Dann\n"
	.string "sind wir wohl wieder Gegner.$"

MtChimney_Text_MagmaOutnumbersUs::
	.string "Verdammt, TEAM MAGMA sind zu viele!\n"
	.string "Wir kommen kaum zum Krater durch!$"

MtChimney_Text_LessHabitatForWaterPokemon::
	.string "Wenn MARC den Vulkan auslöst, gerät\n"
	.string "das ganze Gleichgewicht aus den Fugen!$"

MtChimney_Text_MagmasNameSimilar::
	.string "TEAM MAGMA und TEAM AQUA - wir wollen\n"
	.string "beide Antworten, aber ihre Methoden\l"
	.string "sind Wahnsinn!$"

MtChimney_Text_LavaCookiesJust200::
	.string "Frische LAVA-KEKSE vom SCHLOTBERG!\n"
	.string "Nur ¥200 - perfekt nach so viel\l"
	.string "Aufregung. Möchtest du einen?$"

MtChimney_Text_ThankYouDear::
	.string "Bitte schön! Lass ihn dir schmecken!$"

MtChimney_Text_YouveNotGotTheMoney::
	.string "Oh, dein Geld reicht leider nicht.\n"
	.string "Komm einfach später wieder vorbei!$"

MtChimney_Text_OhFineThen::
	.string "Kein Problem - vielleicht ein\n"
	.string "andermal!$"

MtChimney_Text_MeteoriteFittedOnMachine::
	.string "Der METEORIT steckt in der Maschine\n"
	.string "und brummt im selben Rhythmus wie der\l"
	.string "Ruf…$"

MtChimney_Text_RemoveTheMeteorite::
	.string "Der METEORIT vibriert noch schwach in\n"
	.string "der Halterung. Ihn herausnehmen?$"

MtChimney_Text_PlayerRemovedMeteorite::
	.string "{PLAYER} nimmt den METEORITEN sicher\n"
	.string "aus der Maschine. Das Summen stoppt!$"

MtChimney_Text_PlayerLeftMeteorite::
	.string "{PLAYER} lässt den METEORITEN vorerst\n"
	.string "in der Maschine zurück.$"

MtChimney_Text_MachineMakesNoResponse::
	.string "Die Maschine ist verstummt. Vom\n"
	.string "Krater steigt nur noch ruhiger Dampf.$"

MtChimney_Text_ShelbyIntro::
	.string "Ich war gerade in den heißen Quellen\n"
	.string "meine alten Knochen einweichen.\l"
	.string "Jetzt bin ich bereit, dich zu zerlegen!$"

MtChimney_Text_ShelbyDefeat::
	.string "Ach du grüne Neune!\n"
	.string "Du bist ja ein richtiges Biest!$"

MtChimney_Text_ShelbyPostBattle::
	.string "Na toll, verloren. Ich sollte mich wohl\n"
	.string "lieber wieder in die Wanne setzen.$"

MtChimney_Text_SawyerIntro::
	.string "Geiler Berg! Hier sind nur heiße\n"
	.string "Leute unterwegs!$"

MtChimney_Text_SawyerDefeat::
	.string "Uff, du bist ja brandgefährlich!$"

MtChimney_Text_SawyerPostBattle::
	.string "Ich geh jetzt erst mal mit den Mädels\n"
	.string "in BAD LAVASTADT baden!$"

MtChimney_Text_Bufoh::
	.string "FIFFYEN: Wuff! (Zisch ab!)$"

MtChimney_Text_Bushaa::
	.string "FIFFYEN: Grrrr! (Gleich beiß ich zu!)$"

MtChimney_Text_RouteSign::
	.string "SCHORNSTEINBERG\n"
	.string "Vorsicht: Heiß und staubig!$"

MtChimney_Text_ShelbyRegister::
	.string "SHELBY: Gar nicht mal so schlecht.\n"
	.string "Ich merk mir deine Visage im POKéNAV.$"

MtChimney_Text_ShelbyRematchIntro::
	.string "SHELBY: Ach, du schon wieder.\n"
	.string "Lust auf 'ne weitere Abreibung?$"

MtChimney_Text_ShelbyRematchDefeat::
	.string "SHELBY: Argh! Immer noch so giftig…$"

MtChimney_Text_ShelbyPostRematch::
	.string "SHELBY: Eines Tages schubs ich dich\n"
	.string "noch in den Krater!$"

MtChimney_Text_MelissaIntro::
	.string "MELISSA: Hier oben ist es heiß, aber\n"
	.string "meine Attacken sind noch heißer!$"

MtChimney_Text_MelissaDefeat::
	.string "MELISSA: Verdammt, abgekühlt…$"

MtChimney_Text_MelissaPostBattle::
	.string "MELISSA: Puh, ich brauch erst mal ein\n"
	.string "Eis. Geh mir aus der Sonne.$"

MtChimney_Text_SheilaIntro::
	.string "SHEILA: Du störst mich beim Schwitzen!$"

MtChimney_Text_SheilaDefeat::
	.string "SHEILA: Jetzt schwitz ich vor Wut!$"

MtChimney_Text_SheilaPostBattle::
	.string "SHEILA: Geh woanders nerven!$"

MtChimney_Text_ShirleyIntro::
	.string "SHIRLEY: Mein Feuer-Team fackelt nicht\n"
	.string "lange!$"

MtChimney_Text_ShirleyDefeat::
	.string "SHIRLEY: Nur noch Asche…$"

MtChimney_Text_ShirleyPostBattle::
	.string "SHIRLEY: Vielleicht sollte ich Wasser-\n"
	.string "POKéMON trainieren… ach ne, bäh!$"

MtChimney_Text_SawyerRegister::
	.string "SAWYER: Deine Taktik ist asozial.\n"
	.string "Das gefällt mir. POKéNAV!$"

MtChimney_Text_SawyerRematchIntro::
	.string "SAWYER: Na, bereit für die Revanche?$"

MtChimney_Text_SawyerRematchDefeat::
	.string "SAWYER: Wieder im Staub gelandet…$"

MtChimney_Text_SawyerPostRematch::
	.string "SAWYER: Du bist echt hartnäckig.\n"
	.string "Respekt, du Nervensäge.$"
