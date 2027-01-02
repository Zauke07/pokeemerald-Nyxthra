PetalburgWoods_MapScripts::
	.byte 0

PetalburgWoods_EventScript_DevonResearcherLeft::
	lockall
	clearflag FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE
	clearflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherLeft
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachPlayer
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitLeft
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherRight::
	lockall
	clearflag FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE
	clearflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherRight
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitRight
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherIntro::
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherLookAround
	waitmovement 0
	msgbox PetalburgWoods_Text_NotAOneToBeFound, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_DevonResearcherPostBattle::
	msgbox PetalburgWoods_Text_YouveGotSomeNerve, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaRunAway
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_GRUNT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox PetalburgWoods_Text_ThatWasAwfullyClose, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_GREAT_BALL
	special RandomizeGiftItemVar8004
	checkitemspace VAR_0x8004, 1
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_BagFull
	bufferitemnameplural STR_VAR_2, VAR_0x8004, 1
	additem VAR_0x8004, 1
	playfanfare MUS_OBTAIN_ITEM
	msgbox gText_ObtainedTheItem, MSGBOX_DEFAULT
	waitmessage
	waitfanfare
	goto_if_eq VAR_0x8004, ITEM_GREAT_BALL, PetalburgWoods_EventScript_ExplainGreatBallReward
	msgbox PetalburgWoods_Text_RandomizedReward, MSGBOX_DEFAULT
	goto PetalburgWoods_EventScript_ResearcherExit

PetalburgWoods_EventScript_ExplainGreatBallReward::
	msgbox PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro, MSGBOX_DEFAULT

PetalburgWoods_EventScript_ResearcherExit::
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherStartExit
	waitmovement 0
	msgbox PetalburgWoods_Text_ICantBeWastingTime, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_BagFull::
	msgbox PetalburgWoods_Text_YoureLoadedWithItems, MSGBOX_DEFAULT
	msgbox PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro, MSGBOX_DEFAULT
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherStartExit
	waitmovement 0
	msgbox PetalburgWoods_Text_ICantBeWastingTime, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_RemoveDevonResearcher::
	removeobject LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	releaseall
	end

PetalburgWoods_Movement_DevonResearcherLookAround:
	face_up
	delay_16
	delay_4
	face_right
	delay_16
	delay_8
	face_left
	delay_16
	delay_8
	face_down
	delay_16
	face_right
	delay_16
	delay_8
	face_up
	delay_16
	step_end

PetalburgWoods_Movement_DevonResearcherExitLeft:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft:
	delay_16
	face_player
	walk_down
	walk_down
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerRight:
	delay_16
	face_player
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

PetalburgWoods_Movement_DevonResearcherExitRight:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_WatchResearcherLeave:
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight:
	walk_fast_down
	walk_fast_right
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherStartExit:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	face_up
	step_end

PetalburgWoods_Movement_AquaApproachResearcherLeft:
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaBackOff:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

PetalburgWoods_Movement_AquaRunAway:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachResearcherRight:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaEntrance:
	walk_down
	walk_down
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachPlayer:
	walk_down
	step_end

PetalburgWoods_EventScript_Boy1::
	msgbox PetalburgWoods_Text_StayOutOfTallGrass, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Boy2::
	msgbox PetalburgWoods_Text_HiddenItemsExplanation, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIRACLE_SEED, PetalburgWoods_EventScript_ExplainMiracleSeed
	msgbox PetalburgWoods_Text_TryUsingThisItem, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIRACLE_SEED
	release
	end

