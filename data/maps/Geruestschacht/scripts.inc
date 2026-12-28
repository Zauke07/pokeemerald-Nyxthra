@ Nyxthra: DPPt-Minen-Hoehle Variante C - Geruestschacht
Geruestschacht_MapScripts::
	.byte 0

Geruestschacht_EventScript_Sign::
	msgbox Geruestschacht_Text_Sign, MSGBOX_SIGN
	end

Geruestschacht_EventScript_Lever::
	lockall
	playse SE_SWITCH
	waitse
	compare VAR_TEMP_0, 0
	goto_if_eq Geruestschacht_EventScript_Lever_Reverse
	setvar VAR_TEMP_0, 0
	setmetatile 13, 12, 0x20D, FALSE
	setmetatile 14, 12, 0x20D, FALSE
	setmetatile 15, 12, 0x20D, FALSE
	setmetatile 16, 12, 0x20D, FALSE
	setmetatile 17, 12, 0x20D, FALSE
	setmetatile 18, 12, 0x20D, FALSE
	setmetatile 19, 12, 0x20D, FALSE
	setmetatile 20, 12, 0x20D, FALSE
	setmetatile 21, 12, 0x20D, FALSE
	setmetatile 22, 12, 0x20D, FALSE
	setmetatile 23, 12, 0x20F, FALSE
	setmetatile 13, 14, 0x20E, FALSE
	setmetatile 14, 14, 0x20E, FALSE
	setmetatile 15, 14, 0x20E, FALSE
	setmetatile 16, 14, 0x20E, FALSE
	setmetatile 17, 14, 0x20E, FALSE
	setmetatile 18, 14, 0x20E, FALSE
	setmetatile 19, 14, 0x20E, FALSE
	setmetatile 20, 14, 0x20E, FALSE
	setmetatile 21, 14, 0x20E, FALSE
	setmetatile 22, 14, 0x20E, FALSE
	setmetatile 23, 14, 0x20F, FALSE
	setmetatile 14, 16, 0x20D, FALSE
	setmetatile 15, 16, 0x20D, FALSE
	setmetatile 16, 16, 0x20D, FALSE
	setmetatile 17, 16, 0x20D, FALSE
	setmetatile 18, 16, 0x20D, FALSE
	setmetatile 19, 16, 0x20D, FALSE
	setmetatile 20, 16, 0x20D, FALSE
	setmetatile 21, 16, 0x20D, FALSE
	setmetatile 22, 16, 0x20D, FALSE
	setmetatile 23, 16, 0x20D, FALSE
	setmetatile 15, 27, 0x20D, FALSE
	setmetatile 16, 27, 0x20D, FALSE
	setmetatile 17, 27, 0x20D, FALSE
	setmetatile 18, 27, 0x20D, FALSE
	setmetatile 19, 27, 0x20D, FALSE
	setmetatile 20, 27, 0x20D, FALSE
	setmetatile 21, 27, 0x20D, FALSE
	setmetatile 22, 27, 0x20D, FALSE
	setmetatile 13, 18, 0x211, TRUE
	setmetatile 20, 18, 0x211, TRUE
	special DrawWholeMapView
	msgbox Geruestschacht_Text_LeverNormal, MSGBOX_DEFAULT
	releaseall
	end

