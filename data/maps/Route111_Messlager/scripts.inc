Route111_Messlager_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route111_Messlager_OnTransition
	.byte 0

Route111_Messlager_OnTransition:
	goto_if_set FLAG_DEFEATED_MESSLAGER, Route111_Messlager_HideDone
	goto_if_unset FLAG_BADGE03_GET, Route111_Messlager_HideEarly
	clearflag FLAG_HIDE_MESSLAGER_GRUNT
	clearflag FLAG_HIDE_MESSLAGER_ABSOL
	setvar VAR_MESSLAGER_STATE, 1
	end

Route111_Messlager_HideEarly:
	setflag FLAG_HIDE_MESSLAGER_GRUNT
	setflag FLAG_HIDE_MESSLAGER_ABSOL
	setvar VAR_MESSLAGER_STATE, 0
	end

Route111_Messlager_HideDone:
	setflag FLAG_HIDE_MESSLAGER_GRUNT
	setflag FLAG_HIDE_MESSLAGER_ABSOL
	setvar VAR_MESSLAGER_STATE, 2
	end

Route111_Messlager_EventScript_SceneTrigger::
	lockall
	goto Route111_Messlager_EventScript_Scene
	end

Route111_Messlager_EventScript_Grunt::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MESSLAGER, Route111_Messlager_EventScript_GruntPost
	goto Route111_Messlager_EventScript_Scene
	end

Route111_Messlager_EventScript_Absol::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MESSLAGER, Route111_Messlager_EventScript_AbsolGone
	msgbox Route111_Messlager_Text_AbsolStares, MSGBOX_DEFAULT
	release
	end

Route111_Messlager_EventScript_AbsolGone:
	release
	end

Route111_Messlager_EventScript_GruntPost:
	release
	end

Route111_Messlager_EventScript_Scene::
	applymovement LOCALID_MESSLAGER_GRUNT, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_HG_ENCOUNTER_ROCKET, FALSE
	msgbox Route111_Messlager_Text_GruntIntro, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_MESSLAGER_GRUNT
	trainerbattle_no_intro TRAINER_MESSLAGER_ROCKET, Route111_Messlager_Text_GruntDefeat
	msgbox Route111_Messlager_Text_GruntAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MESSLAGER_ABSOL, Common_Movement_ExclamationMark
	waitmovement 0
	delay 16
	applymovement LOCALID_MESSLAGER_ABSOL, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route111_Messlager_Text_AbsolColdLook, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MESSLAGER_ABSOL, Route111_Messlager_Movement_AbsolFlee
	waitmovement 0
	removeobject LOCALID_MESSLAGER_ABSOL
	setflag FLAG_HIDE_MESSLAGER_ABSOL
	msgbox Route111_Messlager_Text_GruntAbsolFled, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	applymovement LOCALID_MESSLAGER_GRUNT, Route111_Messlager_Movement_GruntLeave
	waitmovement 0
	removeobject LOCALID_MESSLAGER_GRUNT
	setflag FLAG_HIDE_MESSLAGER_GRUNT
	setflag FLAG_DEFEATED_MESSLAGER
	setvar VAR_MESSLAGER_STATE, 2
	releaseall
	end

Route111_Messlager_Movement_AbsolFlee:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	set_invisible
	step_end

Route111_Messlager_Movement_GruntLeave:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	set_invisible
	step_end

Route111_Messlager_EventScript_Sender::
	goto_if_unset FLAG_BADGE03_GET, Route111_Messlager_EventScript_SenderOff
	msgbox Route111_Messlager_Text_Sender, MSGBOX_SIGN
	end

Route111_Messlager_EventScript_SenderOff::
	msgbox Route111_Messlager_Text_SenderOff, MSGBOX_SIGN
	end

Route111_Messlager_EventScript_Truck::
	lockall
	msgbox Route111_Messlager_Text_Truck, MSGBOX_DEFAULT
	releaseall
	end

Route111_Messlager_EventScript_Crate::
	lockall
	msgbox Route111_Messlager_Text_Crate, MSGBOX_DEFAULT
	releaseall
	end

Route111_Messlager_Text_SenderOff:
	.string "Ein Funkgerät. Es ist ausgeschaltet.$"

Route111_Messlager_Text_Truck:
	.string "Ein Lieferwagen ohne Kennzeichen.\n"
	.string "Hinten liegen Kabel und Antennen.$"

Route111_Messlager_Text_Crate:
	.string "Eine Kiste mit einem roten “R”.\n"
	.string "Sie ist leer.$"

Route111_Messlager_Text_GruntIntro:
	.string "RÜPEL: He, du! Das hier ist ein\n"
	.string "Lager von Team ROCKET!\p"
	.string "Die Herzsperre haben wir hier schon\n"
	.string "getestet. Die Daten sind längst\l"
	.string "auf dem Weg nach ORRE.\p"
	.string "Du hast zu viel gesehen. Dann\n"
	.string "kämpf, wenn du so neugierig bist!$"

Route111_Messlager_Text_GruntDefeat:
	.string "Tch… Nur ein Rückschlag.$"

Route111_Messlager_Text_GruntAfter:
	.string "RÜPEL: Egal… Absol hat den Test\n"
	.string "nicht verkraftet. Schau es dir an,\l"
	.string "wenn du dich traust.$"

Route111_Messlager_Text_AbsolStares:
	.string "Absol starrt dich nur an.\n"
	.string "Etwas an diesem Blick ist falsch.$"

Route111_Messlager_Text_AbsolColdLook:
	.string "Absol starrt dich mit einem kalten\n"
	.string "Blick an…\p"
	.string "Es wirkt leer, als würde etwas in\n"
	.string "seinem Herzen fehlen.$"

Route111_Messlager_Text_GruntAbsolFled:
	.string "RÜPEL: Es ist abgehauen, Richtung\n"
	.string "Wüste. Ich verschwinde auch.\p"
	.string "ORRE wartet, und Team ROCKET gibt\n"
	.string "nicht auf.$"

Route111_Messlager_Text_Sender:
	.string "Ein Sender. Auf dem Display steht:\p"
	.string "“Empfänger: ORRE. Betreff:\n"
	.string "Herzsperre, Test 3 erfolgreich.”\p"
	.string "Die Sendung ist schon raus.$"
