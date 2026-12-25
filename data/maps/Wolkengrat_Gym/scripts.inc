@ Nyxthra: Arena 13 Wolkengrat (Drache) - Leiterin Sora
@ Raetsel-Logik in src/wolkengrat_gym.c (VAR_WOLKENGYM_WIND, FLAG_BADGE13_GET, FLAG_WOLKENGYM_GOT_TM)

Wolkengrat_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Wolkengrat_Gym_OnLoad
	.byte 0

Wolkengrat_Gym_OnLoad:
	callnative WolkenGym_OnLoad
	end

@ ---------------------------------------------------------------- Windfahnen
Wolkengrat_Gym_EventScript_Vane1::
	setvar VAR_0x8004, 0
	goto Wolkengrat_Gym_EventScript_Vane

Wolkengrat_Gym_EventScript_Vane2::
	setvar VAR_0x8004, 1
	goto Wolkengrat_Gym_EventScript_Vane

Wolkengrat_Gym_EventScript_Vane3::
	setvar VAR_0x8004, 2
	goto Wolkengrat_Gym_EventScript_Vane

Wolkengrat_Gym_EventScript_Vane::
	lockall
	playse SE_M_GUST
	callnative WolkenGym_ToggleVane
	waitse
	goto_if_eq VAR_RESULT, 1, Wolkengrat_Gym_EventScript_VaneOn
	msgbox Wolkengrat_Gym_Text_VaneOff, MSGBOX_DEFAULT
	releaseall
	end

Wolkengrat_Gym_EventScript_VaneOn::
	msgbox Wolkengrat_Gym_Text_VaneOn, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Statuen & Guide
Wolkengrat_Gym_EventScript_Statue::
	lockall
	goto_if_set FLAG_BADGE13_GET, Wolkengrat_Gym_EventScript_StatueCertified
	msgbox Wolkengrat_Gym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

Wolkengrat_Gym_EventScript_StatueCertified::
	msgbox Wolkengrat_Gym_Text_StatueCertified, MSGBOX_DEFAULT
	releaseall
	end

Wolkengrat_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE13_GET, Wolkengrat_Gym_EventScript_GymGuidePost
	msgbox Wolkengrat_Gym_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

Wolkengrat_Gym_EventScript_GymGuidePost::
	msgbox Wolkengrat_Gym_Text_GymGuidePost, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- Arenatrainer
Wolkengrat_Gym_EventScript_Falk::
	trainerbattle_single TRAINER_NYX_WOLKENGYM_1, Wolkengrat_Gym_Text_FalkIntro, Wolkengrat_Gym_Text_FalkDefeat
	msgbox Wolkengrat_Gym_Text_FalkPost, MSGBOX_AUTOCLOSE
	end

Wolkengrat_Gym_EventScript_Yara::
	trainerbattle_single TRAINER_NYX_WOLKENGYM_2, Wolkengrat_Gym_Text_YaraIntro, Wolkengrat_Gym_Text_YaraDefeat
	msgbox Wolkengrat_Gym_Text_YaraPost, MSGBOX_AUTOCLOSE
	end

Wolkengrat_Gym_EventScript_Levin::
	trainerbattle_single TRAINER_NYX_WOLKENGYM_3, Wolkengrat_Gym_Text_LevinIntro, Wolkengrat_Gym_Text_LevinDefeat
	msgbox Wolkengrat_Gym_Text_LevinPost, MSGBOX_AUTOCLOSE
	end

Wolkengrat_Gym_EventScript_Fenja::
	trainerbattle_single TRAINER_NYX_WOLKENGYM_4, Wolkengrat_Gym_Text_FenjaIntro, Wolkengrat_Gym_Text_FenjaDefeat
	msgbox Wolkengrat_Gym_Text_FenjaPost, MSGBOX_AUTOCLOSE
	end

@ ---------------------------------------------------------------- Leiterin Sora
Wolkengrat_Gym_EventScript_Sora::
	trainerbattle_single TRAINER_NYX_SORA, Wolkengrat_Gym_Text_SoraIntro, Wolkengrat_Gym_Text_SoraDefeat, Wolkengrat_Gym_EventScript_SoraDefeated, NO_MUSIC
	goto_if_unset FLAG_WOLKENGYM_GOT_TM, Wolkengrat_Gym_EventScript_GiveTM2
	msgbox Wolkengrat_Gym_Text_SoraRematch, MSGBOX_DEFAULT
	release
	end

Wolkengrat_Gym_EventScript_SoraDefeated::
	message Wolkengrat_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox Wolkengrat_Gym_Text_ExplainBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE13_GET
	call Wolkengrat_Gym_EventScript_GiveTM
	msgbox Wolkengrat_Gym_Text_SoraPostBattle, MSGBOX_DEFAULT
	release
	end

Wolkengrat_Gym_EventScript_GiveTM::
	giveitem ITEM_TM100
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox Wolkengrat_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	setflag FLAG_WOLKENGYM_GOT_TM
	return

Wolkengrat_Gym_EventScript_GiveTM2::
	giveitem ITEM_TM100
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Wolkengrat_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	setflag FLAG_WOLKENGYM_GOT_TM
	release
	end

@ ================================================================ Texte
Wolkengrat_Gym_Text_VaneOn:
	.string "Die Windfahne dreht sich in den\n"
	.string "Aufwind!\p"
	.string "Dichte Wolken verdichten sich zu\n"
	.string "einer tragfähigen Brücke!$"

Wolkengrat_Gym_Text_VaneOff:
	.string "Die Windfahne schwenkt zurück.\n"
	.string "Die Wolkenbrücke löst sich wieder auf.$"