Geruestschacht_EventScript_Lever_Reverse:
	setvar VAR_TEMP_0, 1
	setmetatile 13, 12, 0x20E, FALSE
	setmetatile 14, 12, 0x20E, FALSE
	setmetatile 15, 12, 0x20E, FALSE
	setmetatile 16, 12, 0x20E, FALSE
	setmetatile 17, 12, 0x20E, FALSE
	setmetatile 18, 12, 0x20E, FALSE
	setmetatile 19, 12, 0x20E, FALSE
	setmetatile 20, 12, 0x20E, FALSE
	setmetatile 21, 12, 0x20E, FALSE
	setmetatile 22, 12, 0x20E, FALSE
	setmetatile 23, 12, 0x210, FALSE
	setmetatile 13, 14, 0x20D, FALSE
	setmetatile 14, 14, 0x20D, FALSE
	setmetatile 15, 14, 0x20D, FALSE
	setmetatile 16, 14, 0x20D, FALSE
	setmetatile 17, 14, 0x20D, FALSE
	setmetatile 18, 14, 0x20D, FALSE
	setmetatile 19, 14, 0x20D, FALSE
	setmetatile 20, 14, 0x20D, FALSE
	setmetatile 21, 14, 0x20D, FALSE
	setmetatile 22, 14, 0x20D, FALSE
	setmetatile 23, 14, 0x210, FALSE
	setmetatile 14, 16, 0x20E, FALSE
	setmetatile 15, 16, 0x20E, FALSE
	setmetatile 16, 16, 0x20E, FALSE
	setmetatile 17, 16, 0x20E, FALSE
	setmetatile 18, 16, 0x20E, FALSE
	setmetatile 19, 16, 0x20E, FALSE
	setmetatile 20, 16, 0x20E, FALSE
	setmetatile 21, 16, 0x20E, FALSE
	setmetatile 22, 16, 0x20E, FALSE
	setmetatile 23, 16, 0x20E, FALSE
	setmetatile 15, 27, 0x20E, FALSE
	setmetatile 16, 27, 0x20E, FALSE
	setmetatile 17, 27, 0x20E, FALSE
	setmetatile 18, 27, 0x20E, FALSE
	setmetatile 19, 27, 0x20E, FALSE
	setmetatile 20, 27, 0x20E, FALSE
	setmetatile 21, 27, 0x20E, FALSE
	setmetatile 22, 27, 0x20E, FALSE
	setmetatile 13, 18, 0x212, TRUE
	setmetatile 20, 18, 0x212, TRUE
	special DrawWholeMapView
	msgbox Geruestschacht_Text_LeverReversed, MSGBOX_DEFAULT
	releaseall
	end

@ -------------------------------------------------------------------------
@ 6 Minen- & Werft-Trainer (Tjark, Ole, Rieke, Enno, Svea, Hannes)
@ -------------------------------------------------------------------------
Geruestschacht_EventScript_Tjark::
	trainerbattle_single TRAINER_NYX_MINE_1, Geruestschacht_Text_TjarkIntro, Geruestschacht_Text_TjarkDefeat
	msgbox Geruestschacht_Text_TjarkPostBattle, MSGBOX_AUTOCLOSE
	end

Geruestschacht_EventScript_Ole::
	trainerbattle_single TRAINER_NYX_MINE_2, Geruestschacht_Text_OleIntro, Geruestschacht_Text_OleDefeat
	msgbox Geruestschacht_Text_OlePostBattle, MSGBOX_AUTOCLOSE
	end

Geruestschacht_EventScript_Rieke::
	trainerbattle_single TRAINER_NYX_MINE_3, Geruestschacht_Text_RiekeIntro, Geruestschacht_Text_RiekeDefeat
	msgbox Geruestschacht_Text_RiekePostBattle, MSGBOX_AUTOCLOSE
	end

Geruestschacht_EventScript_Enno::
	trainerbattle_single TRAINER_NYX_MINE_4, Geruestschacht_Text_EnnoIntro, Geruestschacht_Text_EnnoDefeat
	msgbox Geruestschacht_Text_EnnoPostBattle, MSGBOX_AUTOCLOSE
	end

Geruestschacht_EventScript_Svea::
	trainerbattle_single TRAINER_NYX_MINE_5, Geruestschacht_Text_SveaIntro, Geruestschacht_Text_SveaDefeat
	msgbox Geruestschacht_Text_SveaPostBattle, MSGBOX_AUTOCLOSE
	end

Geruestschacht_EventScript_Hannes::
	trainerbattle_single TRAINER_NYX_MINE_6, Geruestschacht_Text_HannesIntro, Geruestschacht_Text_HannesDefeat
	msgbox Geruestschacht_Text_HannesPostBattle, MSGBOX_AUTOCLOSE
	end

@ -------------------------------------------------------------------------
@ Texte (Deutsch, sauber umgebrochen)
@ -------------------------------------------------------------------------
Geruestschacht_Text_Sign:
	.string "GERÜSTSCHACHT - Erz- & Förderbau\n"
	.string "Helmpflicht! Die beiden Hebel im\l"
	.string "Leitstand kehren die Bänder um.$"

Geruestschacht_Text_LeverNormal:
	.string "Klack! Der Hebel rastet ein.\n"
	.string "Die Förderbänder laufen wieder\l"
	.string "in ihrer normalen Richtung!$"

Geruestschacht_Text_LeverReversed:
	.string "Klack! Der Hebel schaltet um.\n"
	.string "Alle Förderbänder im Schacht\l"
	.string "laufen jetzt rückwärts!$"

