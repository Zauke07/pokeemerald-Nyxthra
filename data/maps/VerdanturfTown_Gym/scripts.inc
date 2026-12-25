@ Nyxthra: Arena Wiesenflur (Arena 12) - Leiter Boris Windhalm (Bergluft-Wart)
@ Raetsel-Logik in src/verdanturf_gym.c (VAR_VERDANTGYM_STATE)

VerdanturfTown_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, VerdanturfTown_Gym_OnLoad
	.byte 0

VerdanturfTown_Gym_OnLoad:
	callnative VerdantGym_OnLoad
	end

@ ---------------------------------------------------------------- Dachluken-Hebel (Sonnenlicht)
VerdanturfTown_Gym_EventScript_Sun0::
	setvar VAR_0x8004, 0
	goto VerdanturfTown_Gym_EventScript_Sun
VerdanturfTown_Gym_EventScript_Sun1::
	setvar VAR_0x8004, 1
	goto VerdanturfTown_Gym_EventScript_Sun

VerdanturfTown_Gym_EventScript_Sun::
	lockall
	callnative VerdantGym_StartSun
	goto_if_eq VAR_RESULT, 0, VerdanturfTown_Gym_EventScript_SunAlreadyOpen
	playse SE_SWITCH
	waitse
	playse SE_M_MORNING_SUN
	msgbox VerdanturfTown_Gym_Text_SunOpens, MSGBOX_DEFAULT
	closemessage
VerdanturfTown_Gym_EventScript_GrowLoop:
	playse SE_M_ABSORB
	delay 20
	callnative VerdantGym_StepGrow
	goto_if_eq VAR_RESULT, 1, VerdanturfTown_Gym_EventScript_GrowLoop
	playse SE_M_GIGA_DRAIN
	waitse
	msgbox VerdanturfTown_Gym_Text_VineGrown, MSGBOX_DEFAULT
	releaseall
	end

VerdanturfTown_Gym_EventScript_SunAlreadyOpen::
	msgbox VerdanturfTown_Gym_Text_SunAlreadyOpen, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Bewaesserungs-Ventile
VerdanturfTown_Gym_EventScript_Valve0::
	setvar VAR_0x8004, 0
	goto VerdanturfTown_Gym_EventScript_Valve
VerdanturfTown_Gym_EventScript_Valve1::
	setvar VAR_0x8004, 1
	goto VerdanturfTown_Gym_EventScript_Valve
VerdanturfTown_Gym_EventScript_Valve2::
	setvar VAR_0x8004, 2
	goto VerdanturfTown_Gym_EventScript_Valve

VerdanturfTown_Gym_EventScript_Valve::
	lockall
	callnative VerdantGym_ToggleValve
	goto_if_eq VAR_RESULT, 0, VerdanturfTown_Gym_EventScript_ValveBlocked
	playse SE_SWITCH
	waitse
	playse SE_M_BUBBLE_BEAM
	waitse
	callnative VerdantGym_IsValveOpen
	goto_if_eq VAR_RESULT, 1, VerdanturfTown_Gym_EventScript_ValveOpened
	msgbox VerdanturfTown_Gym_Text_ValveClosed, MSGBOX_DEFAULT
	releaseall
	end

VerdanturfTown_Gym_EventScript_ValveOpened::
	msgbox VerdanturfTown_Gym_Text_ValveOpened, MSGBOX_DEFAULT
	releaseall
	end

VerdanturfTown_Gym_EventScript_ValveBlocked::
	playse SE_FAILURE
	msgbox VerdanturfTown_Gym_Text_ValveBlocked, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Deko / Infos
VerdanturfTown_Gym_EventScript_Water::
	msgbox VerdanturfTown_Gym_Text_Water, MSGBOX_SIGN
	end

VerdanturfTown_Gym_EventScript_Bud::
	msgbox VerdanturfTown_Gym_Text_Bud, MSGBOX_SIGN
	end

VerdanturfTown_Gym_EventScript_Statue::
	lockall
	goto_if_set FLAG_BADGE12_GET, VerdanturfTown_Gym_EventScript_StatueCertified
	msgbox VerdanturfTown_Gym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