Wolkengrat_Gym_Text_Statue:
	.string "POKéMON-ARENA VON WOLKENGRAT\n"
	.string "Leiterin: SORA\p"
	.string "ZERTIFIZIERTE TRAINER:\n"
	.string "Noch niemand hat den\l"
	.string "Sturmflügel-Orden errungen.$"

Wolkengrat_Gym_Text_StatueCertified:
	.string "POKéMON-ARENA VON WOLKENGRAT\n"
	.string "Leiterin: SORA\p"
	.string "ZERTIFIZIERTE TRAINER:\n"
	.string "{PLAYER}$"

Wolkengrat_Gym_Text_GymGuide:
	.string "Hey, angehender Champ!\n"
	.string "Willkommen auf den Inseln von\l"
	.string "WOLKENGRAT!\p"
	.string "Leiterin SORA setzt auf pfeilschnelle\n"
	.string "Drachen-Pokémon. Eis-, Feen- und\l"
	.string "Drachen-Attacken sind hier Gold wert!\p"
	.string "Dreh die Windfahnen auf den Inseln,\n"
	.string "damit die Wolkenbrücken dich bis zu\l"
	.string "Sora tragen!$"

Wolkengrat_Gym_Text_GymGuidePost:
	.string "Unglaublich, {PLAYER}!\n"
	.string "Der Sturmflügel-Orden glänzt richtig\l"
	.string "stark an deiner Trainerkarte!$"

Wolkengrat_Gym_Text_FalkIntro:
	.string "Mein Drachenstab spürt jeden\n"
	.string "Aufwind! Zeig mir, ob du dem Sturm\l"
	.string "standhältst!$"

Wolkengrat_Gym_Text_FalkDefeat:
	.string "Whoa! Du fliegst höher, als mein\n"
	.string "Windmesser reicht!$"

Wolkengrat_Gym_Text_FalkPost:
	.string "Die drei Windfahnen schalten jeweils\n"
	.string "ein eigenes Paar Wolkenbrücken frei.$"

Wolkengrat_Gym_Text_YaraIntro:
	.string "Fliegerbrille sitzt, Drachen bereit!\n"
	.string "Auf ins Gefecht über den Wolken!$"

Wolkengrat_Gym_Text_YaraDefeat:
	.string "Was für ein Sturzflug! Du hast mich\n"
	.string "eiskalt ausgebremst!$"

Wolkengrat_Gym_Text_YaraPost:
	.string "Sora trainiert ihre Drachen sogar im\n"
	.string "schwersten Höhensturm. Mach dich auf\l"
	.string "Tempo gefasst!$"

Wolkengrat_Gym_Text_LevinIntro:
	.string "Als Wolkenwächter prüfe ich jeden,\n"
	.string "der die westlichen Inseln betritt!$"

Wolkengrat_Gym_Text_LevinDefeat:
	.string "Stark gekämpft. Der Wind steht heute\n"
	.string "auf deiner Seite.$"

Wolkengrat_Gym_Text_LevinPost:
	.string "Hinter mir steht die zweite Windfahne.\n"
	.string "Sie öffnet den Weg zu den mittleren\l"
	.string "Inseln.$"

Wolkengrat_Gym_Text_FenjaIntro:
	.string "Hörst du das Grollen im Himmel?\n"
	.string "Meine Drachen kündigen den Sturm an!$"

Wolkengrat_Gym_Text_FenjaDefeat:
	.string "Selbst der Sturm beruhigt sich vor\n"
	.string "deiner Stärke...$"

Wolkengrat_Gym_Text_FenjaPost:
	.string "Mit der dritten Windfahne erreichst\n"
	.string "du Soras Insel ganz im Norden.$"

Wolkengrat_Gym_Text_SoraIntro:
	.string "Willkommen auf der höchsten Insel von\n"
	.string "WOLKENGRAT, {PLAYER}!\p"
	.string "Ich bin SORA, die Arenaleiterin\n"
	.string "dieses Grats.\p"
	.string "Wer die Wolkenbrücken bezwingt, hat\n"
	.string "Mut bewiesen - doch gegen meine\l"
	.string "Drachen brauchst du mehr als Mut!\p"
	.string "Lass uns sehen, ob deine Schwingen\n"
	.string "dem Höhensturm gewachsen sind!$"

Wolkengrat_Gym_Text_SoraDefeat:
	.string "Atemberaubend! Deine Pokémon haben\n"
	.string "den ganzen Sturm bezwungen!$"

Wolkengrat_Gym_Text_ReceivedBadge:
	.string "{PLAYER} erhält den\n"
	.string "Sturmflügel-Orden von SORA!$"

Wolkengrat_Gym_Text_ExplainBadge:
	.string "Der Sturmflügel-Orden ist der Beweis,\n"
	.string "dass du über dem Wolkenmeer gesiegt\l"
	.string "hast.\p"
	.string "Dein Level-Cap steigt damit auf 150!\n"
	.string "Nimm außerdem dieses Geschenk mit.$"

Wolkengrat_Gym_Text_ExplainTM:
	.string "TM100 enthält BREITSEITE!\n"
	.string "Eine kräftige Drachen-Attacke, die\l"
	.string "den Angriff getroffener Gegner senkt.$"

Wolkengrat_Gym_Text_SoraPostBattle:
	.string "Flieg weiter hoch hinaus, {PLAYER}.\n"
	.string "Der Himmel über Nyxthra steht dir\l"
	.string "offen!$"

Wolkengrat_Gym_Text_SoraRematch:
	.string "Die Winde auf Wolkengrat erzählen\n"
	.string "noch immer von unserem Kampf, {PLAYER}!$"
