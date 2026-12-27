@ Nyxthra: Arena 14 Laubwechselfeld (Geist) - Variante B: Geisterspiegel- & Portal-Herrenhaus
@ Leiter Kilian · Grimoire-Orden (FLAG_BADGE14_GET) · TM87 Phantomkraft (FLAG_GEISTGYM_GOT_TM)

FallarborTown_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FallarborTown_Gym_OnLoad
	.byte 0

FallarborTown_Gym_OnLoad:
	callnative GeistGym_OnLoad
	end

@ ---------------------------------------------------------------- Portraet-Schalter
FallarborTown_Gym_EventScript_Portrait1::
	setvar VAR_0x8004, 0
	goto FallarborTown_Gym_EventScript_PortraitToggle

FallarborTown_Gym_EventScript_Portrait2::
	setvar VAR_0x8004, 1
	goto FallarborTown_Gym_EventScript_PortraitToggle

FallarborTown_Gym_EventScript_Portrait3::
	setvar VAR_0x8004, 2
	goto FallarborTown_Gym_EventScript_PortraitToggle

FallarborTown_Gym_EventScript_PortraitToggle::
	lockall
	playse SE_SWITCH
	callnative GeistGym_TogglePortrait
	waitse
	goto_if_eq VAR_RESULT, 1, FallarborTown_Gym_EventScript_PortraitOn
	msgbox FallarborTown_Gym_Text_PortraitOff, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_Gym_EventScript_PortraitOn::
	msgbox FallarborTown_Gym_Text_PortraitOn, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Spiegelportale (M0..M7)
FallarborTown_Gym_EventScript_Mirror0::
	setvar VAR_0x8004, 0
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_Mirror1::
	setvar VAR_0x8004, 1
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_Mirror2::
	setvar VAR_0x8004, 2
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_Mirror3::
	setvar VAR_0x8004, 3
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_Mirror4::
	setvar VAR_0x8004, 4
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_Mirror5::
	setvar VAR_0x8004, 5
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_Mirror6::
	setvar VAR_0x8004, 6
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_Mirror7::
	setvar VAR_0x8004, 7
	goto FallarborTown_Gym_EventScript_MirrorWarp

FallarborTown_Gym_EventScript_MirrorWarp::
	lockall
	callnative GeistGym_ResolveMirror
	switch VAR_RESULT
	case 0, FallarborTown_Gym_EventScript_Land0
	case 1, FallarborTown_Gym_EventScript_Land1
	case 2, FallarborTown_Gym_EventScript_Land2
	case 3, FallarborTown_Gym_EventScript_Land3
	case 4, FallarborTown_Gym_EventScript_Land4
	case 5, FallarborTown_Gym_EventScript_Land5
	case 6, FallarborTown_Gym_EventScript_Land6
	case 7, FallarborTown_Gym_EventScript_Land7
	msgbox FallarborTown_Gym_Text_MirrorSealed, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

FallarborTown_Gym_EventScript_Land0::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 6, 19
	waitstate
	releaseall
	end

FallarborTown_Gym_EventScript_Land1::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 18, 19
	waitstate
	releaseall
	end

FallarborTown_Gym_EventScript_Land2::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 4, 12
	waitstate
	releaseall
	end

FallarborTown_Gym_EventScript_Land3::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 20, 12
	waitstate
	releaseall
	end

FallarborTown_Gym_EventScript_Land4::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 9, 10
	waitstate
	releaseall
	end

FallarborTown_Gym_EventScript_Land5::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 15, 10
	waitstate
	releaseall
	end

FallarborTown_Gym_EventScript_Land6::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 12, 10
	waitstate
	releaseall
	end

FallarborTown_Gym_EventScript_Land7::
	playse SE_WARP_IN
	warpteleport MAP_FALLARBOR_TOWN_GYM, 12, 5
	waitstate
	releaseall
	end

@ ---------------------------------------------------------------- Statuen & Guide
FallarborTown_Gym_EventScript_Statue::
	lockall
	goto_if_set FLAG_BADGE14_GET, FallarborTown_Gym_EventScript_StatueCertified
	msgbox FallarborTown_Gym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_Gym_EventScript_StatueCertified::
	msgbox FallarborTown_Gym_Text_StatueCertified, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE14_GET, FallarborTown_Gym_EventScript_GymGuidePost
	msgbox FallarborTown_Gym_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

FallarborTown_Gym_EventScript_GymGuidePost::
	msgbox FallarborTown_Gym_Text_GymGuidePost, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- 4 Arenatrainer