VerdanturfTown_Gym_EventScript_StatueCertified::
	msgbox VerdanturfTown_Gym_Text_StatueCertified, MSGBOX_DEFAULT
	releaseall
	end

VerdanturfTown_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE12_GET, VerdanturfTown_Gym_EventScript_GymGuidePostVictory
	msgbox VerdanturfTown_Gym_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_Gym_EventScript_GymGuidePostVictory::
	msgbox VerdanturfTown_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- Trainer
VerdanturfTown_Gym_EventScript_Anton::
	trainerbattle_single TRAINER_NYX_VERDANTGYM_1, VerdanturfTown_Gym_Text_AntonIntro, VerdanturfTown_Gym_Text_AntonDefeat
	msgbox VerdanturfTown_Gym_Text_AntonPost, MSGBOX_AUTOCLOSE
	end

VerdanturfTown_Gym_EventScript_Theodor::
	trainerbattle_single TRAINER_NYX_VERDANTGYM_2, VerdanturfTown_Gym_Text_TheodorIntro, VerdanturfTown_Gym_Text_TheodorDefeat
	msgbox VerdanturfTown_Gym_Text_TheodorPost, MSGBOX_AUTOCLOSE
	end

VerdanturfTown_Gym_EventScript_Ronja::
	trainerbattle_single TRAINER_NYX_VERDANTGYM_3, VerdanturfTown_Gym_Text_RonjaIntro, VerdanturfTown_Gym_Text_RonjaDefeat
	msgbox VerdanturfTown_Gym_Text_RonjaPost, MSGBOX_AUTOCLOSE
	end

VerdanturfTown_Gym_EventScript_Lavinia::
	trainerbattle_single TRAINER_NYX_VERDANTGYM_4, VerdanturfTown_Gym_Text_LaviniaIntro, VerdanturfTown_Gym_Text_LaviniaDefeat
	msgbox VerdanturfTown_Gym_Text_LaviniaPost, MSGBOX_AUTOCLOSE
	end

@ ---------------------------------------------------------------- Boris
VerdanturfTown_Gym_EventScript_Boris::
	trainerbattle_single TRAINER_NYX_BORIS, VerdanturfTown_Gym_Text_BorisIntro, VerdanturfTown_Gym_Text_BorisDefeat, VerdanturfTown_Gym_EventScript_BorisDefeated, NO_MUSIC
	goto_if_unset FLAG_VERDANTGYM_GOT_TM, VerdanturfTown_Gym_EventScript_GiveGrassyTerrain2
	msgbox VerdanturfTown_Gym_Text_BorisRematch, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_Gym_EventScript_BorisDefeated::
	message VerdanturfTown_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox VerdanturfTown_Gym_Text_ExplainBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE12_GET
	call VerdanturfTown_Gym_EventScript_GiveGrassyTerrain
	msgbox VerdanturfTown_Gym_Text_BorisPostBattle, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_Gym_EventScript_GiveGrassyTerrain::
	giveitem ITEM_TM89
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox VerdanturfTown_Gym_Text_ExplainGrassyTerrain, MSGBOX_DEFAULT
	setflag FLAG_VERDANTGYM_GOT_TM
	return

VerdanturfTown_Gym_EventScript_GiveGrassyTerrain2::
	giveitem ITEM_TM89
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox VerdanturfTown_Gym_Text_ExplainGrassyTerrain, MSGBOX_DEFAULT
	setflag FLAG_VERDANTGYM_GOT_TM
	release
	end

@ ================================================================ Texte
VerdanturfTown_Gym_Text_SunOpens:
	.string "Klack! Hoch oben im Glasdach\n"
	.string "schwingt eine Dachluke auf.\p"
	.string "Ein warmer Sonnenstrahl fällt\n"
	.string "genau auf die Knospe am Graben…$"

VerdanturfTown_Gym_Text_VineGrown:
	.string "Die Knospe ist aufgeblüht!\p"
	.string "Eine kräftige Ranke hat sich als\n"
	.string "Brücke über den Graben gelegt.$"

