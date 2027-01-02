FallarborTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_OnTransition
	.byte 0

FallarborTown_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	clearflag FLAG_CONTEST_SKETCH_CREATED
	end

FallarborTown_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_EventScript_ExpertMNormal
	msgbox FallarborTown_Text_ShadyCharactersCozmosHome, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_ExpertMNormal::
	msgbox FallarborTown_Text_RegionKnownForMeteors, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_Girl::
	msgbox FallarborTown_Text_MyPreciousAzurill, MSGBOX_NPC
	end

FallarborTown_EventScript_Gentleman::
	msgbox FallarborTown_Text_HaveYouChallengedFlannery, MSGBOX_NPC
	end

FallarborTown_EventScript_Azurill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	msgbox FallarborTown_Text_Azurill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FallarborTown_EventScript_BattleTentSign::
	msgbox FallarborTown_Text_BattleTentSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_TownSign::
	msgbox FallarborTown_Text_TownSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_MoveTutorSign::
	msgbox FallarborTown_Text_MoveTutorSign, MSGBOX_SIGN
	end

FallarborTown_Text_ShadyCharactersCozmosHome::
	.string "Hier stimmt etwas ganz und gar nicht!\p"
	.string "Leute in roten Uniformen sind bei\n"
	.string "PROF. KOSMO ein- und ausgegangen und\l"
	.string "haben über den METEORITEN und seltsame\l"
	.string "Schwingungen geredet…$"

FallarborTown_Text_RegionKnownForMeteors::
	.string "Diese Gegend ist seit Urzeiten für\n"
	.string "Meteore bekannt. Die METEORFÄLLE\l"
	.string "entstanden durch einen gewaltigen\l"
	.string "Einschlag.\p"
	.string "Neulich meinten Wanderer, die Steine\n"
	.string "dort würden im selben Takt brummen\l"
	.string "wie das Meer im Süden…$"

FallarborTown_Text_MyPreciousAzurill::
	.string "Mein kleines AZURILL ist heute ganz\n"
	.string "nervös. Spürt es etwa das Beben vom\l"
	.string "SCHLOTBERG?$"

FallarborTown_Text_Azurill::
	.string "AZURILL: Ruu-riii!$"

FallarborTown_Text_HaveYouChallengedFlannery::
	.string "Hast du schon gegen FLAVIA in BAD\n"
	.string "LAVASTADT gekämpft?\p"
	.string "Sie hat die ARENA erst vor Kurzem\n"
	.string "übernommen, kämpft aber mit echtem\l"
	.string "Feuer im Herzen!$"

FallarborTown_Text_BattleTentSign::
	.string "KAMPFCAMP LAUBWECHSELFELD\n"
	.string "“Beweise dein Können im Kampf!”$"

FallarborTown_Text_TownSign::
	.string "LAUBWECHSELFELD\n"
	.string "“Ein ruhiges Dorf im Schatten der\l"
	.string "Vulkane und Sterne.”$"

FallarborTown_Text_MoveTutorSign::
	.string "HAUS DES ATTACKEN-HELFERS\n"
	.string "“Erinnere deine POKéMON an vergessene\l"
	.string "Attacken!”$"

FallarborTown_EventScript_GymSign::
	msgbox FallarborTown_Text_GymSign, MSGBOX_SIGN
	end

FallarborTown_Text_GymSign:
	.string "POKéMON-ARENA VON LAUBWECHSELFELD\n"
	.string "Leiter: KILIAN\p"
	.string "Das Geisterspiegel-Herrenhaus\n"
	.string "- Bewahrer des Grimoire-Ordens -$"

FallarborTown_EventScript_NyxNQ4Felix::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ4_DONE, FallarborTown_EventScript_NyxNQ4FelixDone
	goto_if_set FLAG_NYX_NQ4_STEP, FallarborTown_EventScript_NyxNQ4FelixReward
	goto_if_set FLAG_NYX_NQ4_STARTED, FallarborTown_EventScript_NyxNQ4FelixWaiting
	msgbox FallarborTown_Text_NyxNQ4FelixIntro, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ4_STARTED
	release
	end

FallarborTown_EventScript_NyxNQ4FelixWaiting::
	msgbox FallarborTown_Text_NyxNQ4FelixWaiting, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_NyxNQ4FelixReward::
	msgbox FallarborTown_Text_NyxNQ4FelixReward, MSGBOX_DEFAULT
	giveitem ITEM_CHARCOAL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_ULTRA_BALL, 5
	setflag FLAG_NYX_NQ4_DONE
	msgbox FallarborTown_Text_NyxNQ4FelixAfter, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_NyxNQ4FelixDone::
	msgbox FallarborTown_Text_NyxNQ4FelixDone, MSGBOX_DEFAULT
	release
	end

FallarborTown_Text_NyxNQ4FelixIntro:
	.string "FELIX: Grüß dich! Ich untersuche die\n"
	.string "Vulkanasche vom SCHLOTBERG.\p"
	.string "Seit Kurzem richtet sich der Staub\n"
	.string "auf ROUTE 113 seltsam magnetisch aus.\p"
	.string "Mein Kollege HENRIK sammelt dort\n"
	.string "frische Proben - könntest du mir\l"
	.string "eine davon herbringen?$"

FallarborTown_Text_NyxNQ4FelixWaiting:
	.string "FELIX: HENRIK steht draußen auf dem\n"
	.string "Aschefeld von ROUTE 113. Eine Probe\l"
	.string "reicht mir völlig!$"

FallarborTown_Text_NyxNQ4FelixReward:
	.string "FELIX: Fantastisch - sieh dir an, wie\n"
	.string "die Körner im Glas vibrieren!\p"
	.string "Als würden sie im Takt eines fernen\n"
	.string "Summens schwingen…\p"
	.string "Hier, nimm das als Dankeschön!$"

FallarborTown_Text_NyxNQ4FelixAfter:
	.string "FELIX: HOLZKOHLE verstärkt Feuer-\n"
	.string "Attacken - perfekt für die Berge!$"

FallarborTown_Text_NyxNQ4FelixDone:
	.string "FELIX: Diese magnetische Asche gibt\n"
	.string "mir noch lange Rätsel auf…$"
