AquaHideout_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B2F_OnTransition
	.byte 0

AquaHideout_B2F_OnTransition:
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_PreventMattNoticing
	end

AquaHideout_B2F_EventScript_PreventMattNoticing::
	setvar VAR_TEMP_1, 1
	return

AquaHideout_B2F_EventScript_MattNoticePlayer::
	lockall
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	playse SE_PIN
	applymovement VAR_0x8008, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_TEMP_1, 1
	releaseall
	end

AquaHideout_B2F_EventScript_Matt::
	trainerbattle_single TRAINER_MATT, AquaHideout_B2F_Text_MattIntro, AquaHideout_B2F_Text_MattDefeat, AquaHideout_B2F_EventScript_SubmarineEscape
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_SubmarineEscape::
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_MATT
	setvar VAR_0x8009, LOCALID_AQUA_HIDEOUT_SUBMARINE
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_OurBossGotThroughHisPreparations, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8008, Common_Movement_WalkInPlaceFasterLeft
	applymovement VAR_0x8009, AquaHideout_B2F_Movement_SumbarineDepartLeft
	waitmovement 0
	removeobject VAR_0x8009
	delay 20
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_B2F_Text_MattPostBattle, MSGBOX_DEFAULT
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	setflag FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS
	release
	end

AquaHideout_B2F_Movement_SumbarineDepartLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ Unused
AquaHideout_B2F_Movement_SumbarineDepartRight:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AquaHideout_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_4, AquaHideout_B2F_Text_Grunt4Intro, AquaHideout_B2F_Text_Grunt4Defeat, AquaHideout_B2F_EventScript_Grunt4Defeated
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt4Defeated::
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_6, AquaHideout_B2F_Text_Grunt6Intro, AquaHideout_B2F_Text_Grunt6Defeat
	msgbox AquaHideout_B2F_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_8, AquaHideout_B2F_Text_Grunt8Intro, AquaHideout_B2F_Text_Grunt8Defeat
	msgbox AquaHideout_B2F_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_Text_MattIntro::
	.string "WOLFGANG: Hehehe… Bis ganz nach unten\n"
	.string "durchgekämpft? Wir haben dich wohl\l"
	.string "unterschätzt!\p"
	.string "Aber hier ist Endstation! Ich halte\n"
	.string "dich auf - und schlage dich direkt\l"
	.string "zurück!$"

AquaHideout_B2F_Text_MattDefeat::
	.string "WOLFGANG: Hehehe… Was für eine Wucht!$"

AquaHideout_B2F_Text_OurBossGotThroughHisPreparations::
	.string "WOLFGANG: Hehehe! Zu spät!\p"
	.string "Während wir gekämpft haben, hat ADRIAN\n"
	.string "das Tauchboot klargemacht!$"

AquaHideout_B2F_Text_MattPostBattle::
	.string "WOLFGANG: ADRIAN taucht bereits hinab\n"
	.string "zur TIEFSEEHÖHLE, dorthin, wo der Ruf\l"
	.string "am lautesten schlägt!\p"
	.string "Wenn du ihn aufhalten willst, such die\n"
	.string "gesamte See vor SEEGRASULB ab - aber\l"
	.string "ohne Tauchgang findest du nichts!$"

AquaHideout_B2F_Text_Grunt4Intro::
	.string "Endlich! Ich habe hier unten gewartet,\n"
	.string "um Eindringlinge abzufangen!$"

AquaHideout_B2F_Text_Grunt4Defeat::
	.string "So lange gewartet - und so schnell\n"
	.string "geschlagen…$"

AquaHideout_B2F_Text_Grunt4PostBattle::
	.string "ADRIAN… hoffentlich hat die Zeit\n"
	.string "gereicht!$"

AquaHideout_B2F_Text_Grunt6Intro::
	.string "Unsere Teleporter-Felder sollen jeden\n"
	.string "Eindringling im Kreis schicken - und\l"
	.string "hier fange ich dich ab!$"

AquaHideout_B2F_Text_Grunt6Defeat::
	.string "Du lässt dich davon gar nicht aus der\n"
	.string "Ruhe bringen?!$"

AquaHideout_B2F_Text_Grunt6PostBattle::
	.string "Mist… jetzt weiß ich selbst nicht\n"
	.string "mehr, hinter welchem Teleporter der\l"
	.string "MEISTERBALL liegt…$"

AquaHideout_B2F_Text_Grunt8Intro::
	.string "Seit ich bei TEAM AQUA bin, musste ich\n"
	.string "jedes einzelne Teleporter-Feld lernen!$"

AquaHideout_B2F_Text_Grunt8Defeat::
	.string "Ich war im Kopf noch bei den Feldern…$"

AquaHideout_B2F_Text_Grunt8PostBattle::
	.string "Nach dieser Niederlage sollte ich wohl\n"
	.string "lieber wieder Kämpfen trainieren…$"