VerdanturfTown_Gym_Text_SunAlreadyOpen:
	.string "Die Dachluke steht bereits offen.\n"
	.string "Die Sonne scheint auf die Blüte.$"

VerdanturfTown_Gym_Text_ValveOpened:
	.string "Du drehst das Ventil auf.\p"
	.string "Wasser rauscht durch die Rohre und\n"
	.string "die Hecken-Schleusen bewegen sich!$"

VerdanturfTown_Gym_Text_ValveClosed:
	.string "Du drehst das Ventil zu.\p"
	.string "Das Wasser versiegt und die\n"
	.string "Hecken-Schleusen bewegen sich!$"

VerdanturfTown_Gym_Text_ValveBlocked:
	.string "Das Ventil klemmt.\p"
	.string "Eine Hecke würde direkt unter dir\n"
	.string "wachsen. Geh lieber erst zur Seite!$"

VerdanturfTown_Gym_Text_Water:
	.string "Ein Wassergraben voller klarem\n"
	.string "Gießwasser.\p"
	.string "Zum Schwimmen ist er zu schmal,\n"
	.string "zum Springen zu breit.$"

VerdanturfTown_Gym_Text_Bud:
	.string "Eine dicke Blütenknospe.\n"
	.string "Sie wartet wohl auf Sonnenlicht.$"

VerdanturfTown_Gym_Text_Statue:
	.string "Pokémon-Arena Wiesenflur\p"
	.string "Leiter: Boris Windhalm\n"
	.string "Der Bergluft-Wart, dem der Wind\l"
	.string "die Samen zuträgt!$"

VerdanturfTown_Gym_Text_StatueCertified:
	.string "Pokémon-Arena Wiesenflur\p"
	.string "Boris Windhalm - Bezwinger:\n"
	.string "{PLAYER}$"

VerdanturfTown_Gym_Text_GymGuide:
	.string "Hey, Champ in spe! Willkommen im\n"
	.string "Botanischen Atrium von Wiesenflur!\p"
	.string "Leiter Boris Windhalm erforscht\n"
	.string "die Bergluft und setzt auf\l"
	.string "Pflanzen-Pokémon.\p"
	.string "Feuer-, Eis-, Flug-, Gift- und\n"
	.string "Käfer-Attacken lassen hier die\l"
	.string "Blätter welken!\p"
	.string "Rund um den Zentral-Brunnen führen\n"
	.string "der West- und Ostarm zu den Teichen.\l"
	.string "Mit den Dachluken-Hebeln lässt du\l"
	.string "Rankenbrücken über das Wasser wachsen.\p"
	.string "Die Bewässerungs-Ventile steuern die\n"
	.string "Hecken-Schleusen rund ums Atrium.\l"
	.string "Achte auf den Wasserdruck zwischen\l"
	.string "West- und Ost-Ventil!\p"
	.string "Keine Sorge: Jedes Ventil lässt sich\n"
	.string "zurückdrehen. Viel Glück!$"

VerdanturfTown_Gym_Text_GymGuidePostVictory:
	.string "Wahnsinn! Du hast den Bergluft-Wart\n"
	.string "persönlich geschlagen!\p"
	.string "Der Blütenkelch-Orden blüht schön.\n"
	.string "Wirf mal einen Blick auf deinen\l"
	.string "Trainerpass!$"

VerdanturfTown_Gym_Text_AntonIntro:
	.string "Halt! Hier wird nicht einfach\n"
	.string "durch meine Beete getrampelt!$"

VerdanturfTown_Gym_Text_AntonDefeat:
	.string "Da hat mir jemand ordentlich\n"
	.string "das Unkraut gejätet…$"

VerdanturfTown_Gym_Text_AntonPost:
	.string "Ohne Sonne keine Blüte, ohne Blüte\n"
	.string "keine Ranke. So einfach ist das!$"

VerdanturfTown_Gym_Text_TheodorIntro:
	.string "Ah, ein neues Exemplar! Lass mich\n"
	.string "deine Wurzeln einmal untersuchen!$"

