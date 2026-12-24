@ Nyxthra: Arena Graphitport City (Arena 11) - Leiter Hagen Nietfeld (Werftmeister)
@ Raetsel-Logik in src/slateport_gym.c (VAR_SLATEGYM_STATE)

SlateportCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SlateportCity_Gym_OnLoad
	.byte 0

SlateportCity_Gym_OnLoad:
	callnative SlateGym_OnLoad
	end

@ ---------------------------------------------------------------- Weichenhebel
SlateportCity_Gym_EventScript_Lever0::
	setvar VAR_0x8004, 0
	goto SlateportCity_Gym_EventScript_Lever
SlateportCity_Gym_EventScript_Lever1::
	setvar VAR_0x8004, 1
	goto SlateportCity_Gym_EventScript_Lever
SlateportCity_Gym_EventScript_Lever2::
	setvar VAR_0x8004, 2
	goto SlateportCity_Gym_EventScript_Lever

SlateportCity_Gym_EventScript_Lever::
	lockall
	playse SE_SWITCH
	callnative SlateGym_ToggleLever
	waitse
	playse SE_CLICK
	waitse
	releaseall
	end

@ ---------------------------------------------------------------- Magnetschalter
SlateportCity_Gym_EventScript_Magnet0::
	setvar VAR_0x8004, 0
	goto SlateportCity_Gym_EventScript_Magnet
SlateportCity_Gym_EventScript_Magnet1::
	setvar VAR_0x8004, 1
	goto SlateportCity_Gym_EventScript_Magnet
SlateportCity_Gym_EventScript_Magnet2::
	setvar VAR_0x8004, 2
	goto SlateportCity_Gym_EventScript_Magnet
SlateportCity_Gym_EventScript_Magnet3::
	setvar VAR_0x8004, 3
	goto SlateportCity_Gym_EventScript_Magnet

SlateportCity_Gym_EventScript_Magnet::
	lockall
	callnative SlateGym_StartMagnet
	goto_if_eq VAR_RESULT, 0, SlateportCity_Gym_EventScript_MagnetIdle
	playse SE_SWITCH
	waitse
	playse SE_M_STRENGTH
SlateportCity_Gym_EventScript_MagnetLoop:
	delay 9
	callnative SlateGym_StepMagnet
	goto_if_eq VAR_RESULT, 1, SlateportCity_Gym_EventScript_MagnetLoop
	playse SE_UNLOCK
	waitse
	releaseall
	end

SlateportCity_Gym_EventScript_MagnetIdle::
	playse SE_FAILURE
	goto_if_eq VAR_0x8004, 3, SlateportCity_Gym_EventScript_CraneAtEnd
	msgbox SlateportCity_Gym_Text_MagnetBlocked, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_Gym_EventScript_CraneAtEnd::
	msgbox SlateportCity_Gym_Text_CraneAtEnd, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Deko / Infos
SlateportCity_Gym_EventScript_Molten::
	msgbox SlateportCity_Gym_Text_Molten, MSGBOX_SIGN
	end

SlateportCity_Gym_EventScript_Ladle::
	msgbox SlateportCity_Gym_Text_Ladle, MSGBOX_SIGN
	end

SlateportCity_Gym_EventScript_Statue::
	lockall
	goto_if_set FLAG_BADGE11_GET, SlateportCity_Gym_EventScript_StatueCertified
	msgbox SlateportCity_Gym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_Gym_EventScript_StatueCertified::
	msgbox SlateportCity_Gym_Text_StatueCertified, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE11_GET, SlateportCity_Gym_EventScript_GymGuidePostVictory
	msgbox SlateportCity_Gym_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

SlateportCity_Gym_EventScript_GymGuidePostVictory::
	msgbox SlateportCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- Trainer
SlateportCity_Gym_EventScript_Jonas::
	trainerbattle_single TRAINER_NYX_SLATEGYM_1, SlateportCity_Gym_Text_JonasIntro, SlateportCity_Gym_Text_JonasDefeat
	msgbox SlateportCity_Gym_Text_JonasPost, MSGBOX_AUTOCLOSE
	end

SlateportCity_Gym_EventScript_Kurt::
	trainerbattle_single TRAINER_NYX_SLATEGYM_2, SlateportCity_Gym_Text_KurtIntro, SlateportCity_Gym_Text_KurtDefeat
	msgbox SlateportCity_Gym_Text_KurtPost, MSGBOX_AUTOCLOSE
	end

SlateportCity_Gym_EventScript_Mareike::
	trainerbattle_single TRAINER_NYX_SLATEGYM_3, SlateportCity_Gym_Text_MareikeIntro, SlateportCity_Gym_Text_MareikeDefeat
	msgbox SlateportCity_Gym_Text_MareikePost, MSGBOX_AUTOCLOSE
	end

