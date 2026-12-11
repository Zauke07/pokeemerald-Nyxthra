@ Nyxthra: Arena Firnstadt (Arena 16) - Leiterin Lenka Reif
@ Raetsel-Logik in src/firn_gym.c (Flags FLAG_FIRNGYM_*, VAR_FIRNGYM_PRISMS)

Firnstadt_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Firnstadt_Gym_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Firnstadt_Gym_OnTransition
	.byte 0

Firnstadt_Gym_OnLoad:
	callnative FirnGym_OnLoad
	end

Firnstadt_Gym_OnTransition:
	call_if_set FLAG_FIRNGYM_PLATE1, Firnstadt_Gym_EventScript_Plate1Done
	call_if_set FLAG_FIRNGYM_PLATE2, Firnstadt_Gym_EventScript_Plate2Done
	call_if_set FLAG_FIRNGYM_PLATE3, Firnstadt_Gym_EventScript_Plate3Done
	end

Firnstadt_Gym_EventScript_Plate1Done::
	setvar VAR_TEMP_1, 1
	return

Firnstadt_Gym_EventScript_Plate2Done::
	setvar VAR_TEMP_2, 1
	return

Firnstadt_Gym_EventScript_Plate3Done::
	setvar VAR_TEMP_4, 1
	return

@ ---------------------------------------------------------------- Waermeplatten
Firnstadt_Gym_EventScript_Plate1::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_FIRNGYM_PLATE1, Firnstadt_Gym_EventScript_ReleaseAll
	setflag FLAG_FIRNGYM_PLATE1
	playse SE_M_HEAT_WAVE
	setvar VAR_0x8004, 1
	callnative FirnGym_MeltEffect
	delay 40
	playse SE_ICE_BREAK
	callnative FirnGym_Update
	delay 30
	msgbox Firnstadt_Gym_Text_Plate1, MSGBOX_DEFAULT
	releaseall
	end

Firnstadt_Gym_EventScript_Plate2::
	lockall
	setvar VAR_TEMP_2, 1
	goto_if_set FLAG_FIRNGYM_PLATE2, Firnstadt_Gym_EventScript_ReleaseAll
	setflag FLAG_FIRNGYM_PLATE2
	playse SE_M_HEAT_WAVE
	setvar VAR_0x8004, 2
	callnative FirnGym_MeltEffect
	delay 40
	playse SE_ICE_CRACK
	callnative FirnGym_Update
	delay 30
	msgbox Firnstadt_Gym_Text_Plate2, MSGBOX_DEFAULT
	goto Firnstadt_Gym_EventScript_CheckGateResult

Firnstadt_Gym_EventScript_Plate3::
	lockall
	setvar VAR_TEMP_4, 1
	goto_if_set FLAG_FIRNGYM_PLATE3, Firnstadt_Gym_EventScript_ReleaseAll
	setflag FLAG_FIRNGYM_PLATE3
	playse SE_M_HEAT_WAVE
	setvar VAR_0x8004, 3
	callnative FirnGym_MeltEffect
	delay 40
	playse SE_ICE_CRACK
	callnative FirnGym_Update
	copyvar VAR_0x8005, VAR_RESULT
	delay 30
	msgbox Firnstadt_Gym_Text_Plate3, MSGBOX_DEFAULT
	copyvar VAR_RESULT, VAR_0x8005
	goto Firnstadt_Gym_EventScript_CheckGateResult

Firnstadt_Gym_EventScript_ReleaseAll::
	releaseall
	end

@ ---------------------------------------------------------------- Prismen
Firnstadt_Gym_EventScript_Prism0::
	setvar VAR_0x8004, 0
	goto Firnstadt_Gym_EventScript_Prism
Firnstadt_Gym_EventScript_Prism1::
	setvar VAR_0x8004, 1
	goto Firnstadt_Gym_EventScript_Prism
Firnstadt_Gym_EventScript_Prism2::
	setvar VAR_0x8004, 2
	goto Firnstadt_Gym_EventScript_Prism
Firnstadt_Gym_EventScript_Prism3::
	setvar VAR_0x8004, 3
	goto Firnstadt_Gym_EventScript_Prism
Firnstadt_Gym_EventScript_Prism4::
	setvar VAR_0x8004, 4
	goto Firnstadt_Gym_EventScript_Prism
Firnstadt_Gym_EventScript_Prism5::
	setvar VAR_0x8004, 5
	goto Firnstadt_Gym_EventScript_Prism
Firnstadt_Gym_EventScript_Prism6::
	setvar VAR_0x8004, 6
	goto Firnstadt_Gym_EventScript_Prism
