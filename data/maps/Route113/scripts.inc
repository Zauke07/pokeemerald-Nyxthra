Route113_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route113_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Route113_OnTransition
	.byte 0

Route113_OnResume:
	setstepcallback STEP_CB_ASH
	end

Route113_OnTransition:
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	call Route113_EventScript_CheckSetAshWeather
	call Route113_EventScript_TryShowLyra
	end

Route113_EventScript_CheckSetAshWeather::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_lt VAR_TEMP_0, 19, Route113_EventScript_DontSetAshWeather
	goto_if_gt VAR_TEMP_0, 84, Route113_EventScript_DontSetAshWeather
	setweather WEATHER_VOLCANIC_ASH
	return

Route113_EventScript_DontSetAshWeather::
	return

Route113_EventScript_Gentleman::
	msgbox Route113_Text_AshCanBeFashionedIntoGlass, MSGBOX_NPC
	end

Route113_EventScript_NinjaBoy::
	msgbox Route113_Text_FunWalkingThroughAsh, MSGBOX_NPC
	end

Route113_EventScript_RouteSign111::
	msgbox Route113_Text_RouteSign111, MSGBOX_SIGN
	end

Route113_EventScript_RouteSignFallarbor::
	msgbox Route113_Text_RouteSignFallarbor, MSGBOX_SIGN
	end

Route113_EventScript_GlassWorkshopSign::
	msgbox Route113_Text_GlassWorkshopSign, MSGBOX_SIGN
	end

Route113_EventScript_TrainerTipsRegisterKeyItems::
	msgbox Route113_Text_TrainerTipsRegisterKeyItems, MSGBOX_SIGN
	end

Route113_EventScript_Jaylen::
	trainerbattle_single TRAINER_JAYLEN, Route113_Text_JaylenIntro, Route113_Text_JaylenDefeat
	msgbox Route113_Text_JaylenPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Dillon::
	trainerbattle_single TRAINER_DILLON, Route113_Text_DillonIntro, Route113_Text_DillonDefeat
	msgbox Route113_Text_DillonPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Madeline::
	trainerbattle_single TRAINER_MADELINE_1, Route113_Text_MadelineIntro, Route113_Text_MadelineDefeat, Route113_EventScript_RegisterMadeline
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route113_EventScript_RematchMadeline
	msgbox Route113_Text_MadelinePostBattle, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_RegisterMadeline::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route113_Text_MadelineRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_MADELINE_1
	release
	end

Route113_EventScript_RematchMadeline::
	trainerbattle_rematch TRAINER_MADELINE_1, Route113_Text_MadelineRematchIntro, Route113_Text_MadelineRematchDefeat
	msgbox Route113_Text_MadelinePostRematch, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lao::
	trainerbattle_single TRAINER_LAO_1, Route113_Text_LaoIntro, Route113_Text_LaoDefeat, Route113_EventScript_RegisterLao
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route113_EventScript_RematchLao
	msgbox Route113_Text_LaoPostBattle, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_RegisterLao::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route113_Text_LaoRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_LAO_1
	release
	end

Route113_EventScript_RematchLao::
	trainerbattle_rematch TRAINER_LAO_1, Route113_Text_LaoRematchIntro, Route113_Text_LaoRematchDefeat
	msgbox Route113_Text_LaoPostRematch, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lung::
	trainerbattle_single TRAINER_LUNG, Route113_Text_LungIntro, Route113_Text_LungDefeat
	msgbox Route113_Text_LungPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Tori::
	trainerbattle_double TRAINER_TORI_AND_TIA, Route113_Text_ToriIntro, Route113_Text_ToriDefeat, Route113_Text_ToriNotEnoughMons
	msgbox Route113_Text_ToriPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Tia::
	trainerbattle_double TRAINER_TORI_AND_TIA, Route113_Text_TiaIntro, Route113_Text_TiaDefeat, Route113_Text_TiaNotEnoughMons
	msgbox Route113_Text_TiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Sophie::
	trainerbattle_single TRAINER_SOPHIE, Route113_Text_SophieIntro, Route113_Text_SophieDefeat
	msgbox Route113_Text_SophiePostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Coby::
	trainerbattle_single TRAINER_COBY, Route113_Text_CobyIntro, Route113_Text_CobyDefeat
	msgbox Route113_Text_CobyPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lawrence::
	trainerbattle_single TRAINER_LAWRENCE, Route113_Text_LawrenceIntro, Route113_Text_LawrenceDefeat
	msgbox Route113_Text_LawrencePostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Wyatt::
	trainerbattle_single TRAINER_WYATT, Route113_Text_WyattIntro, Route113_Text_WyattDefeat
	msgbox Route113_Text_WyattPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_Text_AshCanBeFashionedIntoGlass:
	.string "Ohoho, mir scheint, die Hitze nimmt\n"
	.string "dieses Jahr kein Ende, mein Junge!\p"
	.string "Auch die Asche vom SCHLOTBERG ist\n"
	.string "viel heißer als sonst. Man spürt es, nicht wahr?\p"
	.string "Ich wette, in den Bäumen hier ganz in\n"
	.string "der Nähe verbirgt sich ein Geheimgang!\p"
	.string "Aber meine alten Knochen…\n"
	.string "Ich kann das nicht überprüfen.\p"
	.string "Ein junger Abenteurer wie du könnte\n"
	.string "dort aber etwas Überraschendes finden.$"

