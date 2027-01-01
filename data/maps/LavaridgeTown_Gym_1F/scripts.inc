LavaridgeTown_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_Gym_1F_OnTransition
	.byte 0

LavaridgeTown_Gym_1F_OnTransition:
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	call LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers
	end

@ Unclear where/if these temp vars are getting checked
LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars::
	setvar VAR_TEMP_B, 0
	setvar VAR_TEMP_C, 0
	setvar VAR_TEMP_D, 0
	setvar VAR_TEMP_E, 0
	setvar VAR_TEMP_F, 0
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar
	setvar VAR_TEMP_B, 1
LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar
	setvar VAR_TEMP_C, 1
LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar
	setvar VAR_TEMP_D, 1
LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars
	setvar VAR_TEMP_E, 1
LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars::
	return

LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers::
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald
	setobjectmovementtype LOCALID_COLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle
	setobjectmovementtype LOCALID_GERALD, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle
	setobjectmovementtype LOCALID_AXLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers
	setobjectmovementtype LOCALID_DANIELLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers::
	return

LavaridgeTown_Gym_1F_EventScript_Flannery::
	trainerbattle_single TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryIntro, LavaridgeTown_Gym_1F_Text_FlanneryDefeat, LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_Gym_1F_EventScript_FlanneryRematch
	goto_if_unset FLAG_RECEIVED_TM_OVERHEAT, LavaridgeTown_Gym_1F_EventScript_GiveOverheat2
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostBattle, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated::
	message LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_WHITEOUT_TO_LAVARIDGE
	setflag FLAG_DEFEATED_LAVARIDGE_GYM
	setflag FLAG_BADGE04_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 4
	call Common_EventScript_SetGymTrainers
	setflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	setvar VAR_LAVARIDGE_TOWN_STATE, 1
	call LavaridgeTown_Gym_1F_EventScript_GiveOverheat
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox LavaridgeTown_Gym_1F_Text_RegisteredFlannery, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_FLANNERY_MATCH_CALL
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat2::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	return

LavaridgeTown_Gym_1F_EventScript_FlanneryRematch::
	trainerbattle_rematch_double TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryPreRematch, LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat, LavaridgeTown_Gym_1F_Text_FlanneryRematchNeedTwoMons
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostRematch, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Cole::
	trainerbattle_lavaridge LOCALID_COLE, TRAINER_COLE, LavaridgeTown_Gym_1F_Text_ColeIntro, LavaridgeTown_Gym_1F_Text_ColeDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	end

LavaridgeTown_Gym_EventScript_CheckTrainerScript::
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	release
	special ShouldTryGetTrainerScript
	goto_if_eq VAR_RESULT, 1, EventScript_GotoTrainerScript
	end

LavaridgeTown_Gym_1F_EventScript_Axle::
	trainerbattle_lavaridge LOCALID_AXLE, TRAINER_AXLE, LavaridgeTown_Gym_1F_Text_AxleIntro, LavaridgeTown_Gym_1F_Text_AxleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_AxlePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Keegan::
	trainerbattle_lavaridge LOCALID_KEEGAN, TRAINER_KEEGAN, LavaridgeTown_Gym_B1F_Text_KeeganIntro, LavaridgeTown_Gym_B1F_Text_KeeganDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_KeeganPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Danielle::
	trainerbattle_lavaridge LOCALID_DANIELLE, TRAINER_DANIELLE, LavaridgeTown_Gym_1F_Text_DanielleIntro, LavaridgeTown_Gym_1F_Text_DanielleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_DaniellePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Gerald::
	trainerbattle_lavaridge LOCALID_GERALD, TRAINER_GERALD, LavaridgeTown_Gym_1F_Text_GeraldIntro, LavaridgeTown_Gym_1F_Text_GeraldDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_GeraldPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jace::
	trainerbattle_lavaridge LOCALID_JACE, TRAINER_JACE, LavaridgeTown_Gym_B1F_Text_JaceIntro, LavaridgeTown_Gym_B1F_Text_JaceDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JacePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jeff::
	trainerbattle_lavaridge LOCALID_JEFF, TRAINER_JEFF, LavaridgeTown_Gym_B1F_Text_JeffIntro, LavaridgeTown_Gym_B1F_Text_JeffDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JeffPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Eli::
	trainerbattle_lavaridge LOCALID_ELI, TRAINER_ELI, LavaridgeTown_Gym_B1F_Text_EliIntro, LavaridgeTown_Gym_B1F_Text_EliDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_EliPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory
	msgbox LavaridgeTown_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox LavaridgeTown_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_GymStatueCertified::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_EventScript_GymStatue::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_Text_GymGuideAdvice:
	.string "Na, wie sieht's aus, zukünftiger CHAMP?\p"
	.string "Flavia, die Arenaleiterin, steht auf\n"
	.string "Feuer-Pokémon.\p"
	.string "Aber nicht nur das... die Frau ist\n"
	.string "spitz wie ein Vulkan kurz vorm Ausbruch.\p"
	.string "Pass auf, dass du dir nicht die Finger\n"
	.string "verbrennst! Mach sie ordentlich nass,\l"
	.string "und dann zeig ihr, wo der Hammer hängt!$"