Firnstadt_Gym_EventScript_Prism7::
	setvar VAR_0x8004, 7
	goto Firnstadt_Gym_EventScript_Prism

Firnstadt_Gym_EventScript_Prism::
	lockall
	callnative FirnGym_RotatePrism
	goto_if_eq VAR_RESULT, 0, Firnstadt_Gym_EventScript_PrismFrozen
	playse SE_M_REFLECT
	callnative FirnGym_Update
	goto Firnstadt_Gym_EventScript_CheckGateResult

Firnstadt_Gym_EventScript_CheckGateResult::
	goto_if_eq VAR_RESULT, 0, Firnstadt_Gym_EventScript_ReleaseAll
	waitse
	playse SE_ICE_BREAK
	delay 40
	callnative FirnGym_Update
	msgbox Firnstadt_Gym_Text_GateMelted, MSGBOX_DEFAULT
	releaseall
	end

Firnstadt_Gym_EventScript_PrismFrozen::
	msgbox Firnstadt_Gym_Text_PrismFrozen, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Deko / Infos
Firnstadt_Gym_EventScript_Focus::
	msgbox Firnstadt_Gym_Text_Focus, MSGBOX_SIGN
	end

Firnstadt_Gym_EventScript_LampRight::
	goto_if_unset FLAG_FIRNGYM_PLATE3, Firnstadt_Gym_EventScript_LampFrozen
Firnstadt_Gym_EventScript_Lamp::
	msgbox Firnstadt_Gym_Text_Lamp, MSGBOX_SIGN
	end

Firnstadt_Gym_EventScript_LampFrozen::
	msgbox Firnstadt_Gym_Text_LampFrozen, MSGBOX_SIGN
	end

Firnstadt_Gym_EventScript_Gate::
	msgbox Firnstadt_Gym_Text_Gate, MSGBOX_SIGN
	end

Firnstadt_Gym_EventScript_Barrier::
	msgbox Firnstadt_Gym_Text_Barrier, MSGBOX_SIGN
	end

Firnstadt_Gym_EventScript_Statue::
	lockall
	goto_if_set FLAG_BADGE16_GET, Firnstadt_Gym_EventScript_StatueCertified
	msgbox Firnstadt_Gym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

Firnstadt_Gym_EventScript_StatueCertified::
	msgbox Firnstadt_Gym_Text_StatueCertified, MSGBOX_DEFAULT
	releaseall
	end

Firnstadt_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE16_GET, Firnstadt_Gym_EventScript_GymGuidePostVictory
	msgbox Firnstadt_Gym_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

Firnstadt_Gym_EventScript_GymGuidePostVictory::
	msgbox Firnstadt_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- Trainer
Firnstadt_Gym_EventScript_Ella::
	trainerbattle_single TRAINER_NYX_FIRNGYM_1, Firnstadt_Gym_Text_EllaIntro, Firnstadt_Gym_Text_EllaDefeat
	msgbox Firnstadt_Gym_Text_EllaPost, MSGBOX_AUTOCLOSE
	end

Firnstadt_Gym_EventScript_Timo::
	trainerbattle_single TRAINER_NYX_FIRNGYM_2, Firnstadt_Gym_Text_TimoIntro, Firnstadt_Gym_Text_TimoDefeat
	msgbox Firnstadt_Gym_Text_TimoPost, MSGBOX_AUTOCLOSE
	end

Firnstadt_Gym_EventScript_Greta::
	trainerbattle_single TRAINER_NYX_FIRNGYM_3, Firnstadt_Gym_Text_GretaIntro, Firnstadt_Gym_Text_GretaDefeat
	msgbox Firnstadt_Gym_Text_GretaPost, MSGBOX_AUTOCLOSE
	end

Firnstadt_Gym_EventScript_Sven::
	trainerbattle_single TRAINER_NYX_FIRNGYM_4, Firnstadt_Gym_Text_SvenIntro, Firnstadt_Gym_Text_SvenDefeat
	msgbox Firnstadt_Gym_Text_SvenPost, MSGBOX_AUTOCLOSE
	end

@ ---------------------------------------------------------------- Lenka
Firnstadt_Gym_EventScript_Lenka::
	trainerbattle_single TRAINER_NYX_LENKA, Firnstadt_Gym_Text_LenkaIntro, Firnstadt_Gym_Text_LenkaDefeat, Firnstadt_Gym_EventScript_LenkaDefeated, NO_MUSIC
	goto_if_unset FLAG_FIRNGYM_GOT_TM, Firnstadt_Gym_EventScript_GiveIceBeam2
	msgbox Firnstadt_Gym_Text_LenkaRematch, MSGBOX_DEFAULT
	release
	end