VerdanturfTown_Gym_Text_TheodorDefeat:
	.string "Faszinierend… Diese Art war mir\n"
	.string "noch völlig unbekannt!$"

VerdanturfTown_Gym_Text_TheodorPost:
	.string "Laut meinen Notizen öffnet das\n"
	.string "West-Ventil den Weg in den Ostarm.\p"
	.string "Doch wenn West- und Ost-Ventil beide\n"
	.string "offen sind, bleibt die Nord-Hecke zu!$"

VerdanturfTown_Gym_Text_RonjaIntro:
	.string "Als Ranger beschütze ich die Natur.\n"
	.string "Und dieses Gewächshaus gleich mit!$"

VerdanturfTown_Gym_Text_RonjaDefeat:
	.string "Du hast ein gutes Gespür für die\n"
	.string "Natur… und für Kämpfe!$"

VerdanturfTown_Gym_Text_RonjaPost:
	.string "Hinter dem Ost-Teich wartet das\n"
	.string "Ost-Ventil. Damit öffnest du den\l"
	.string "Weg zurück zum Brunnen und nach Norden!$"

VerdanturfTown_Gym_Text_LaviniaIntro:
	.string "Riechst du das? Ein Hauch von\n"
	.string "Blütenduft liegt in der Luft…\p"
	.string "Lass dich von ihm betören!$"

VerdanturfTown_Gym_Text_LaviniaDefeat:
	.string "Oh… Mein Duft ist verflogen.$"

VerdanturfTown_Gym_Text_LaviniaPost:
	.string "Boris sagt: Der Wind trägt jeden\n"
	.string "Samen dorthin, wo er wachsen soll.$"

VerdanturfTown_Gym_Text_BorisIntro:
	.string "Spürst du den Luftzug? Hier oben\n"
	.string "weht immer eine frische Brise.\p"
	.string "Ich bin Boris Windhalm, der\n"
	.string "Bergluft-Wart von Wiesenflur und\l"
	.string "Leiter dieser Arena.\p"
	.string "Seit Jahren messe ich den Wind, der\n"
	.string "vom Gebirge herabweht.\l"
	.string "Er trägt Samen über das ganze Land.\p"
	.string "Meine Pokémon sind in diesem Wind\n"
	.string "groß geworden. Sie biegen sich,\l"
	.string "aber sie brechen nicht!\p"
	.string "Zeig mir, ob deine Wurzeln tief\n"
	.string "genug reichen, um dem Sturm zu\l"
	.string "trotzen!$"

VerdanturfTown_Gym_Text_BorisDefeat:
	.string "Was für ein Sturm!\p"
	.string "Deine Wurzeln reichen tief.\n"
	.string "Diesen Orden hast du dir verdient.$"

VerdanturfTown_Gym_Text_ReceivedBadge:
	.string "{PLAYER} erhält von Boris den\n"
	.string "Blütenkelch-Orden!$"

VerdanturfTown_Gym_Text_ExplainBadge:
	.string "Dieser Orden zeigt, dass du selbst\n"
	.string "im stärksten Wind standhältst.\p"
	.string "Und nimm auch das hier mit.$"

VerdanturfTown_Gym_Text_ExplainGrassyTerrain:
	.string "Das ist Grasfeld.\p"
	.string "Fünf Runden lang wächst Gras auf\n"
	.string "dem Kampffeld.\p"
	.string "Es stärkt Pflanzen-Attacken und\n"
	.string "heilt Pokémon am Boden in jeder\l"
	.string "Runde ein wenig.$"

VerdanturfTown_Gym_Text_BorisPostBattle:
	.string "Halte deine Nase in den Wind,\n"
	.string "{PLAYER}.\p"
	.string "Er verrät dir immer, woher der\n"
	.string "nächste Sturm kommt.$"

VerdanturfTown_Gym_Text_BorisRematch:
	.string "Ah, {PLAYER}! Heute weht der Wind\n"
	.string "aus Südwest. Gutes Wachstumswetter!\p"
	.string "Meine Pokémon und ich werden mit\n"
	.string "jedem Sturm ein Stück stärker.$"
