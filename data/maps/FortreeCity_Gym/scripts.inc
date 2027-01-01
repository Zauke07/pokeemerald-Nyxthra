FortreeCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FortreeCity_Gym_OnWarp
	.byte 0

FortreeCity_Gym_OnTransition:
	special RotatingGate_InitPuzzle
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower bc of rotating gates
	end

FortreeCity_Gym_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, FortreeCity_Gym_EventScript_InitRotatingGates
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_3
FortreeCity_Gym_EventScript_InitRotatingGates::
	special RotatingGate_InitPuzzleAndGraphics
	end

FortreeCity_Gym_EventScript_Winona::
	trainerbattle_single TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaIntro, FortreeCity_Gym_Text_WinonaDefeat, FortreeCity_Gym_EventScript_WinonaDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_Gym_EventScript_WinonaRematch
	goto_if_unset FLAG_RECEIVED_TM_AERIAL_ACE, FortreeCity_Gym_EventScript_GiveAerialAce2
	msgbox FortreeCity_Gym_Text_WinonaPostBattle, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_WinonaDefeated::
	message FortreeCity_Gym_Text_ReceivedFeatherBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_FORTREE_GYM
	setflag FLAG_BADGE06_GET
	setvar VAR_0x8008, 6
	call Common_EventScript_SetGymTrainers
	call FortreeCity_Gym_EventScript_GiveAerialAce
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox FortreeCity_Gym_Text_RegisteredWinona, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WINONA_MATCH_CALL
	setvar VAR_SCOTT_FORTREE_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_FORTREE_GYM
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce2::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	return

FortreeCity_Gym_EventScript_WinonaRematch::
	trainerbattle_rematch_double TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaPreRematch, FortreeCity_Gym_Text_WinonaRematchDefeat, FortreeCity_Gym_Text_WinonaRematchNeedTwoMons
	msgbox FortreeCity_Gym_Text_WinonaPostRematch, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Jared::
	trainerbattle_single TRAINER_JARED, FortreeCity_Gym_Text_JaredIntro, FortreeCity_Gym_Text_JaredDefeat
	msgbox FortreeCity_Gym_Text_JaredPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Edwardo::
	trainerbattle_single TRAINER_EDWARDO, FortreeCity_Gym_Text_EdwardoIntro, FortreeCity_Gym_Text_EdwardoDefeat
	msgbox FortreeCity_Gym_Text_EdwardoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Flint::
	trainerbattle_single TRAINER_FLINT, FortreeCity_Gym_Text_FlintIntro, FortreeCity_Gym_Text_FlintDefeat
	msgbox FortreeCity_Gym_Text_FlintPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Ashley::
	trainerbattle_single TRAINER_ASHLEY, FortreeCity_Gym_Text_AshleyIntro, FortreeCity_Gym_Text_AshleyDefeat
	msgbox FortreeCity_Gym_Text_AshleyPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Humberto::
	trainerbattle_single TRAINER_HUMBERTO, FortreeCity_Gym_Text_HumbertoIntro, FortreeCity_Gym_Text_HumbertoDefeat
	msgbox FortreeCity_Gym_Text_HumbertoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Darius::
	trainerbattle_single TRAINER_DARIUS, FortreeCity_Gym_Text_DariusIntro, FortreeCity_Gym_Text_DariusDefeat
	msgbox FortreeCity_Gym_Text_DariusPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, FortreeCity_Gym_EventScript_GymGuidePostVictory
	msgbox FortreeCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_GymGuidePostVictory::
	msgbox FortreeCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_GymStatueCertified::
	msgbox FortreeCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_EventScript_GymStatue::
	msgbox FortreeCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_Text_GymGuideAdvice::
	.string "Na, wie sieht's aus? Immer noch auf dem\n"
	.string "Trip, CHAMP werden zu wollen, {PLAYER}?\p"
	.string "WIBKE, die Bossin hier, hält sich für die\n"
	.string "Göttin der FLUG-POKéMON.\p"
	.string "Die hockt ganz hinten hinter diesen\n"
	.string "nervigen Drehtüren rum.\p"
	.string "Sie wartet nur darauf, dass wieder ein\n"
	.string "Anfänger eintrudelt, dem sie die Flügel\l"
	.string "stutzen kann!\p"
	.string "Na ja, viel Glück. Wirst es brauchen!$"