Firnstadt_Gym_EventScript_LenkaDefeated::
	message Firnstadt_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox Firnstadt_Gym_Text_ExplainBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE16_GET
	call Firnstadt_Gym_EventScript_GiveIceBeam
	msgbox Firnstadt_Gym_Text_LenkaPostBattle, MSGBOX_DEFAULT
	release
	end

Firnstadt_Gym_EventScript_GiveIceBeam::
	giveitem ITEM_TM_ICE_BEAM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox Firnstadt_Gym_Text_ExplainIceBeam, MSGBOX_DEFAULT
	setflag FLAG_FIRNGYM_GOT_TM
	return

Firnstadt_Gym_EventScript_GiveIceBeam2::
	giveitem ITEM_TM_ICE_BEAM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Firnstadt_Gym_Text_ExplainIceBeam, MSGBOX_DEFAULT
	setflag FLAG_FIRNGYM_GOT_TM
	release
	end

@ ================================================================ Texte
Firnstadt_Gym_Text_Plate1:
	.string "Die Wärmeplatte glüht auf!\p"
	.string "Heißer Dampf zischt empor und die\n"
	.string "Eisbarriere schmilzt dahin!$"

Firnstadt_Gym_Text_Plate2:
	.string "Die Wärmeplatte glüht auf!\p"
	.string "Warmer Dampf strömt durch den Boden.\n"
	.string "Das vereiste Prisma taut auf!$"

Firnstadt_Gym_Text_Plate3:
	.string "Die Wärmeplatte glüht auf!\p"
	.string "Das Eis um die zweite Lichtquelle\n"
	.string "schmilzt. Sie strahlt jetzt hell!$"

Firnstadt_Gym_Text_GateMelted:
	.string "Das Licht trifft auf das Eistor…\p"
	.string "Es wird warm, zischt - und schmilzt!\n"
	.string "Der Weg ist frei!$"

Firnstadt_Gym_Text_PrismFrozen:
	.string "Das Kristall-Prisma ist fest im Eis\n"
	.string "eingeschlossen. Es lässt sich nicht\l"
	.string "drehen.\p"
	.string "Vielleicht hilft etwas Wärme…$"

Firnstadt_Gym_Text_Focus:
	.string "Ein großer Fokus-Kristall.\p"
	.string "Er leuchtet nur, wenn zwei Strahlen\n"
	.string "ihn gleichzeitig treffen - einer von\l"
	.string "links und einer von rechts.$"

Firnstadt_Gym_Text_Lamp:
	.string "Eine Lichtquelle. Ihr warmer Strahl\n"
	.string "fällt quer durch den Raum.$"

Firnstadt_Gym_Text_LampFrozen:
	.string "Eine Lichtquelle, komplett von Eis\n"
	.string "bedeckt. Sie strahlt nicht.\p"
	.string "Irgendwo muss es eine Wärmeplatte\n"
	.string "geben…$"

Firnstadt_Gym_Text_Gate:
	.string "Ein massives Eistor.\p"
	.string "Nur gebündeltes Licht kann es\n"
	.string "schmelzen.$"

Firnstadt_Gym_Text_Barrier:
	.string "Eine dicke Eisbarriere versperrt den\n"
	.string "Weg. Hier hilft nur Hitze!$"

Firnstadt_Gym_Text_Statue:
	.string "Pokémon-Arena Firnstadt\p"
	.string "Neue Herausforderer:\n"
	.string "{PLAYER}$"

Firnstadt_Gym_Text_StatueCertified:
	.string "Pokémon-Arena Firnstadt\p"
	.string "Lenka Reif - Bezwinger:\n"
	.string "{PLAYER}$"

Firnstadt_Gym_Text_GymGuide:
	.string "Hey, Champ in spe! Willkommen in der\n"
	.string "Arena von Firnstadt!\p"
	.string "Lenka Reif setzt auf Eis-Pokémon.\n"
	.string "Feuer-, Kampf-, Gestein- und Stahl-\l"
	.string "Attacken sind hier Gold wert!\p"
	.string "Und zum Weg: Tritt auf die Wärme-\n"
	.string "platten, um Eis zu schmelzen.\p"
	.string "Die Kristall-Prismen drehst du mit A.\n"
	.string "Schräg gestellt lenken sie das Licht\l"
	.string "um, klar lassen sie es durch.\p"
	.string "Trifft ein Strahl ein Eistor,\n"
	.string "schmilzt es. Viel Erfolg!$"

Firnstadt_Gym_Text_GymGuidePostVictory:
	.string "Wahnsinn! Du hast Lenka geschlagen!\p"
	.string "Der Firnkristall-Orden steht dir\n"
	.string "richtig gut. Schau mal auf deinen\l"
	.string "Trainerpass!$"