PetalburgWoods_EventScript_ExplainMiracleSeed::
	msgbox PetalburgWoods_Text_MiracleSeedExplanation, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Sign1::
	msgbox PetalburgWoods_Text_TrainerTipsExperience, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Sign2::
	msgbox PetalburgWoods_Text_TrainerTipsPP, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Lyle::
	trainerbattle_single TRAINER_LYLE, PetalburgWoods_Text_GoBugPokemonTeam, PetalburgWoods_Text_ICouldntWin
	msgbox PetalburgWoods_Text_ImOutOfPokeBalls, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_James::
	trainerbattle_single TRAINER_JAMES_1, PetalburgWoods_Text_InstantlyPopularWithBugPokemon, PetalburgWoods_Text_CantBePopularIfILose, PetalburgWoods_EventScript_TryRegisterJames
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_JamesRematch
	setvar VAR_0x8004, TRAINER_JAMES_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_TryRegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_TryRegisterJames::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames
	release
	end

PetalburgWoods_EventScript_RegisterJames::
	msgbox PetalburgWoods_Text_IWantRematch1, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_TryRegisterJames2::
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_RegisterJames2::
	msgbox PetalburgWoods_Text_IWantRematch2, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_JamesRematch::
	trainerbattle_rematch TRAINER_JAMES_1, PetalburgWoods_Text_MyPokemonHaveGrown, PetalburgWoods_Text_CantBePopularIfLose
	msgbox PetalburgWoods_Text_IveBeenTrainingHard, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_Text_NotAOneToBeFound:
	.string "Wieder dieses Summen… Und schon ist\n"
	.string "kein einziges KNILZ mehr zu sehen.$"

PetalburgWoods_Text_HaveYouSeenShroomish:
	.string "Ich arbeite für DEVON. Meine\n"
	.string "Aufnahmen zeigen, dass dieses Summen\l"
	.string "immer wiederkehrt - es klingt fast wie\l"
	.string "ein Ruf.\p"
	.string "Gerade eben hat mein Gerät sogar eine\n"
	.string "Antwort aus der Ferne aufgezeichnet.\l"
	.string "Hast du das auch gehört?$"

PetalburgWoods_Text_IWasGoingToAmbushYou:
	.string "Es gab eine Antwort? Dann ist unsere\n"
	.string "Spur richtig!$"

PetalburgWoods_Text_HandOverThosePapers:
	.string "Her mit deinen Aufnahmen, DEVON!\n"
	.string "Unser Boot hat unter Wasser genau\l"
	.string "denselben Ruf aufgefangen.\p"
	.string "Wer zuerst herausfindet, woher er\n"
	.string "kommt, findet auch die Quelle des\l"
	.string "violetten Nebels.$"

PetalburgWoods_Text_YouHaveToHelpMe:
	.string "Hilfe! Diese Aufzeichnungen sind\n"
	.string "unser einziger Hinweis! Er darf sie\l"
	.string "nicht mitnehmen!$"

PetalburgWoods_Text_NoOneCrossesTeamAqua:
	.string "Misch dich nicht ein! TEAM AQUA lässt\n"
	.string "nicht zu, dass dieser Nebel auch noch\l"
	.string "das Meer verschlingt.\p"
	.string "Wenn wir dafür ein paar Papiere\n"
	.string "brauchen, holen wir sie uns eben\l"
	.string "selbst!$"

PetalburgWoods_Text_YoureKiddingMe:
	.string "Was?! Wie konntest du gewinnen?$"

PetalburgWoods_Text_YouveGotSomeNerve:
	.string "Behalt deine Aufzeichnungen. Es gibt\n"
	.string "noch einen anderen Weg, den Ruf zu\l"
	.string "verfolgen.\p"
	.string "In METAROST baut DEVON Teile für eine\n"
	.string "Expedition zum Meeresgrund. Wir sehen\l"
	.string "uns dort!$"

PetalburgWoods_Text_ThatWasAwfullyClose:
	.string "Danke dir! Ohne dich hätte ich alle\n"
	.string "Aufnahmen verloren.\p"
	.string "Hier, nimm das als Dankeschön. Auf dem\n"
	.string "Weg nach METAROST kannst du etwas\l"
	.string "Verstärkung gebrauchen.$"

PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro:
	.string "Seltsam ist nur: Der zweite Ruf klang\n"
	.string "nicht wie ein Echo. Es war, als hätte\l"
	.string "etwas absichtlich geantwortet.\p"
	.string "Wenn TEAM AQUA in METAROST auf die\n"
	.string "Maschinenteile aus ist, muss ich DEVON\l"
	.string "sofort warnen.$"

PetalburgWoods_Text_RandomizedReward:
	.string "Gut, dass ich dir {STR_VAR_2} geben\n"
	.string "konnte.\p"
	.string "Der zweite Ruf klang wie eine\n"
	.string "absichtliche Antwort. Ich muss DEVON\l"
	.string "sofort warnen, dass TEAM AQUA hinter\l"
	.string "den Maschinenteilen her ist.$"

PetalburgWoods_Text_ICantBeWastingTime:
	.string "Oh Mist, keine Zeit!\n"
	.string "Kaffepause gestrichen, das ist\l"
	.string "ein Notfall.$"

PetalburgWoods_Text_YoureLoadedWithItems:
	.string "Dein Beutel platzt gleich! Ich kann\n"
	.string "dir den SUPERBALL nicht geben.$"

PetalburgWoods_Text_GoBugPokemonTeam:
	.string "Ich hab mir voll viele Pokémon gefangen!\n"
	.string "Jetzt: Käfer-Power! GO, mein Team!$"

PetalburgWoods_Text_ICouldntWin:
	.string "So viele Käfer… und trotzdem verloren.\n"
	.string "Das war nicht der Plan.$"

PetalburgWoods_Text_ImOutOfPokeBalls:
	.string "Ich hab so viel gefangen, jetzt hab\n"
	.string "ich keine Bälle mehr übrig. Hmpf.$"

PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "Bring ein Käfer-Pokémon mit zur Schule,\n"
	.string "und du bist sofort der King.$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "Wenn ich verliere…\n"
	.string "Bin ich dann uncool?$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "Große Käfer-Pokémon = Respekt.\n"
	.string "So läuft das hier.$"

PetalburgWoods_Text_IWantRematch1:
	.string "Wenn meine Käfer stärker werden,\n"
	.string "will ich Revanche!\p"
	.string "Ich speicher dich im PokéNav.$"

PetalburgWoods_Text_IWantRematch2:
	.string "Wenn meine Käfer stärker werden,\n"
	.string "will ich Revanche!\p"
	.string "Ich speicher dich im PokéNav.$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "Meine Käfer sind gewachsen.\n"
	.string "Jetzt darf ich wieder mitreden.$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "Niemand mag Verlierer.\n"
	.string "Und ich verliere dauernd…$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "Starke Pokémon = Beliebtheit.\n"
	.string "Also trainier ich bis zur Ohnmacht.$"

PetalburgWoods_Text_StayOutOfTallGrass:
	.string "Hey du!\n"
	.string "Sind deine Pokémon fit?\p"
	.string "Wenn nicht, bleib aus dem hohen Gras,\n"
	.string "sonst gibts Stress mit wilden Monstern.$"

PetalburgWoods_Text_HiddenItemsExplanation:
	.string "Manchmal liegen Items am Boden,\n"
	.string "ohne dass man sie sieht.\p"
	.string "Ich taste hier jeden Schritt ab,\n"
	.string "wie ein Psychopath auf Schatzsuche.$"

PetalburgWoods_Text_TryUsingThisItem:
	.string "Oh nice - der Orden aus METAROST!\p"
	.string "Dann probier doch dieses Item aus -\n"
	.string "ist ganz nützlich, glaub mir.$"

PetalburgWoods_Text_MiracleSeedExplanation:
	.string "Das ist WUNDERSAAT.\n"
	.string "Damit macht dein Pflanzen-Pokémon\l"
	.string "richtig Alarm!\p"
	.string "Es gibt viele Items, die Pokémon\n"
	.string "tragen können. Versuch mal was aus!$"