Route113_Text_FunWalkingThroughAsh:
	.string "Die Vulkanasche liegt heute dichter\n"
	.string "als sonst - als wäre der SCHLOTBERG\l"
	.string "in letzter Zeit unruhiger geworden.\p"
	.string "Wenigstens sieht man im grauen Staub\n"
	.string "sofort, wer hier entlanggelaufen ist!$"

Route113_Text_RouteSign111:
	.string "ROUTE 113\n"
	.string "{RIGHT_ARROW} ROUTE 111$"

Route113_Text_RouteSignFallarbor:
	.string "ROUTE 113\n"
	.string "{LEFT_ARROW} LAUBWECHSELFELD$"

Route113_Text_TrainerTipsRegisterKeyItems:
	.string "TIPPS für TRAINER\p"
	.string "Du kannst eines deiner BASIS-ITEMs in\n"
	.string "deinem BEUTEL auf SELECT legen.\p"
	.string "Durch Drücken von SELECT kannst du\n"
	.string "so ganz bequem das Item einsetzen.$"

Route113_Text_GlassWorkshopSign:
	.string "GLASWERKSTATT\n"
	.string "“Glasdekor aus Vulkanasche.”$"

Route113_EventScript_Floink::
	specialvar VAR_RESULT, IsWildRandomizerEnabled
	goto_if_eq VAR_RESULT, TRUE, Route113_EventScript_Floink_RandomizerText
	msgbox Route113_Text_Floink, MSGBOX_NPC
	end

Route113_EventScript_Floink_RandomizerText::
	msgbox Route113_Text_FloinkRandomizer, MSGBOX_NPC
	end

Route113_Text_Floink:
	.string "Tipp:\p"
	.string "Auf dieser Route versteckt sich ein\n"
	.string "Starter aus der 5 Generation mit\l"
	.string "einer Spawnrate von 1%!\p"
	.string "Welches es ist, musst du selbst\n"
	.string "herausfinden :D !$"

Route113_Text_FloinkRandomizer:
	.string "Tipp:\p"
	.string "Wild-Randomizer ist aktiv.\n"
	.string "Der feste 1%-Starter-Hinweis\l"
	.string "gilt deshalb hier nicht.\p"
	.string "Die Wild-Spawns werden über deinen\n"
	.string "Seed neu gemappt!$"

Route113_EventScript_Alina::
	trainerbattle_single TRAINER_ALINA, Route113_Text_AlinaIntro, Route113_Text_AlinaDefeat
	msgbox Route113_Text_AlinaPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_TryShowLyra::
	goto_if_set FLAG_DEFEATED_ROUTE113_LYRA, Route113_EventScript_HideLyra
	clearflag FLAG_HIDE_ROUTE113_LYRA
	setvar VAR_ROUTE113_LYRA_STATE, 1
	return

Route113_EventScript_HideLyra::
	setflag FLAG_HIDE_ROUTE113_LYRA
	setvar VAR_ROUTE113_LYRA_STATE, 2
	return

Route113_EventScript_LyraTrigger::
	lockall
	goto Route113_EventScript_LyraScene
	end

Route113_EventScript_Lyra::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ROUTE113_LYRA, Route113_EventScript_LyraPost
	goto Route113_EventScript_LyraScene
	end

Route113_EventScript_LyraPost:
	release
	end