Geruestschacht_Text_TjarkIntro:
	.string "Halt, ohne Schutzhelm kommt hier\n"
	.string "keiner zwischen die Gerüste!\p"
	.string "Zeig mir erst, ob dein Team\n"
	.string "hart genug für den Schacht ist!$"

Geruestschacht_Text_TjarkDefeat:
	.string "Alle Achtung! Dein Team hält\n"
	.string "mehr aus als unsere Stahlträger!$"

Geruestschacht_Text_TjarkPostBattle:
	.string "Wir stützen hier den ganzen\n"
	.string "Seitenstollen mit Baugerüsten.\p"
	.string "Unten in der Erzkammer glitzern\n"
	.string "seltene Kristalle - schau sie\l"
	.string "dir ruhig an!$"

Geruestschacht_Text_OleIntro:
	.string "Von hier oben auf der Kranbühne\n"
	.string "habe ich jeden Förderkorb im Blick!\p"
	.string "Lust auf eine kleine Pause\n"
	.string "mit einem ordentlichen Kampf?$"

Geruestschacht_Text_OleDefeat:
	.string "Uff, mein Kran wackelt!\n"
	.string "Das war ein schwerer Treffer!$"

Geruestschacht_Text_OlePostBattle:
	.string "Die Bohrmaschine nebenan fräst\n"
	.string "sich jeden Tag tiefer in das\l"
	.string "Gestein. Ein Höllenlärm!$"

Geruestschacht_Text_RiekeIntro:
	.string "Funkenflug voraus! Ich schweiße\n"
	.string "gerade die Bohrmaschine nach.\p"
	.string "Wenn du nicht zurückweichst,\n"
	.string "heize ich dir richtig ein!$"

Geruestschacht_Text_RiekeDefeat:
	.string "Autsch, mein Brenner ist aus!\n"
	.string "Du brennst ja noch heißer!$"

Geruestschacht_Text_RiekePostBattle:
	.string "Gute Schweißnähte halten ewig -\n"
	.string "genau wie das Band zwischen\l"
	.string "einem Trainer und seinen Pokémon!$"

Geruestschacht_Text_EnnoIntro:
	.string "Willkommen am Band-Leitstand!\n"
	.string "Mit meiner Laterne lotse ich\l"
	.string "jede Lore sicher durch den Schacht.\p"
	.string "Lass uns sehen, ob du auch\n"
	.string "im Kampf den Kurs hältst!$"

Geruestschacht_Text_EnnoDefeat:
	.string "Vom Kurs abgekommen!\n"
	.string "Da hilft selbst meine Laterne nicht.$"

Geruestschacht_Text_EnnoPostBattle:
	.string "Probier die beiden roten Hebel\n"
	.string "neben mir aus! Sie kehren alle\l"
	.string "Förderbänder im Schacht um.$"

Geruestschacht_Text_SveaIntro:
	.string "Klang, klack, nietfest! Ich\n"
	.string "prüfe hier den Erzbrecher und\l"
	.string "das untere Förderband.\p"
	.string "Mal sehen, ob deine Strategie\n"
	.string "genauso sauber verschraubt ist!$"

Geruestschacht_Text_SveaDefeat:
	.string "Da hat sich bei mir wohl eine\n"
	.string "Schraube gelockert!$"

Geruestschacht_Text_SveaPostBattle:
	.string "Das untere Band führt direkt\n"
	.string "hinter das Stahlgerüst - dort\l"
	.string "haben wir ein Fundstück abgelegt!$"

Geruestschacht_Text_HannesIntro:
	.string "Du hast es bis ganz nach unten\n"
	.string "in meine Erzkammer geschafft!\p"
	.string "Aus diesen blauen und roten\n"
	.string "Kristallen schmiede ich Stahl\l"
	.string "für die gesamte Werft.\p"
	.string "Zeig mir, ob dein Team dem\n"
	.string "Hammer des Schmieds standhält!$"

Geruestschacht_Text_HannesDefeat:
	.string "Haha! Reiner, gehärteter Stahl!\n"
	.string "Mein Amboss zittert noch!$"

Geruestschacht_Text_HannesPostBattle:
	.string "Du kämpfst mit echtem Feuer.\n"
	.string "Nimm ruhig mit, was du hier\l"
	.string "zwischen den Kristallen findest -\l"
	.string "du hast es dir verdient!$"
