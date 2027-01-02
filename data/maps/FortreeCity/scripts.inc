FortreeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_OnResume
	.byte 0

FortreeCity_OnTransition:
	setflag FLAG_VISITED_FORTREE_CITY
	end

FortreeCity_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

FortreeCity_EventScript_Man::
	msgbox FortreeCity_Text_SawGiganticPokemonInSky, MSGBOX_NPC
	end

FortreeCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_KECLEON_FLED_FORTREE, FortreeCity_EventScript_WomanGymAccessible
	msgbox FortreeCity_Text_SomethingBlockingGym, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanGymAccessible::
	msgbox FortreeCity_Text_ThisTimeIllBeatWinona, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Girl::
	msgbox FortreeCity_Text_TreesGrowByDrinkingRainwater, MSGBOX_NPC
	end

FortreeCity_EventScript_OldMan::
	msgbox FortreeCity_Text_EveryoneHealthyAndLively, MSGBOX_NPC
	end

FortreeCity_EventScript_Boy::
	msgbox FortreeCity_Text_BugPokemonComeThroughWindow, MSGBOX_NPC
	end

FortreeCity_EventScript_GameboyKid::
	msgbox FortreeCity_Text_PokemonThatEvolveWhenTraded, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
	end

FortreeCity_EventScript_Kecleon::
	lock
	faceplayer
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_EventScript_AskUseDevonScope
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_AskUseDevonScope::
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FortreeCity_EventScript_UseDevonScope
	release
	end

FortreeCity_EventScript_UseDevonScope::
	msgbox FortreeCity_Text_UsedDevonScopePokemonFled, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	setvar VAR_0x8004, SPECIES_KECLEON
	special RandomizeStaticMonVar8004
	waitse
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement VAR_LAST_TALKED, FortreeCity_Movement_KecleonFlee
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_KECLEON_FLED_FORTREE
	release
	end

FortreeCity_Movement_KecleonFlee:
	walk_right
	step_end

FortreeCity_Text_SawGiganticPokemonInSky::
	.string "Keiner glaubt mir… aber als dieses\n"
	.string "tiefe Summen durch die Wolken zog,\l"
	.string "sah ich ein riesiges grünes POKéMON\l"
	.string "am Himmel!\p"
	.string "Es glitt hoch über den Baumkronen\n"
	.string "Richtung ROUTE 131 davon…$"

FortreeCity_Text_SomethingBlockingGym::
	.string "Ich wollte gerade zur ARENA, aber\n"
	.string "etwas Unsichtbares versperrt den Weg!\p"
	.string "Seit das Wetter auf ROUTE 119 verrückt\n"
	.string "spielt, sind selbst die POKéMON hier\l"
	.string "total unruhig…$"

FortreeCity_Text_ThisTimeIllBeatWinona::
	.string "Endlich ist der Weg zur ARENA frei!\n"
	.string "Diesmal fordere ich WIBKE heraus!$"

FortreeCity_Text_TreesGrowByDrinkingRainwater::
	.string "Der Wald trinkt den vielen Regen und\n"
	.string "trägt unsere Häuser in den Kronen.\p"
	.string "Hoffentlich beruhigen sich die Stürme\n"
	.string "bald wieder…$"

FortreeCity_Text_EveryoneHealthyAndLively::
	.string "Hier oben zwischen den Wipfeln spürt\n"
	.string "man jeden Windwechsel sofort.\p"
	.string "Heute liegt etwas Schweres in der\n"
	.string "Luft - fast wie vor einem Gewitter.$"

FortreeCity_Text_BugPokemonComeThroughWindow::
	.string "Klar, Baumhaus ist cool.\p"
	.string "Blöd nur, wenn einem ständig diese\n"
	.string "KÄFER-Viecher durchs Fenster fliegen.\l"
	.string "Da kriegst du echt 'nen Anfall!$"

FortreeCity_Text_PokemonThatEvolveWhenTraded::
	.string "Manche POKéMON entwickeln sich erst,\n"
	.string "wenn man sie wegtauscht. Wer lässt\l"
	.string "sich so einen Mist einfallen?$"