Route113_EventScript_LyraScene::
	applymovement LOCALID_ROUTE113_LYRA, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_ROUTE113_LYRA, Common_Movement_ExclamationMark
	waitmovement 0
	delay 16
	playbgm MUS_ENCOUNTER_FEMALE, FALSE
	msgbox Route113_Text_LyraIntro, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_ROUTE113_LYRA
	trainerbattle_no_intro TRAINER_ROUTE113_LYRA, Route113_Text_LyraDefeat
	msgbox Route113_Text_LyraAfter, MSGBOX_DEFAULT
	call_if_set FLAG_NYX_STORY_N2_DONE, Route113_EventScript_LyraStoryN2React
	closemessage
	fadedefaultbgm
	applymovement LOCALID_ROUTE113_LYRA, Route113_Movement_LyraLeave
	waitmovement 0
	removeobject LOCALID_ROUTE113_LYRA
	setflag FLAG_HIDE_ROUTE113_LYRA
	setflag FLAG_DEFEATED_ROUTE113_LYRA
	setvar VAR_ROUTE113_LYRA_STATE, 2
	releaseall
	end

Route113_Movement_LyraLeave:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	set_invisible
	step_end

Route113_Text_LyraIntro:
	.string "LYRA: Du bist {PLAYER},\n"
	.string "richtig?\p"
	.string "ETHAN hat von dir erzählt, bevor\n"
	.string "er nach ORRE aufgebrochen ist.\p"
	.string "Ich folge seiner Spur. Team ROCKET\n"
	.string "hat Daten zur Herzsperre geschickt,\l"
	.string "und ich will wissen, was das mit\l"
	.string "HOENN zu tun hat.\p"
	.string "Aber zuerst zeig mir, wie stark du\n"
	.string "wirklich bist!$"

Route113_Text_LyraDefeat:
	.string "LYRA: Wow… du bist wirklich\n"
	.string "stark!$"

Route113_Text_LyraAfter:
	.string "LYRA: Du kämpfst wie jemand, dem\n"
	.string "ETHAN vertraut.\p"
	.string "Ich gehe weiter nach ORRE und sehe\n"
	.string "mir die Herzsperre selbst an.\p"
	.string "Halt du in HOENN die Augen offen.\n"
	.string "Bis dann!$"

@ Nyxthra: Story-Verzweigung Entscheidung 2, Weg B - Lyra weiss vom Crypto-Absol.
Route113_EventScript_LyraStoryN2React::
	call Route111_EventScript_StoryReadNode2
	goto_if_ne VAR_RESULT, 2, Route113_EventScript_LyraStoryN2ReactEnd
	msgbox Route113_Text_LyraStoryN2B, MSGBOX_DEFAULT
Route113_EventScript_LyraStoryN2ReactEnd::
	return

Route113_Text_LyraStoryN2B:
	.string "LYRA: Danke auch, dass du mich vor\n"
	.string "dem Crypto-Absol gewarnt hast.\p"
	.string "Ein Pokémon, das nichts mehr fühlt …\n"
	.string "Das darf nicht noch einmal passieren.\l"
	.string "Ich passe in HOENN mit auf!$"

Route113_EventScript_NyxNQ4Henrik::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ4_DONE, Route113_EventScript_NyxNQ4HenrikDone
	goto_if_set FLAG_NYX_NQ4_STEP, Route113_EventScript_NyxNQ4HenrikDone
	goto_if_set FLAG_NYX_NQ4_STARTED, Route113_EventScript_NyxNQ4HenrikGive
	msgbox Route113_Text_NyxNQ4HenrikIdle, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_NyxNQ4HenrikGive::
	msgbox Route113_Text_NyxNQ4HenrikGive, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ4_STEP
	release
	end

Route113_EventScript_NyxNQ4HenrikDone::
	msgbox Route113_Text_NyxNQ4HenrikDone, MSGBOX_DEFAULT
	release
	end

Route113_Text_NyxNQ4HenrikIdle:
	.string "HENRIK: Komisch… heute bleibt die\n"
	.string "Asche sogar an meinem Metallbecher\l"
	.string "kleben. FELIX wird staunen!$"

Route113_Text_NyxNQ4HenrikGive:
	.string "HENRIK: Ah, FELIX aus LAUBWECHSELFELD\n"
	.string "schickt dich!\p"
	.string "Hier ist die versiegelte Ascheprobe.\n"
	.string "Selbst mein Becher summt leicht…\l"
	.string "Bring sie FELIX bitte schnell vorbei!$"

Route113_Text_NyxNQ4HenrikDone:
	.string "HENRIK: Sag FELIX, dass die Asche\n"
	.string "nach jedem Windstoß stärker summt!$"