FallarborTown_Gym_EventScript_Lennart::
	trainerbattle_single TRAINER_NYX_GEISTGYM_1, FallarborTown_Gym_Text_LennartIntro, FallarborTown_Gym_Text_LennartDefeat
	msgbox FallarborTown_Gym_Text_LennartPost, MSGBOX_AUTOCLOSE
	end

FallarborTown_Gym_EventScript_Juna::
	trainerbattle_single TRAINER_NYX_GEISTGYM_2, FallarborTown_Gym_Text_JunaIntro, FallarborTown_Gym_Text_JunaDefeat
	msgbox FallarborTown_Gym_Text_JunaPost, MSGBOX_AUTOCLOSE
	end

FallarborTown_Gym_EventScript_Sami::
	trainerbattle_single TRAINER_NYX_GEISTGYM_3, FallarborTown_Gym_Text_SamiIntro, FallarborTown_Gym_Text_SamiDefeat
	msgbox FallarborTown_Gym_Text_SamiPost, MSGBOX_AUTOCLOSE
	end

FallarborTown_Gym_EventScript_Nela::
	trainerbattle_single TRAINER_NYX_GEISTGYM_4, FallarborTown_Gym_Text_NelaIntro, FallarborTown_Gym_Text_NelaDefeat
	msgbox FallarborTown_Gym_Text_NelaPost, MSGBOX_AUTOCLOSE
	end

@ ---------------------------------------------------------------- Leiter Kilian
FallarborTown_Gym_EventScript_Kilian::
	trainerbattle_single TRAINER_NYX_KILIAN, FallarborTown_Gym_Text_KilianIntro, FallarborTown_Gym_Text_KilianDefeat, FallarborTown_Gym_EventScript_KilianDefeated, NO_MUSIC
	goto_if_unset FLAG_GEISTGYM_GOT_TM, FallarborTown_Gym_EventScript_GiveTM2
	msgbox FallarborTown_Gym_Text_KilianRematch, MSGBOX_DEFAULT
	release
	end

FallarborTown_Gym_EventScript_KilianDefeated::
	message FallarborTown_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FallarborTown_Gym_Text_ExplainBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE14_GET
	call FallarborTown_Gym_EventScript_GiveTM
	msgbox FallarborTown_Gym_Text_KilianPostBattle, MSGBOX_DEFAULT
	release
	end

FallarborTown_Gym_EventScript_GiveTM::
	giveitem ITEM_TM87
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox FallarborTown_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	setflag FLAG_GEISTGYM_GOT_TM
	return

FallarborTown_Gym_EventScript_GiveTM2::
	giveitem ITEM_TM87
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox FallarborTown_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	setflag FLAG_GEISTGYM_GOT_TM
	release
	end

@ ================================================================ Texte
FallarborTown_Gym_Text_PortraitOn:
	.string "Du drehst das Ahnenporträt zur Seite.\n"
	.string "Ein kaltes Flüstern hallt durch den Saal!\p"
	.string "Die Geisterspiegel richten ihre\n"
	.string "Runen-Paare neu aus!$"

FallarborTown_Gym_Text_PortraitOff:
	.string "Das Ahnenporträt rastet wieder gerade ein.\n"
	.string "Die Spiegel kehren in ihre vorige\l"
	.string "Verbindung zurück.$"

FallarborTown_Gym_Text_MirrorSealed:
	.string "Der Nordspiegel flimmert trüb und kalt…\p"
	.string "Die Ahnenporträts im West- und Ostflügel\n"
	.string "müssen erst ausgerichtet werden!$"

FallarborTown_Gym_Text_Statue:
	.string "POKéMON-ARENA VON LAUBWECHSELFELD\n"
	.string "Leiter: KILIAN\p"
	.string "ZERTIFIZIERTE TRAINER:\n"
	.string "Noch niemand hat den\l"
	.string "Grimoire-Orden errungen.$"

FallarborTown_Gym_Text_StatueCertified:
	.string "POKéMON-ARENA VON LAUBWECHSELFELD\n"
	.string "Leiter: KILIAN\p"
	.string "ZERTIFIZIERTE TRAINER:\n"
	.string "{PLAYER}$"

FallarborTown_Gym_Text_GymGuide:
	.string "Hey, werdender Champ! Willkommen im\n"
	.string "Geisterspiegel-Herrenhaus!\p"
	.string "Leiter KILIAN ist ein Meister der\n"
	.string "GEIST-POKéMON.\p"
	.string "Jeder Spiegel bildet mit seinem\n"
	.string "gleichfarbigen Partner ein Portal!\p"
	.string "Drehe die drei Ahnenporträts in der\n"
	.string "Südhalle und den Seitenflügeln, um den\l"
	.string "Smaragd-Spiegel zu KILIAN zu öffnen!$"