FortreeCity_Gym_Text_GymGuidePostVictory::
	.string "Hui, du hast es echt geschafft!\n"
	.string "Startfreigabe für den nächsten Blödsinn!$"

FortreeCity_Gym_Text_JaredIntro::
	.string "Glotz nicht so dumm und bewundere den\n"
	.string "Style meiner VOGEL-POKéMON!$"

FortreeCity_Gym_Text_JaredDefeat::
	.string "Du……\n"
	.string "Du bist ja doch nicht so weich……$"

FortreeCity_Gym_Text_JaredPostBattle::
	.string "Ein TRAINER muss hellwach sein, wenn der\n"
	.string "Wind sich dreht.\p"
	.string "Mal sehen, ob du überhaupt peilst, wie\n"
	.string "du zu unserer Bossin durchkommst.$"

FortreeCity_Gym_Text_EdwardoIntro::
	.string "Jeder Vogel-Fan träumt davon, in diesen\n"
	.string "erlauchten Kreis aufgenommen zu werden.\p"
	.string "Ich als Mitglied dieser Elite-ARENA\n"
	.string "darf gegen so 'ne Laufkundschaft nicht\l"
	.string "verlieren!$"

FortreeCity_Gym_Text_EdwardoDefeat::
	.string "Das war wohl 'ne Nummer zu groß für\n"
	.string "meine kleinen Flügel……$"

FortreeCity_Gym_Text_EdwardoPostBattle::
	.string "Die Welt ist voll mit Typen, die was\n"
	.string "auf dem Kasten haben.\p"
	.string "Ich geh weiter trainieren, bis ich dich\n"
	.string "beim nächsten Mal aus der Luft hole!$"

FortreeCity_Gym_Text_FlintIntro::
	.string "Glaubst du echt, WIBKE hat Zeit für\n"
	.string "so jemanden wie dich?\p"
	.string "Ich reiche völlig aus, um dich wieder\n"
	.string "auf den Boden der Tatsachen zu holen!$"

FortreeCity_Gym_Text_FlintDefeat::
	.string "WIBKE…… Ich……\n"
	.string "Ich hab mich voll blamiert!$"

FortreeCity_Gym_Text_FlintPostBattle::
	.string "WIBKE ist nicht nur heiß, sondern auch\n"
	.string "verdammt gefährlich. Sie ist die Beste!\p"
	.string "Hups…… Laber ich schon wieder? Ich werd\n"
	.string "gar nicht rot! Schnauze!$"

FortreeCity_Gym_Text_AshleyIntro::
	.string "WIBKE hat mich höchstpersönlich\n"
	.string "abgerichtet! Du hast hier null Chance!$"

FortreeCity_Gym_Text_AshleyDefeat::
	.string "Voll abgeschmiert……$"

FortreeCity_Gym_Text_AshleyPostBattle::
	.string "Nur dank WIBKE können die Leute hier\n"
	.string "überhaupt ruhig schlafen.$"

FortreeCity_Gym_Text_HumbertoIntro::
	.string "WIBKE sieht so verdammt gut aus, wenn\n"
	.string "sie jemanden im Kampf fertig macht!\p"
	.string "Ich werd' dafür sorgen, dass du diesen\n"
	.string "Blick aus nächster Nähe siehst!$"

FortreeCity_Gym_Text_HumbertoDefeat::
	.string "Argh!\n"
	.string "Ich konnte dich nicht bremsen!$"

FortreeCity_Gym_Text_HumbertoPostBattle::
	.string "Pass bloß auf! Glotz WIBKE nicht mit\n"
	.string "offenem Mund an, sonst rammt sie dich\l"
	.string "ungespitzt in den Boden!$"

FortreeCity_Gym_Text_DariusIntro::
	.string "Es gibt zig verschiedene FLUG-POKéMON.\p"
	.string "Aber du checkst das eh nicht, oder?$"