SlateportCity_Gym_EventScript_Ferdinand::
	trainerbattle_single TRAINER_NYX_SLATEGYM_4, SlateportCity_Gym_Text_FerdinandIntro, SlateportCity_Gym_Text_FerdinandDefeat
	msgbox SlateportCity_Gym_Text_FerdinandPost, MSGBOX_AUTOCLOSE
	end

@ ---------------------------------------------------------------- Hagen
SlateportCity_Gym_EventScript_Hagen::
	trainerbattle_single TRAINER_NYX_HAGEN, SlateportCity_Gym_Text_HagenIntro, SlateportCity_Gym_Text_HagenDefeat, SlateportCity_Gym_EventScript_HagenDefeated, NO_MUSIC
	goto_if_unset FLAG_SLATEGYM_GOT_TM, SlateportCity_Gym_EventScript_GiveIronTail2
	msgbox SlateportCity_Gym_Text_HagenRematch, MSGBOX_DEFAULT
	release
	end

SlateportCity_Gym_EventScript_HagenDefeated::
	message SlateportCity_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox SlateportCity_Gym_Text_ExplainBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE11_GET
	call SlateportCity_Gym_EventScript_GiveIronTail
	msgbox SlateportCity_Gym_Text_HagenPostBattle, MSGBOX_DEFAULT
	release
	end

SlateportCity_Gym_EventScript_GiveIronTail::
	giveitem ITEM_TM23
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox SlateportCity_Gym_Text_ExplainIronTail, MSGBOX_DEFAULT
	setflag FLAG_SLATEGYM_GOT_TM
	return

SlateportCity_Gym_EventScript_GiveIronTail2::
	giveitem ITEM_TM23
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SlateportCity_Gym_Text_ExplainIronTail, MSGBOX_DEFAULT
	setflag FLAG_SLATEGYM_GOT_TM
	release
	end

@ ================================================================ Texte
SlateportCity_Gym_Text_MagnetBlocked:
	.string "Der Magnet brummt kurz auf, aber\n"
	.string "der Container rührt sich nicht.\p"
	.string "Steht da etwa jemand auf der\n"
	.string "Schiene?$"

SlateportCity_Gym_Text_CraneAtEnd:
	.string "Der Magnetkran brummt, aber die\n"
	.string "Stahlbrücke steht schon am Ende\l"
	.string "der Schiene.\p"
	.string "Vielleicht muss die Kranweiche erst\n"
	.string "in die andere Richtung zeigen…$"

SlateportCity_Gym_Text_Molten:
	.string "Eine Rinne voller flüssigem Stahl!\p"
	.string "Die Hitze ist kaum auszuhalten.\n"
	.string "Hier kommt niemand zu Fuß hinüber.$"

SlateportCity_Gym_Text_Ladle:
	.string "Eine riesige Gießpfanne. Darin\n"
	.string "glüht frisch geschmolzener Stahl.$"

SlateportCity_Gym_Text_Statue:
	.string "Pokémon-Arena Graphitport City\p"
	.string "Leiter: Hagen Nietfeld\n"
	.string "Der Werftmeister mit Nerven aus Stahl!$"

SlateportCity_Gym_Text_StatueCertified:
	.string "Pokémon-Arena Graphitport City\p"
	.string "Hagen Nietfeld - Bezwinger:\n"
	.string "{PLAYER}$"

SlateportCity_Gym_Text_GymGuide:
	.string "Hey, Champ in spe! Willkommen in der\n"
	.string "Werft-Arena von Graphitport City!\p"
	.string "Hagen Nietfeld ist Werftmeister und\n"
	.string "setzt auf Stahl-Pokémon.\p"
	.string "Feuer-, Kampf- und Boden-Attacken\n"
	.string "bringen hier richtig Hitze rein!\p"
	.string "Zum Weg: Die Förderbänder nehmen\n"
	.string "dich mit, ob du willst oder nicht.\p"
	.string "Mit den Weichenhebeln stellst du die\n"
	.string "Drehscheiben auf den Bändern um.\p"
	.string "Die Magnetschalter ziehen Stahl-\n"
	.string "container über die Schienen und\l"
	.string "öffnen so die Schleusen.\p"
	.string "Die Stahlbrücke zu Hagen fährt der\n"
	.string "Magnetkran. Die Kranweiche dafür\l"
	.string "steht aber ganz woanders!\p"
	.string "Und keine Sorge: Jeder Schalter lässt\n"
	.string "sich wieder zurückstellen. Viel Glück!$"

SlateportCity_Gym_Text_GymGuidePostVictory:
	.string "Unglaublich! Du hast den Werftmeister\n"
	.string "persönlich geschlagen!\p"
	.string "Der Werft-Orden glänzt wie frisch\n"
	.string "poliert. Wirf mal einen Blick auf\l"
	.string "deinen Trainerpass!$"

SlateportCity_Gym_Text_JonasIntro:
	.string "Halt! Bevor du an den Magneten\n"
	.string "gehst, musst du an mir vorbei!$"