Firnstadt_Gym_Text_EllaIntro:
	.string "Die Eisbarriere hast du schon\n"
	.string "geschmolzen? Dann taue ich dich jetzt\l"
	.string "wieder ein!$"

Firnstadt_Gym_Text_EllaDefeat:
	.string "Brrr… Du bist heißer als jede\n"
	.string "Wärmeplatte!$"

Firnstadt_Gym_Text_EllaPost:
	.string "Das Prisma hier vorne… Probier mal,\n"
	.string "wohin der Strahl zeigt, wenn du es\l"
	.string "drehst.$"

Firnstadt_Gym_Text_TimoIntro:
	.string "Auf dem Eis rutschen die meisten aus.\n"
	.string "Mal sehen, ob du sicher stehst!$"

Firnstadt_Gym_Text_TimoDefeat:
	.string "Uff, ich bin ausgerutscht…$"

Firnstadt_Gym_Text_TimoPost:
	.string "Das vereiste Prisma taut nur auf,\n"
	.string "wenn jemand auf die Wärmeplatte\l"
	.string "hinter der Eisfläche tritt.$"

Firnstadt_Gym_Text_GretaIntro:
	.string "Licht und Eis - die schönste\n"
	.string "Kombination! Aber erst gegen mich!$"

Firnstadt_Gym_Text_GretaDefeat:
	.string "Wie ein Strahl mitten durchs Herz…$"

Firnstadt_Gym_Text_GretaPost:
	.string "Eine Kette von Prismen kann das Licht\n"
	.string "um jede Ecke schicken.$"

Firnstadt_Gym_Text_SvenIntro:
	.string "Bis zu Lenka sind es nur noch ein\n"
	.string "paar Schritte. Aber an mir kommst\l"
	.string "du nicht so leicht vorbei!$"

Firnstadt_Gym_Text_SvenDefeat:
	.string "Geschmolzen wie Schnee in der Sonne…$"

Firnstadt_Gym_Text_SvenPost:
	.string "Der Fokus-Kristall braucht beide\n"
	.string "Strahlen. Die rechte Quelle ist aber\l"
	.string "noch eingefroren, oder?$"

Firnstadt_Gym_Text_LenkaIntro:
	.string "Willkommen, {PLAYER}. Ich bin Lenka\n"
	.string "Reif, Leiterin dieser Arena.\p"
	.string "Du hast das Eis geschmolzen und das\n"
	.string "Licht gebündelt. Nicht schlecht.\p"
	.string "Hier oben sagen wir: Eis hält nur,\n"
	.string "wo man es wärmt.\p"
	.string "Meine Pokémon und ich haben gelernt,\n"
	.string "in der Kälte zusammenzuhalten.\p"
	.string "Zeig mir, ob dein Feuer stark genug\n"
	.string "ist, um meinen Frost zu brechen!$"

Firnstadt_Gym_Text_LenkaDefeat:
	.string "…Das Eis ist gebrochen.\p"
	.string "Dein Team brennt so hell, dass\n"
	.string "selbst mein Frost nachgeben musste.\p"
	.string "Du hast dir diesen Orden verdient.$"

Firnstadt_Gym_Text_ReceivedBadge:
	.string "{PLAYER} erhält von Lenka den\n"
	.string "Firnkristall-Orden!$"

Firnstadt_Gym_Text_ExplainBadge:
	.string "Der Firnkristall-Orden ist der Beweis,\n"
	.string "dass du auch die kälteste Arena\l"
	.string "überstanden hast.\p"
	.string "Nimm auch das hier mit. Es soll dich\n"
	.string "an diesen Kampf erinnern.$"

Firnstadt_Gym_Text_ExplainIceBeam:
	.string "Das ist Eisstrahl.\p"
	.string "Ein eiskalter Strahl, der den Gegner\n"
	.string "manchmal sogar einfriert.\p"
	.string "Setze ihn mit Bedacht ein - und mit\n"
	.string "Wärme im Herzen.$"

Firnstadt_Gym_Text_LenkaPostBattle:
	.string "Wenn du weiterziehst, denk daran:\n"
	.string "Auch das härteste Eis braucht\l"
	.string "jemanden, der es wärmt.\p"
	.string "Ich werde hier oben auf deine\n"
	.string "Geschichten warten, {PLAYER}.$"

Firnstadt_Gym_Text_LenkaRematch:
	.string "Schön, dich wiederzusehen, {PLAYER}.\p"
	.string "Meine Pokémon trainieren jeden Tag im\n"
	.string "Schneesturm. Beim nächsten Mal sind\l"
	.string "wir noch kälter!$"