FortreeCity_Gym_Text_DariusDefeat::
	.string "Du weißt anscheinend doch, was du tust.$"

FortreeCity_Gym_Text_DariusPostBattle::
	.string "Na gut, du hast mich besiegt. Wayne.\n"
	.string "Gegen WIBKE wirst du sowieso wie ein\l"
	.string "Stein vom Himmel fallen!$"

FortreeCity_Gym_Text_WinonaIntro::
	.string "Ich bin WIBKE, die ARENALEITERIN von\n"
	.string "BAUMHAUSEN CITY.\p"
	.string "Hoch über den Wolken spüren meine\n"
	.string "VOGEL-POKéMON jede Strömung - und\l"
	.string "seit Tagen liegt ein tiefer, fremder\l"
	.string "Klang im Wind über HOENN.\p"
	.string "Wer sich dem stellen will, was am\n"
	.string "Horizont aufzieht, muss selbst im\l"
	.string "Sturm ruhig bleiben.\p"
	.string "Zeig mir, wie hoch du fliegen kannst!$"

FortreeCity_Gym_Text_WinonaDefeat::
	.string "Beeindruckend… Dein Kampfgeist trägt\n"
	.string "dich selbst durch den stärksten Wind.\p"
	.string "Du hast dir den FEDERORDEN redlich\n"
	.string "verdient.$"

FortreeCity_Gym_Text_ReceivedFeatherBadge::
	.string "{PLAYER} erhält den FEDERORDEN von\n"
	.string "WIBKE!$"

FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis::
	.string "Mit dem FEDERORDEN gehorchen dir alle\n"
	.string "POKéMON bis Lv. 70 - auch getauschte.\p"
	.string "Außerdem kannst du nun außerhalb von\n"
	.string "Kämpfen die VM FLIEGEN einsetzen.\p"
	.string "Nimm auch diese TM als Zeichen meines\n"
	.string "Respekts.$"

FortreeCity_Gym_Text_ExplainAerialAce::
	.string "TM40 enthält AERO-ASS - ein Angriff\n"
	.string "so präzise und schnell, dass ihm kein\l"
	.string "Gegner ausweichen kann.$"

FortreeCity_Gym_Text_RegisteredWinona::
	.string "ARENALEITERIN WIBKE wurde im POKéNAV\n"
	.string "eingetragen.$"

FortreeCity_Gym_Text_WinonaPostBattle::
	.string "Selbst wenn ich dir heute unterlegen\n"
	.string "bin - meine POKéMON und ich wachen\l"
	.string "weiter über den Himmel von HOENN.\p"
	.string "Pass auf dich auf, wenn dich dein Weg\n"
	.string "weiter Richtung PYROBERG führt.$"

FortreeCity_Gym_Text_GymStatue::
	.string "POKéMON ARENA von BAUMHAUSEN CITY$"

FortreeCity_Gym_Text_GymStatueCertified::
	.string "POKéMON ARENA von BAUMHAUSEN CITY\p"
	.string "WIBKES ANERKANNTE TRAINER:\n"
	.string "{PLAYER}$"

FortreeCity_Gym_Text_WinonaPreRematch::
	.string "WIBKE: Der Wind über BAUMHAUSEN CITY\n"
	.string "weht heute besonders klar.\p"
	.string "Lass uns erneut im Himmel messen,\n"
	.string "CHAMP {PLAYER}!$"

FortreeCity_Gym_Text_WinonaRematchDefeat::
	.string "Du steigst wirklich immer noch höher…$"

FortreeCity_Gym_Text_WinonaPostRematch::
	.string "WIBKE: Ein wunderbarer Kampf! Meine\n"
	.string "POKéMON und ich werden weiter den\l"
	.string "Winden folgen - bis zum nächsten Mal!$"

FortreeCity_Gym_Text_WinonaRematchNeedTwoMons::
	.string "WIBKE: Für unseren Rückkampf im\n"
	.string "Himmel brauchst du mindestens zwei\l"
	.string "kampffähige POKéMON, {PLAYER}.$"