LavaridgeTown_Gym_1F_Text_GymGuidePostVictory:
	.string "Alter Schwede! Da bin ich ja nur vom\n"
	.string "Zusehen schon feucht geworden!$"

LavaridgeTown_Gym_1F_Text_ColeIntro:
	.string "Aua, aua, fuck!\n"
	.string "Verdammt, ist das heiß hier!$"

LavaridgeTown_Gym_1F_Text_ColeDefeat:
	.string "Mir läuft der Schweiß in die Ritze...$"

LavaridgeTown_Gym_1F_Text_ColePostBattle:
	.string "Im heißen Sand zu buddeln regt die\n"
	.string "Durchblutung an.\p"
	.string "Besonders in bestimmten Körperteilen,\n"
	.string "wenn du verstehst, was ich meine...$"

LavaridgeTown_Gym_1F_Text_AxleIntro:
	.string "Ich versuche hier gerade Druck abzubauen.\n"
	.string "Also nerv mich nicht!$"

LavaridgeTown_Gym_1F_Text_AxleDefeat:
	.string "Hoffentlich röstet Flavia dir die Eier!$"

LavaridgeTown_Gym_1F_Text_AxlePostBattle:
	.string "Puuuh...\p"
	.string "Wenn man hier zu lange im Sand liegt,\n"
	.string "schrumpft alles zusammen...$"

LavaridgeTown_Gym_B1F_Text_KeeganIntro:
	.string "Na, schon außer Puste?\n"
	.string "Bist wohl keine Ausdauer gewohnt, was?\p"
	.string "Wer bei Flavia landen will, muss aber\n"
	.string "länger durchhalten können!$"

LavaridgeTown_Gym_B1F_Text_KeeganDefeat:
	.string "Zu früh gekommen... äh, verloren.$"

LavaridgeTown_Gym_B1F_Text_KeeganPostBattle:
	.string "Du hast echt Ausdauer...\n"
	.string "Aber Flavia ist ein anderes Kaliber.\p"
	.string "Die reitet dich gnadenlos in den Boden,\n"
	.string "wenn du nicht aufpasst!$"

LavaridgeTown_Gym_1F_Text_GeraldIntro:
	.string "Halten deine Pokémon 200 Grad aus?\n"
	.string "Oder machen sie vorher schlapp?$"

LavaridgeTown_Gym_1F_Text_GeraldDefeat:
	.string "Das war mir nicht heiß genug...$"

LavaridgeTown_Gym_1F_Text_GeraldPostBattle:
	.string "Magma hat über 1000 Grad.\p"
	.string "Du hast mich besiegt, also solltest du\n"
	.string "auch Flavias Hitze aushalten können.$"

LavaridgeTown_Gym_1F_Text_DanielleIntro:
	.string "Ähm...\n"
	.string "Okay, ich mach dich heiß!$"

LavaridgeTown_Gym_1F_Text_DanielleDefeat:
	.string "Oh, du bist ja richtig wild...$"

LavaridgeTown_Gym_1F_Text_DaniellePostBattle:
	.string "Ich will mal genau so ein scharfes Luder\n"
	.string "werden wie Flavia.$"

LavaridgeTown_Gym_B1F_Text_JaceIntro:
	.string "Komm schon, mach hin!\n"
	.string "Ich bin schon ganz feucht... äh, heiß!$"

LavaridgeTown_Gym_B1F_Text_JaceDefeat:
	.string "Das war ein totaler Abturner...$"

LavaridgeTown_Gym_B1F_Text_JacePostBattle:
	.string "So wie du abgehst, hast du vielleicht\n"
	.string "echt 'ne Chance bei unserer Leiterin.$"

LavaridgeTown_Gym_B1F_Text_JeffIntro:
	.string "Siehst du die wilden Flammen?\n"
	.string "Genau so brennt es bei mir untenrum!$"

LavaridgeTown_Gym_B1F_Text_JeffDefeat:
	.string "Da lief wohl was schief... autsch.$"

LavaridgeTown_Gym_B1F_Text_JeffPostBattle:
	.string "Na und? Scheiß drauf!\n"
	.string "Ich kann barfuß über heiße Kohlen laufen!\p"
	.string "...Mach das bloß nicht nach, das brennt\n"
	.string "wie die Hölle!$"