SlateportCity_Gym_Text_JonasDefeat:
	.string "Da ist mir glatt die Gießpfanne\n"
	.string "aus der Hand gefallen…$"

SlateportCity_Gym_Text_JonasPost:
	.string "Der Magnet zieht den Container in die\n"
	.string "Parkbucht. Probier es ruhig aus!$"

SlateportCity_Gym_Text_KurtIntro:
	.string "Vorsicht, Funkenflug! Ich bin\n"
	.string "Schweißer, und meine Pokémon\l"
	.string "glühen heißer als jeder Lichtbogen!$"

SlateportCity_Gym_Text_KurtDefeat:
	.string "Meine Schweißnaht ist gerissen…\n"
	.string "Du hast sauberer geschweißt!$"

SlateportCity_Gym_Text_KurtPost:
	.string "Eine Schweißnaht hält nur, wenn\n"
	.string "man sie sauber zieht. Genauso musst\l"
	.string "du deinen Weg hier planen.\p"
	.string "Die Drehscheibe am Hubband schickt\n"
	.string "dich nach Norden, wenn du den Hebel\l"
	.string "umlegst.\p"
	.string "Und ein Container mitten auf dem Band\n"
	.string "ist wie eine Bremse!$"

SlateportCity_Gym_Text_MareikeIntro:
	.string "Bis hierher hast du es geschafft?\n"
	.string "Dann gieße ich dir jetzt ein!$"

SlateportCity_Gym_Text_MareikeDefeat:
	.string "Ausgekühlt… Mein Stahl war\n"
	.string "wohl noch nicht hart genug.$"

SlateportCity_Gym_Text_MareikePost:
	.string "Der Magnet hier an der Wand holt den\n"
	.string "Container vom Ausgang weg.$"

SlateportCity_Gym_Text_FerdinandIntro:
	.string "Über die Schmelzrinne bist du also\n"
	.string "gekommen. Respekt!\p"
	.string "Aber Hagen bekommst du nur zu sehen,\n"
	.string "wenn du die Glut meines Schmelzofens\l"
	.string "überstehst!$"

SlateportCity_Gym_Text_FerdinandDefeat:
	.string "Ausgeglüht wie Schlacke aus\n"
	.string "dem Schmelzofen… Stark!$"

SlateportCity_Gym_Text_FerdinandPost:
	.string "Hagen redet nicht viel. Aber wenn er\n"
	.string "dich lobt, dann meint er es auch so.$"

SlateportCity_Gym_Text_HagenIntro:
	.string "…Du bist also {PLAYER}.\p"
	.string "Ich bin Hagen Nietfeld, Werftmeister\n"
	.string "der Brigg-Werft und Leiter dieser\l"
	.string "Arena.\p"
	.string "Seit dreißig Jahren baue ich Schiffe.\n"
	.string "Eine Schweißnaht prüft man nicht mit\l"
	.string "Worten, sondern unter Last.\p"
	.string "Genauso prüfe ich Herausforderer.\p"
	.string "Zeig mir, ob du hältst, wenn der\n"
	.string "Druck steigt!$"

SlateportCity_Gym_Text_HagenDefeat:
	.string "…Gute Arbeit.\p"
	.string "Keine Risse, keine Schwachstellen.\n"
	.string "Du hast unter Last gehalten.\p"
	.string "Diesen Orden hast du dir verdient.$"

SlateportCity_Gym_Text_ReceivedBadge:
	.string "{PLAYER} erhält von Hagen den\n"
	.string "Werft-Orden!$"

SlateportCity_Gym_Text_ExplainBadge:
	.string "Der Werft-Orden ist aus dem gleichen\n"
	.string "Stahl geschmiedet wie unsere Schiffe.\p"
	.string "Er zeigt, dass du auch unter Druck\n"
	.string "standhältst.\p"
	.string "Nimm auch das hier mit.$"

SlateportCity_Gym_Text_ExplainIronTail:
	.string "Das ist Eisenschweif.\p"
	.string "Ein Schlag mit einem stahlharten\n"
	.string "Schweif, der manchmal sogar die\l"
	.string "Verteidigung des Gegners senkt.\p"
	.string "Gut geschmiedet, trifft er hart.$"

SlateportCity_Gym_Text_HagenPostBattle:
	.string "Ein Schiff ist nur so stark wie seine\n"
	.string "schwächste Naht.\p"
	.string "Dein Team hat keine. Achte darauf,\n"
	.string "dass das so bleibt, {PLAYER}.$"

SlateportCity_Gym_Text_HagenRematch:
	.string "…Schön, dich zu sehen, {PLAYER}.\p"
	.string "Draußen auf der Werft wird gerade ein\n"
	.string "neues Schiff vom Stapel gelassen.\p"
	.string "Meine Pokémon und ich arbeiten jeden\n"
	.string "Tag daran, noch härter zu werden.$"