FallarborTown_Gym_Text_GymGuidePost:
	.string "Unglaublich! Du hast KILIANS Spiegel-\n"
	.string "labyrinth durchschaut und den\l"
	.string "Grimoire-Orden errungen!$"

FallarborTown_Gym_Text_LennartIntro:
	.string "Siehst du deinen Schatten im Glas?\n"
	.string "Hier bewegt er sich schneller als du!$"

FallarborTown_Gym_Text_LennartDefeat:
	.string "Dein Geist bleibt klar - selbst im\n"
	.string "Spiegelkabinett!$"

FallarborTown_Gym_Text_LennartPost:
	.string "Die gleichfarbigen Spiegel gehören\n"
	.string "immer zusammen. Und das Porträt in der\l"
	.string "Mitte tauscht ihre Ziele!$"

FallarborTown_Gym_Text_JunaIntro:
	.string "Ein kühler Nebel zieht durch den\n"
	.string "Salon… Spürst du die Stimmen?$"

FallarborTown_Gym_Text_JunaDefeat:
	.string "Still geworden… Deine POKéMON haben\n"
	.string "den Nebel vertrieben.$"

FallarborTown_Gym_Text_JunaPost:
	.string "Vergiss die Porträts im Nordwest- und\n"
	.string "Nordostflügel nicht - erst beide\l"
	.string "zusammen brechen das Nord-Siegel.$"

FallarborTown_Gym_Text_SamiIntro:
	.string "Guten Abend, werter Gast! Darf ich\n"
	.string "Euch im Ballsaal einen Tanz bieten?$"

FallarborTown_Gym_Text_SamiDefeat:
	.string "Welch meisterhafte Schrittfolge!\n"
	.string "Meine Laterne verneigt sich.$"

FallarborTown_Gym_Text_SamiPost:
	.string "KILIAN wacht im nördlichen Sanktum.\n"
	.string "Wenn der Nordspiegel smaragdgrün\l"
	.string "leuchtet, steht dir der Weg offen.$"

FallarborTown_Gym_Text_NelaIntro:
	.string "Wer durch unsere Spiegel tritt, muss\n"
	.string "beweisen, dass er keine Furcht kennt!$"

FallarborTown_Gym_Text_NelaDefeat:
	.string "Beeindruckend… Nicht einmal der\n"
	.string "Hauch der Gruft erschüttert dich.$"

FallarborTown_Gym_Text_NelaPost:
	.string "KILIANS KATAPULDRA ist blitzschnell.\n"
	.string "Mach dich auf einen harten Kampf gefasst!$"

FallarborTown_Gym_Text_KilianIntro:
	.string "Willkommen in meiner Ahnengalerie,\n"
	.string "{PLAYER}.\p"
	.string "Ich bin KILIAN, der Hüter dieses\n"
	.string "Spiegel-Herrenhauses.\p"
	.string "Spiegel zeigen nicht nur, wer du bist,\n"
	.string "sondern auch, wovor du zurückschreckst.\p"
	.string "Lass uns sehen, ob dein Bund mit deinen\n"
	.string "POKéMON die Schatten überdauert!$"

FallarborTown_Gym_Text_KilianDefeat:
	.string "Bemerkenswert… Das Siegel leuchtet\n"
	.string "für dich, {PLAYER}!$"

FallarborTown_Gym_Text_ReceivedBadge:
	.string "{PLAYER} erhält den GRIMOIRE-ORDEN\n"
	.string "von KILIAN!$"

FallarborTown_Gym_Text_ExplainBadge:
	.string "Der GRIMOIRE-ORDEN bezeugt, dass du\n"
	.string "die Geheimnisse der Geisterspiegel\l"
	.string "gemeistert hast.\p"
	.string "Nimm außerdem dieses Vermächtnis\n"
	.string "meines Hauses an.$"

FallarborTown_Gym_Text_ExplainTM:
	.string "TM87 enthält PHANTOMKRAFT.\n"
	.string "Dein POKéMON verschwindet kurzzeitig\l"
	.string "zwischen den Welten und schlägt dann\l"
	.string "durch jeden Schutz hindurch zu!$"

FallarborTown_Gym_Text_KilianPostBattle:
	.string "Du gehst deinen Weg unbeirrt durch\n"
	.string "Licht und Schatten.\p"
	.string "Die Portale dieses Hauses stehen dir\n"
	.string "jederzeit wieder offen, {PLAYER}.$"

FallarborTown_Gym_Text_KilianRematch:
	.string "Die Spiegel flüstern noch immer von\n"
	.string "unserem Kampf, {PLAYER}.\p"
	.string "Trage den GRIMOIRE-ORDEN mit Stolz!$"
