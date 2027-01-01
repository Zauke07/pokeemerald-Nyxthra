MagmaHideout_4F_MapScripts::
	.byte 0

MagmaHideout_4F_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MagmaHideout_4F_Text_MaxieAwakenGroudon, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_RESULT, 1
	playse SE_M_DETECT
	dofieldeffectsparkle 18, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	setvar VAR_RESULT, 1
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 150
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON_SLEEPING
	addobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	waitstate
	delay 60
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonApproach
	waitmovement 0
	special FadeOutOrbEffect
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonExit
	waitmovement 0
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	delay 4
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, MagmaHideout_4F_Movement_MaxieLookAround
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieGroudonWhatsWrong, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieOhItWasYou, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MAXIE_MAGMA_HIDEOUT, MagmaHideout_4F_Text_MaxieDefeat
	msgbox MagmaHideout_4F_Text_MaxieImGoingAfterGroudon, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY
	setvar VAR_SLATEPORT_CITY_STATE, 1
	setflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	setvar VAR_SLATEPORT_HARBOR_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_4F_MAXIE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_1
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_2
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_3
	removeobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MagmaHideout_4F_Movement_GroudonApproach:
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	step_end

MagmaHideout_4F_Movement_GroudonExit:
	slide_up
	slide_up
	step_end

MagmaHideout_4F_Movement_MaxieLookAround:
	face_left
	delay_16
	face_right
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	face_up
	delay_16
	delay_16
	step_end

MagmaHideout_4F_EventScript_Grunt11::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_11, MagmaHideout_4F_Text_Grunt11Intro, MagmaHideout_4F_Text_Grunt11Defeat
	msgbox MagmaHideout_4F_Text_Grunt11PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt12::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_12, MagmaHideout_4F_Text_Grunt12Intro, MagmaHideout_4F_Text_Grunt12Defeat
	msgbox MagmaHideout_4F_Text_Grunt12PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt13::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_13, MagmaHideout_4F_Text_Grunt13Intro, MagmaHideout_4F_Text_Grunt13Defeat
	msgbox MagmaHideout_4F_Text_Grunt13PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MAGMA_HIDEOUT, MagmaHideout_4F_Text_TabithaIntro, MagmaHideout_4F_Text_TabithaDefeat
	msgbox MagmaHideout_4F_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_Text_Grunt11Intro:
	.string "Ich will GROUDON auch endlich sehen,\n"
	.string "aber niemand lässt mich näher heran…\p"
	.string "Moment - ich hätte den Namen gar\n"
	.string "nicht verraten dürfen!$"

MagmaHideout_4F_Text_Grunt11Defeat:
	.string "Mist… ich war viel zu nervös…$"

MagmaHideout_4F_Text_Grunt11PostBattle:
	.string "Da tief in der Lava spürt man die\n"
	.string "Hitze bis in die Knochen…$"

MagmaHideout_4F_Text_Grunt12Intro:
	.string "Fuhahaha! Gleich ist es so weit!\n"
	.string "MARC bringt den Ruf endlich zum\l"
	.string "Schweigen!$"

MagmaHideout_4F_Text_Grunt12Defeat:
	.string "Grrr… So weit gekommen und dann das?!$"

MagmaHideout_4F_Text_Grunt12PostBattle:
	.string "MARC, Sir! Ein Eindringling ist auf\n"
	.string "dem Weg zur Kammer!$"

MagmaHideout_4F_Text_Grunt13Intro:
	.string "Halt! An mir kommst du nicht vorbei!$"

MagmaHideout_4F_Text_Grunt13Defeat:
	.string "Unmöglich… du bist viel zu stark!$"

MagmaHideout_4F_Text_Grunt13PostBattle:
	.string "Selbst wenn du mich schlägst - MARC\n"
	.string "ist längst bei GROUDON…$"

MagmaHideout_4F_Text_TabithaIntro:
	.string "KALLE: Hehehe… Du bist also durch das\n"
	.string "ganze Versteck bis hierher gekommen!\p"
	.string "Tief dort vorn ruht GROUDON - und\n"
	.string "MARC steht bereits mit der BLAUEN\l"
	.string "KUGEL vor ihm!\p"
	.string "Keine Sekunde länger halte ich mich\n"
	.string "zurück - du kommst hier nicht durch!$"

MagmaHideout_4F_Text_TabithaDefeat:
	.string "KALLE: Schon wieder geschlagen…\n"
	.string "aber es ist ohnehin zu spät!$"

MagmaHideout_4F_Text_TabithaPostBattle:
	.string "KALLE: Hörst du das Beben?! MARC hat\n"
	.string "GROUDON bereits geweckt…$"

MagmaHideout_4F_Text_MaxieAwakenGroudon:
	.string "MARC: GROUDON…\p"
	.string "Jahrhunderte lang hat dich nichts aus\n"
	.string "deinem Schlaf im Magma gerissen…\p"
	.string "Doch der Ruf über HOENN wird immer\n"
	.string "stärker - und ich habe die BLAUE KUGEL\l"
	.string "vom PYROBERG gebracht, um dich zu\l"
	.string "wecken und zu lenken!\p"
	.string "Erwache, GROUDON - zeig mir deine\n"
	.string "uralte Macht!$"

MagmaHideout_4F_Text_MaxieGroudonWhatsWrong:
	.string "MARC: GROUDON! Was geschieht hier?!\p"
	.string "Reagiert die BLAUE KUGEL nicht auf\n"
	.string "meinen Befehl?!\p"
	.string "GROUDON! Wohin brichst du aus?!$"

MagmaHideout_4F_Text_MaxieOhItWasYou:
	.string "MARC: Du schon wieder, {PLAYER}…\p"
	.string "Erst der SCHLOTBERG, und jetzt drängst\n"
	.string "du bis ins Herz unseres Verstecks vor!\p"
	.string "Für dieses Chaos wirst du mir jetzt\n"
	.string "Rede und Antwort stehen!$"

MagmaHideout_4F_Text_MaxieDefeat:
	.string "Unfassbar… Selbst in diesem Moment\n"
	.string "wankst du keinen Schritt…$"

MagmaHideout_4F_Text_MaxieImGoingAfterGroudon:
	.string "MARC: Es gibt nur eine Erklärung,\n"
	.string "warum GROUDON sich mir entzogen hat…\p"
	.string "Die BLAUE KUGEL war nicht dafür\n"
	.string "bestimmt, GROUDON zu bändigen… und\l"
	.string "der Ruf hat es völlig aus dem Takt\l"
	.string "gebracht.\p"
	.string "Ohne GROUDON hält mich nichts mehr in\n"
	.string "diesem Vulkan. Ich folge seiner Spur!$"