PetalburgWoods_Text_TrainerTipsExperience:
	.string "TIPPS für TRAINER\p"
	.string "Jedes Pokémon im Kampf bekommt\n"
	.string "EP - auch wenn es nur kurz dabei war.\p"
	.string "Setz ein schwaches Pokémon an die Spitze,\n"
	.string "wechsel es sofort aus - easy EP.$"

PetalburgWoods_Text_TrainerTipsPP:
	.string "TIPPS für TRAINER\p"
	.string "Attacken verbrauchen AP - wenn die weg\n"
	.string "sind, ist’s Zeit fürs Pokémon-Center.\p"
	.string "Vergiss das nie. Ohne AP keine Action!$"

PetalburgWoods_EventScript_Endivie::
	specialvar VAR_RESULT, IsWildRandomizerEnabled
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_Endivie_RandomizerText
	msgbox PetalburgWoods_Text_Endivie, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Endivie_RandomizerText::
	msgbox PetalburgWoods_Text_EndivieRandomizer, MSGBOX_NPC
	end

PetalburgWoods_Text_Endivie:
	.string "Hey {PLAYER}, ich bin ein\n"
	.string "Bote von diesem Rom Entwickler.\l"
	.string "Sein Name ist Zauke07!\p"
	.string "Immer wenn du mich am Ende einer\n"
	.string "Route siehst, sprich mich an, denn\l"
	.string "ich habe einen heißen Tipp für dich!\p"
	.string "Tipp:\p"
	.string "Auf dieser Route versteckt sich ein\n"
	.string "Starter aus der 2 Generation mit\l"
	.string "einer Spawnrate von 1%!\p"
	.string "Welches es ist, musst du selbst\n"
	.string "herausfinden :D !$"

PetalburgWoods_Text_EndivieRandomizer:
	.string "Tipp:\p"
	.string "Wild-Randomizer ist aktiv.\n"
	.string "Der feste 1%-Starter-Hinweis\l"
	.string "gilt deshalb hier nicht.\p"
	.string "Die Wild-Spawns werden über deinen\n"
	.string "Seed neu gemappt!$"

PetalburgWoods_EventScript_NyxNQ1Maja::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ1_DONE, PetalburgWoods_EventScript_NyxNQ1MajaDone
	goto_if_set FLAG_NYX_NQ1_STEP, PetalburgWoods_EventScript_NyxNQ1MajaAlready
	goto_if_set FLAG_NYX_NQ1_STARTED, PetalburgWoods_EventScript_NyxNQ1MajaGive
	msgbox PetalburgWoods_Text_NyxNQ1MajaIdle, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_NyxNQ1MajaGive::
	msgbox PetalburgWoods_Text_NyxNQ1MajaGive, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ1_STEP
	release
	end

PetalburgWoods_EventScript_NyxNQ1MajaAlready::
	msgbox PetalburgWoods_Text_NyxNQ1MajaAlready, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_NyxNQ1MajaDone::
	msgbox PetalburgWoods_Text_NyxNQ1MajaDone, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_Text_NyxNQ1MajaIdle:
	.string "MAJA: Ich habe hier im Moos einen\n"
	.string "alten Messing-Kompass gefunden…\l"
	.string "Wem der wohl in ROSALSTADT gehört?$"

PetalburgWoods_Text_NyxNQ1MajaGive:
	.string "MAJA: Ah, LUKAS aus ROSALSTADT sucht\n"
	.string "diesen Messing-Kompass?!\p"
	.string "Nimm ihn gern mit! Seine Nadel zuckt\n"
	.string "jedes Mal, wenn der Wind vom Meer\l"
	.string "herüberweht…$"

PetalburgWoods_Text_NyxNQ1MajaAlready:
	.string "MAJA: Bring den Kompass ruhig direkt\n"
	.string "zu LUKAS nach ROSALSTADT zurück!$"

PetalburgWoods_Text_NyxNQ1MajaDone:
	.string "MAJA: Schön, dass LUKAS seinen Kompass\n"
	.string "wieder hat!$"