LavaridgeTown_Gym_B1F_Text_EliIntro:
	.string "Ich steh total auf große Berge.\n"
	.string "Besonders auf Flavias... äh, Vulkane.$"

LavaridgeTown_Gym_B1F_Text_EliDefeat:
	.string "Toll, da hab ich wohl komplett\n"
	.string "die Kontrolle verloren.$"

LavaridgeTown_Gym_B1F_Text_EliPostBattle:
	.string "Ich häng hier nur rum, weil Flavia so\n"
	.string "verdammt heiß ist.\p"
	.string "Hehehe, was für eine Aussicht...$"

LavaridgeTown_Gym_1F_Text_FlanneryIntro:
	.string "Willkommen… Nein, Moment - ruhiger!\p"
	.string "Ich bin FLAVIA, die neue ARENALEITERIN\n"
	.string "von BAD LAVASTADT!\p"
	.string "Vorhin hat der ganze SCHLOTBERG\n"
	.string "gebebt, und halb BAD LAVASTADT war in\l"
	.string "Aufruhr wegen TEAM MAGMA.\p"
	.string "Ich habe diese ARENA erst vor Kurzem\n"
	.string "von meinem Großvater übernommen - aber\l"
	.string "ich lasse nicht zu, dass meine Stadt\l"
	.string "in Angst lebt!\p"
	.string "Zeig mir dein Feuer, Herausforderer!\n"
	.string "Lass uns einen ehrlichen, heißen\l"
	.string "Kampf austragen!$"

LavaridgeTown_Gym_1F_Text_FlanneryDefeat:
	.string "Puh… Das war intensiv!\p"
	.string "Ich habe wohl zu sehr versucht, so\n"
	.string "streng wie mein Großvater zu wirken,\l"
	.string "statt einfach auf meinen eigenen Stil\l"
	.string "zu vertrauen.\p"
	.string "Danke für diesen Kampf - du hast mich\n"
	.string "daran erinnert, warum ich kämpfe.\l"
	.string "Der HITZEORDEN gehört dir!$"

LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge:
	.string "{PLAYER} hat den Hitzeorden von Flavia\n"
	.string "bekommen.$"

LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis:
	.string "Mit dem HITZEORDEN gehorchen dir\n"
	.string "alle POKéMON bis Level 50.\p"
	.string "Außerdem kannst du STÄRKE nun\n"
	.string "außerhalb von Kämpfen einsetzen.\p"
	.string "Und nimm noch meine liebste TM mit!$"

LavaridgeTown_Gym_1F_Text_ExplainOverheat:
	.string "Das ist TM50 - HITZEKOLLER.\p"
	.string "Sie entfesselt eine gewaltige Flamme,\n"
	.string "senkt danach aber den SPEZIAL-ANGRIFF\l"
	.string "des Anwenders. Setz sie klug ein!$"

LavaridgeTown_Gym_1F_Text_RegisteredFlannery:
	.string "Arenaleiterin Flavia wurde im POKéNAV\n"
	.string "registriert.$"

LavaridgeTown_Gym_1F_Text_FlanneryPostBattle:
	.string "Deine Entschlossenheit erinnert mich\n"
	.string "an jemanden…\p"
	.string "Genau! An NORMAN aus BLÜTENBURG CITY!\n"
	.string "Wenn du so weiterkämpfst, bist du\l"
	.string "auch für ihn bereit.$"

LavaridgeTown_Gym_1F_Text_GymStatue:
	.string "Pokémon-Arena Von Bad Lavastadt$"

LavaridgeTown_Gym_1F_Text_GymStatueCertified:
	.string "POKéMON-ARENA BAD LAVASTADT\p"
	.string "FLAVIAs ANERKANNTE TRAINER:\n"
	.string "{PLAYER}$"

LavaridgeTown_Gym_1F_Text_FlanneryPreRematch:
	.string "FLAVIA: Ich gebe nicht so schnell auf!\p"
	.string "Seit unserem letzten Kampf habe ich\n"
	.string "meinen eigenen Stil gefunden. Bereit\l"
	.string "für eine zweite heiße Runde?$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat:
	.string "Schon wieder ausgebrannt… Was für\n"
	.string "eine Stärke!$"

LavaridgeTown_Gym_1F_Text_FlanneryPostRematch:
	.string "FLAVIA: Gegen dich zu kämpfen macht\n"
	.string "jedes Mal stärker. Komm jederzeit\l"
	.string "wieder vorbei!$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchNeedTwoMons:
	.string "FLAVIA: Ich brenne auf einen Rückkampf\n"
	.string "- aber bring dafür mindestens zwei\l"
	.string "kampfbereite POKéMON mit!$"