FortreeCity_Text_SomethingUnseeable::
	.string "Etwas Unsichtbares versperrt den Weg.$"

FortreeCity_Text_UnseeableUseDevonScope::
	.string "Etwas Unsichtbares versperrt den Weg.\n"
	.string "Möchtest du das DEVON-SCOPE einsetzen?$"

FortreeCity_Text_UsedDevonScopePokemonFled::
	.string "{PLAYER} setzt das DEVON-SCOPE ein.\p"
	.string "Das unsichtbare POKéMON wird sichtbar!\p"
	.string "Das aufgeschreckte POKéMON flieht!$"

FortreeCity_Text_CitySign::
	.string "BAUMHAUSEN CITY\n"
	.string "“Die Stadt hoch in den Baumkronen.”$"

FortreeCity_Text_GymSign::
	.string "POKéMON ARENA von BAUMHAUSEN CITY\n"
	.string "LEITERIN: WIBKE\p"
	.string "“Die Herrin der Lüfte, eins mit dem\n"
	.string "Wind.”$"

FortreeCity_EventScript_NyxNQ5Marek::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ5_DONE, FortreeCity_EventScript_NyxNQ5MarekDone
	goto_if_set FLAG_NYX_NQ5_STEP, FortreeCity_EventScript_NyxNQ5MarekReward
	goto_if_set FLAG_NYX_NQ5_STARTED, FortreeCity_EventScript_NyxNQ5MarekWaiting
	msgbox FortreeCity_Text_NyxNQ5MarekIntro, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ5_STARTED
	release
	end

FortreeCity_EventScript_NyxNQ5MarekWaiting::
	msgbox FortreeCity_Text_NyxNQ5MarekWaiting, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_NyxNQ5MarekReward::
	msgbox FortreeCity_Text_NyxNQ5MarekReward, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_MAX_REPEL, 3
	setflag FLAG_NYX_NQ5_DONE
	msgbox FortreeCity_Text_NyxNQ5MarekAfter, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_NyxNQ5MarekDone::
	msgbox FortreeCity_Text_NyxNQ5MarekDone, MSGBOX_DEFAULT
	release
	end

FortreeCity_Text_NyxNQ5MarekIntro:
	.string "MAREK: Pst… Hast du auch gehört, dass\n"
	.string "nachts ein dunkler Laster ohne Kennung\l"
	.string "über ROUTE 119 gerollt ist?\p"
	.string "Meine Freundin LINA beobachtet die\n"
	.string "Wege draußen auf ROUTE 120. Hör dich\l"
	.string "bitte bei ihr nach Spuren um!$"

FortreeCity_Text_NyxNQ5MarekWaiting:
	.string "MAREK: LINA steht draußen auf\n"
	.string "ROUTE 120. Frag sie, was sie letzte\l"
	.string "Nacht gesehen hat!$"

FortreeCity_Text_NyxNQ5MarekReward:
	.string "MAREK: Eine graue Transportkiste mit\n"
	.string "abgekratztem roten Zeichen…\p"
	.string "Das waren weder TEAM MAGMA noch TEAM\n"
	.string "AQUA. Danke für die Warnung!\p"
	.string "Nimm das hier - du wirst aufmerksam\n"
	.string "bleiben müssen.$"

FortreeCity_Text_NyxNQ5MarekAfter:
	.string "MAREK: Mit der FLINKKLAUE schlägt dein\n"
	.string "POKéMON oft überraschend zuerst zu.$"

FortreeCity_Text_NyxNQ5MarekDone:
	.string "MAREK: Ich behalte die Straßen um\n"
	.string "BAUMHAUSEN CITY weiter im Blick.$"

FortreeCity_EventScript_NyxAtmoLeon::
	msgbox FortreeCity_Text_NyxAtmoLeon, MSGBOX_NPC
	end

FortreeCity_Text_NyxAtmoLeon:
	.string "LEON: Tipp unter Vogelbeobachtern:\n"
	.string "Flug-POKéMON spüren Wetterwechsel\l"
	.string "Stunden vor uns Menschen.\p"
	.string "Heute kreisen sie auffällig hoch über\n"
	.string "den Kronen…$"
