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

@ =====================================================================
@ Nyxthra: Story-Verzweigung Entscheidung 3 - "Die Mine"
@ Vorarbeiter (10,3) und Ueberlaeufer (17,3) am Eingang, Cipher-Aufseher
@ (17,33) in der Erzkammer des Geruestschachts.
@ Wahl in Bits 4-5 von VAR_NYX_STORY_CHOICES:
@ 0 offen, 1 A (Mit den Arbeitern), 2 B (Mit dem Ueberlaeufer), 3 C (Ueber die Maschinen).
@ FLAG_NYX_STORY_N3_DONE 0x2A3, FLAG_NYX_STORY_N3_REWARD 0x2A4,
@ FLAG_NYX_STORY_N3_CLEARED 0x2A5, FLAG_NYX_STORY_N3_DEVON_GIFT 0x2A6.
@ Boss: TRAINER_NYX_MINE_CIPHER (TRAINER_NYX_FIRST + 37, Besiegt-Bit in VAR_NYX_TRAINER_BITS).
@ Alte Spielstaende: Die drei NPCs haengen am Ende der Objektliste, alle
@ Flags sind neu und unbenutzt - nichts verschiebt sich.
@ =====================================================================

@ ---------------------------------------------------------------------
@ Vorarbeiter
@ ---------------------------------------------------------------------
Geruestschacht_EventScript_Vorarbeiter::
	lock
	faceplayer
	goto_if_unset FLAG_NYX_STORY_N3_DONE, Geruestschacht_EventScript_VorarbeiterIntro
	goto_if_unset FLAG_NYX_STORY_N3_REWARD, Geruestschacht_EventScript_StoryN3Reward
	goto_if_set FLAG_NYX_STORY_N3_CLEARED, Geruestschacht_EventScript_VorarbeiterCleared
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_eq VAR_RESULT, 2, Geruestschacht_EventScript_VorarbeiterAfterB
	goto_if_eq VAR_RESULT, 3, Geruestschacht_EventScript_VorarbeiterAfterC
	msgbox Geruestschacht_Text_VorarbeiterAfterA, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_VorarbeiterAfterCommon

Geruestschacht_EventScript_VorarbeiterAfterB::
	msgbox Geruestschacht_Text_VorarbeiterAfterB, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_VorarbeiterAfterCommon

Geruestschacht_EventScript_VorarbeiterAfterC::
	msgbox Geruestschacht_Text_VorarbeiterAfterC, MSGBOX_DEFAULT

Geruestschacht_EventScript_VorarbeiterAfterCommon::
	call Geruestschacht_EventScript_StoryN3DevonGift
	call Geruestschacht_EventScript_StoryN3HealCheck
	release
	end

Geruestschacht_EventScript_VorarbeiterIntro::
	msgbox Geruestschacht_Text_VorarbeiterIntro, MSGBOX_DEFAULT
	@ Entscheidung 1, Weg A: Devon vertraut dir und hat Ausruestung geschickt.
	call Route111_EventScript_StoryReadNode1
	goto_if_ne VAR_RESULT, 1, Geruestschacht_EventScript_VorarbeiterIntroN2
	msgbox Geruestschacht_Text_VorarbeiterN1A, MSGBOX_DEFAULT
Geruestschacht_EventScript_VorarbeiterIntroN2::
	@ Entscheidung 2, Weg B: Warren und Lyra haben Bescheid gegeben.
	call Route111_EventScript_StoryReadNode2
	goto_if_ne VAR_RESULT, 2, Geruestschacht_EventScript_VorarbeiterIntroAsk
	msgbox Geruestschacht_Text_VorarbeiterN2B, MSGBOX_DEFAULT
Geruestschacht_EventScript_VorarbeiterIntroAsk::
	msgbox Geruestschacht_Text_VorarbeiterAsk, MSGBOX_DEFAULT
Geruestschacht_EventScript_VorarbeiterChoice::
	multichoice 0, 0, MULTI_NYX_STORY_MINE, FALSE
	switch VAR_RESULT
	case 0, Geruestschacht_EventScript_StoryN3ChoiceA
	case 1, Geruestschacht_EventScript_StoryN3ChoiceB
	case 2, Geruestschacht_EventScript_StoryN3ChoiceC
	goto Geruestschacht_EventScript_VorarbeiterAskAgain   @ B-Taste: nochmal fragen, nichts wird gespeichert

Geruestschacht_EventScript_VorarbeiterAskAgain::
	msgbox Geruestschacht_Text_VorarbeiterAskAgain, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_VorarbeiterChoice

@ A: Mit den Arbeitern.
Geruestschacht_EventScript_StoryN3ChoiceA::
	msgbox Geruestschacht_Text_StoryN3ChoiceA, MSGBOX_DEFAULT
	setvar VAR_0x8006, 1
	goto Geruestschacht_EventScript_StoryN3ChoiceDone

@ B: Mit dem Ueberlaeufer. Wer bei Entscheidung 1 die Unterlagen kopiert hat
@ (Weg C), macht ihn misstrauisch.
Geruestschacht_EventScript_StoryN3ChoiceB::
	msgbox Geruestschacht_Text_StoryN3ChoiceB, MSGBOX_DEFAULT
	call Route111_EventScript_StoryReadNode1
	goto_if_ne VAR_RESULT, 3, Geruestschacht_EventScript_StoryN3ChoiceB_End
	msgbox Geruestschacht_Text_StoryN3ChoiceB_N1C, MSGBOX_DEFAULT
Geruestschacht_EventScript_StoryN3ChoiceB_End::
	setvar VAR_0x8006, 2
	goto Geruestschacht_EventScript_StoryN3ChoiceDone

@ C: Ueber die Maschinen.
Geruestschacht_EventScript_StoryN3ChoiceC::
	msgbox Geruestschacht_Text_StoryN3ChoiceC, MSGBOX_DEFAULT
	setvar VAR_0x8006, 3

Geruestschacht_EventScript_StoryN3ChoiceDone::
	call Geruestschacht_EventScript_StoryWriteNode3
	setflag FLAG_NYX_STORY_N3_DONE
	goto Geruestschacht_EventScript_StoryN3Reward

@ Belohnung je Weg. Ist der Beutel voll, bleibt sie offen und wird beim
@ naechsten Ansprechen nachgereicht.
Geruestschacht_EventScript_StoryN3Reward::
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_eq VAR_RESULT, 2, Geruestschacht_EventScript_StoryN3RewardB
	goto_if_eq VAR_RESULT, 3, Geruestschacht_EventScript_StoryN3RewardC
	checkitemspace ITEM_METAL_COAT, 1
	goto_if_eq VAR_RESULT, FALSE, Geruestschacht_EventScript_StoryN3RewardBagFull
	msgbox Geruestschacht_Text_StoryN3RewardA, MSGBOX_DEFAULT
	giveitem ITEM_METAL_COAT
	goto Geruestschacht_EventScript_StoryN3RewardGiven

Geruestschacht_EventScript_StoryN3RewardB::
	checkitemspace ITEM_UPGRADE, 1
	goto_if_eq VAR_RESULT, FALSE, Geruestschacht_EventScript_StoryN3RewardBagFull
	msgbox Geruestschacht_Text_StoryN3RewardB, MSGBOX_DEFAULT
	giveitem ITEM_UPGRADE
	goto Geruestschacht_EventScript_StoryN3RewardGiven

Geruestschacht_EventScript_StoryN3RewardC::
	checkitemspace ITEM_DUBIOUS_DISC, 1
	goto_if_eq VAR_RESULT, FALSE, Geruestschacht_EventScript_StoryN3RewardBagFull
	msgbox Geruestschacht_Text_StoryN3RewardC, MSGBOX_DEFAULT
	giveitem ITEM_DUBIOUS_DISC

Geruestschacht_EventScript_StoryN3RewardGiven::
	setflag FLAG_NYX_STORY_N3_REWARD
	goto_if_set FLAG_NYX_STORY_N3_CLEARED, Geruestschacht_EventScript_VorarbeiterClearedAfter
	call Geruestschacht_EventScript_StoryN3DevonGift
	call Geruestschacht_EventScript_StoryN3HealCheck
	release
	end

Geruestschacht_EventScript_StoryN3RewardBagFull::
	msgbox Geruestschacht_Text_StoryN3RewardBagFull, MSGBOX_DEFAULT
	release
	end

@ Nach der Befreiung: Dank, Weg-Rueckblick, Heilung.
Geruestschacht_EventScript_VorarbeiterCleared::
	msgbox Geruestschacht_Text_VorarbeiterCleared, MSGBOX_DEFAULT
Geruestschacht_EventScript_VorarbeiterClearedAfter::
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_eq VAR_RESULT, 2, Geruestschacht_EventScript_VorarbeiterClearedB
	goto_if_eq VAR_RESULT, 3, Geruestschacht_EventScript_VorarbeiterClearedC
	msgbox Geruestschacht_Text_VorarbeiterClearedA, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_VorarbeiterClearedCommon
Geruestschacht_EventScript_VorarbeiterClearedB::
	msgbox Geruestschacht_Text_VorarbeiterClearedB, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_VorarbeiterClearedCommon
Geruestschacht_EventScript_VorarbeiterClearedC::
	msgbox Geruestschacht_Text_VorarbeiterClearedC, MSGBOX_DEFAULT
Geruestschacht_EventScript_VorarbeiterClearedCommon::
	call Geruestschacht_EventScript_StoryN3DevonGift
	msgbox Geruestschacht_Text_VorarbeiterClearedHeal, MSGBOX_DEFAULT
	call Geruestschacht_EventScript_StoryN3Heal
	release
	end

@ Entscheidung 1, Weg A: Devon-Unterstuetzung (Top-Beleber), einmalig.
Geruestschacht_EventScript_StoryN3DevonGift::
	goto_if_set FLAG_NYX_STORY_N3_DEVON_GIFT, Geruestschacht_EventScript_StoryN3DevonGiftEnd
	call Route111_EventScript_StoryReadNode1
	goto_if_ne VAR_RESULT, 1, Geruestschacht_EventScript_StoryN3DevonGiftEnd
	checkitemspace ITEM_MAX_REVIVE, 1
	goto_if_eq VAR_RESULT, FALSE, Geruestschacht_EventScript_StoryN3DevonGiftBagFull
	msgbox Geruestschacht_Text_DevonGift, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	setflag FLAG_NYX_STORY_N3_DEVON_GIFT
	return
Geruestschacht_EventScript_StoryN3DevonGiftBagFull::
	msgbox Geruestschacht_Text_DevonGiftBagFull, MSGBOX_DEFAULT
Geruestschacht_EventScript_StoryN3DevonGiftEnd::
	return

@ Heilung auf Wunsch der Arbeiter: nach Weg A, nach Entscheidung 2 Weg B
@ (Warren & Lyra haben Vorraete dagelassen) oder nach der Befreiung.
Geruestschacht_EventScript_StoryN3HealCheck::
	goto_if_set FLAG_NYX_STORY_N3_CLEARED, Geruestschacht_EventScript_StoryN3HealWorkers
	goto_if_unset FLAG_NYX_STORY_N3_DONE, Geruestschacht_EventScript_StoryN3HealCheckEnd
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_eq VAR_RESULT, 1, Geruestschacht_EventScript_StoryN3HealWorkers
	call Route111_EventScript_StoryReadNode2
	goto_if_eq VAR_RESULT, 2, Geruestschacht_EventScript_StoryN3HealN2B
Geruestschacht_EventScript_StoryN3HealCheckEnd::
	return

Geruestschacht_EventScript_StoryN3HealWorkers::
	msgbox Geruestschacht_Text_HealWorkers, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_StoryN3Heal

Geruestschacht_EventScript_StoryN3HealN2B::
	msgbox Geruestschacht_Text_HealN2B, MSGBOX_DEFAULT

Geruestschacht_EventScript_StoryN3Heal::
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox Geruestschacht_Text_HealDone, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------------
@ Ueberlaeufer
@ ---------------------------------------------------------------------
Geruestschacht_EventScript_Ueberlaeufer::
	lock
	faceplayer
	goto_if_set FLAG_NYX_STORY_N3_CLEARED, Geruestschacht_EventScript_UeberlaeuferCleared
	goto_if_unset FLAG_NYX_STORY_N3_DONE, Geruestschacht_EventScript_UeberlaeuferBefore
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_eq VAR_RESULT, 2, Geruestschacht_EventScript_UeberlaeuferAfterB
	msgbox Geruestschacht_Text_UeberlaeuferNotChosen, MSGBOX_DEFAULT
	release
	end

Geruestschacht_EventScript_UeberlaeuferBefore::
	msgbox Geruestschacht_Text_UeberlaeuferBefore, MSGBOX_DEFAULT
	call Route111_EventScript_StoryReadNode1
	goto_if_ne VAR_RESULT, 3, Geruestschacht_EventScript_UeberlaeuferBeforeEnd
	msgbox Geruestschacht_Text_UeberlaeuferN1C, MSGBOX_DEFAULT
Geruestschacht_EventScript_UeberlaeuferBeforeEnd::
	release
	end

Geruestschacht_EventScript_UeberlaeuferAfterB::
	msgbox Geruestschacht_Text_UeberlaeuferAfterB, MSGBOX_DEFAULT
	call Route111_EventScript_StoryReadNode1
	goto_if_ne VAR_RESULT, 3, Geruestschacht_EventScript_UeberlaeuferAfterBEnd
	msgbox Geruestschacht_Text_UeberlaeuferAfterB_N1C, MSGBOX_DEFAULT
Geruestschacht_EventScript_UeberlaeuferAfterBEnd::
	release
	end

Geruestschacht_EventScript_UeberlaeuferCleared::
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_ne VAR_RESULT, 2, Geruestschacht_EventScript_UeberlaeuferClearedOther
	msgbox Geruestschacht_Text_UeberlaeuferClearedB, MSGBOX_DEFAULT
	release
	end
Geruestschacht_EventScript_UeberlaeuferClearedOther::
	msgbox Geruestschacht_Text_UeberlaeuferClearedOther, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ Cipher-Aufseher in der Erzkammer
@ ---------------------------------------------------------------------
Geruestschacht_EventScript_Aufseher::
	lock
	faceplayer
	goto_if_set FLAG_NYX_STORY_N3_CLEARED, Geruestschacht_EventScript_AufseherCleared
	goto_if_unset FLAG_NYX_STORY_N3_DONE, Geruestschacht_EventScript_AufseherBeforeChoice
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_eq VAR_RESULT, 2, Geruestschacht_EventScript_AufseherPathB
	goto_if_eq VAR_RESULT, 3, Geruestschacht_EventScript_AufseherPathC
	msgbox Geruestschacht_Text_AufseherPathA, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_AufseherBattle
Geruestschacht_EventScript_AufseherPathB::
	msgbox Geruestschacht_Text_AufseherPathB, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_AufseherBattle
Geruestschacht_EventScript_AufseherPathC::
	msgbox Geruestschacht_Text_AufseherPathC, MSGBOX_DEFAULT
	goto Geruestschacht_EventScript_AufseherBattle

Geruestschacht_EventScript_AufseherBeforeChoice::
	msgbox Geruestschacht_Text_AufseherBeforeChoice, MSGBOX_DEFAULT
	release
	end

Geruestschacht_EventScript_AufseherBattle::
	@ Entscheidung 2, Weg C: Cipher hat den angezapften Sender bemerkt.
	call Route111_EventScript_StoryReadNode2
	goto_if_ne VAR_RESULT, 3, Geruestschacht_EventScript_AufseherBattleStart
	msgbox Geruestschacht_Text_AufseherN2C, MSGBOX_DEFAULT
Geruestschacht_EventScript_AufseherBattleStart::
	@ Entscheidung 2, Weg A: Das beruhigte Absol beobachtet die Erzkammer.
	call Route111_EventScript_StoryReadNode2
	goto_if_ne VAR_RESULT, 1, Geruestschacht_EventScript_AufseherBattleGo
	msgbox Geruestschacht_Text_AufseherN2A, MSGBOX_DEFAULT
Geruestschacht_EventScript_AufseherBattleGo::
	trainerbattle_single TRAINER_NYX_MINE_CIPHER, Geruestschacht_Text_AufseherIntro, Geruestschacht_Text_AufseherDefeat
	msgbox Geruestschacht_Text_AufseherBeaten, MSGBOX_DEFAULT
	msgbox Geruestschacht_Text_AufseherClue, MSGBOX_DEFAULT
	setflag FLAG_NYX_STORY_N3_CLEARED
	msgbox Geruestschacht_Text_AufseherFreed, MSGBOX_DEFAULT
	release
	end

Geruestschacht_EventScript_AufseherCleared::
	msgbox Geruestschacht_Text_AufseherCleared, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ Bit-Helfer fuer VAR_NYX_STORY_CHOICES
@ ---------------------------------------------------------------------
@ Liefert Entscheidung 3 (Bits 4-5 von VAR_NYX_STORY_CHOICES) in VAR_RESULT.
Geruestschacht_EventScript_StoryReadNode3::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
	setvar VAR_0x8008, 0
Geruestschacht_EventScript_StoryReadNode3Div::
	goto_if_lt VAR_0x8007, 16, Geruestschacht_EventScript_StoryReadNode3Mod
	subvar VAR_0x8007, 16
	addvar VAR_0x8008, 1
	goto Geruestschacht_EventScript_StoryReadNode3Div
Geruestschacht_EventScript_StoryReadNode3Mod::
Geruestschacht_EventScript_StoryReadNode3ModLoop::
	goto_if_lt VAR_0x8008, 4, Geruestschacht_EventScript_StoryReadNode3Done
	subvar VAR_0x8008, 4
	goto Geruestschacht_EventScript_StoryReadNode3ModLoop
Geruestschacht_EventScript_StoryReadNode3Done::
	copyvar VAR_RESULT, VAR_0x8008
	return

@ Schreibt VAR_0x8006 (1 = A, 2 = B, 3 = C) in die Bits 4-5 von
@ VAR_NYX_STORY_CHOICES. Bits 0-3 (Entscheidungen 1 und 2) und 6-7 bleiben erhalten.
Geruestschacht_EventScript_StoryWriteNode3::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
	setvar VAR_0x8008, 0
Geruestschacht_EventScript_StoryWriteNode3Div::
	goto_if_lt VAR_0x8007, 16, Geruestschacht_EventScript_StoryWriteNode3Low
	subvar VAR_0x8007, 16
	addvar VAR_0x8008, 1
	goto Geruestschacht_EventScript_StoryWriteNode3Div
Geruestschacht_EventScript_StoryWriteNode3Low::
	copyvar VAR_0x8009, VAR_0x8007          @ Bits 0-3
	setvar VAR_0x8005, 0
Geruestschacht_EventScript_StoryWriteNode3High::
	goto_if_lt VAR_0x8008, 4, Geruestschacht_EventScript_StoryWriteNode3Combine
	subvar VAR_0x8008, 4
	addvar VAR_0x8005, 1                    @ Bits 6-7
	goto Geruestschacht_EventScript_StoryWriteNode3High
Geruestschacht_EventScript_StoryWriteNode3Combine::
	copyvar VAR_NYX_STORY_CHOICES, VAR_0x8009
	goto_if_eq VAR_0x8006, 2, Geruestschacht_EventScript_StoryWriteNode3B
	goto_if_eq VAR_0x8006, 3, Geruestschacht_EventScript_StoryWriteNode3C
	addvar VAR_NYX_STORY_CHOICES, 16
	goto Geruestschacht_EventScript_StoryWriteNode3Upper
Geruestschacht_EventScript_StoryWriteNode3B::
	addvar VAR_NYX_STORY_CHOICES, 32
	goto Geruestschacht_EventScript_StoryWriteNode3Upper
Geruestschacht_EventScript_StoryWriteNode3C::
	addvar VAR_NYX_STORY_CHOICES, 48
Geruestschacht_EventScript_StoryWriteNode3Upper::
	goto_if_eq VAR_0x8005, 0, Geruestschacht_EventScript_StoryWriteNode3Done
	addvar VAR_NYX_STORY_CHOICES, 64
	subvar VAR_0x8005, 1
	goto Geruestschacht_EventScript_StoryWriteNode3Upper
Geruestschacht_EventScript_StoryWriteNode3Done::
	return

@ ---------------------------------------------------------------------
@ Texte
@ ---------------------------------------------------------------------
Geruestschacht_Text_VorarbeiterIntro:
	.string "VORARBEITER: Pst! Nicht so laut.\n"
	.string "Seit ein paar Tagen haben Leute von\l"
	.string "CIPHER den Gerüstschacht besetzt.\p"
	.string "Sie zwingen uns Arbeiter, NYX-\n"
	.string "Kristalle für ihre Crypto-Pokémon\l"
	.string "zu fördern. Wer sich weigert, wird\l"
	.string "weggesperrt.\p"
	.string "Unten in der Erzkammer steht ihr\n"
	.string "AUFSEHER und bewacht die Lieferung.$"

Geruestschacht_Text_VorarbeiterN1A:
	.string "VORARBEITER: Moment … Du kommst von\n"
	.string "DEVON, oder? Man hat uns Bescheid\l"
	.string "gegeben, dass wir dir trauen können.\p"
	.string "DEVON hat heimlich Ausrüstung für\n"
	.string "dich hier abstellen lassen.$"

Geruestschacht_Text_VorarbeiterN2B:
	.string "VORARBEITER: Und WARREN und LYRA\n"
	.string "haben uns vorgewarnt, dass jemand\l"
	.string "kommt, der gegen die Herzsperre\l"
	.string "kämpft.\p"
	.string "Sie haben Heilmittel für dich\n"
	.string "dagelassen.$"

Geruestschacht_Text_VorarbeiterAsk:
	.string "VORARBEITER: Allein kommen wir hier\n"
	.string "nicht raus. Wie willst du vorgehen?$"

Geruestschacht_Text_VorarbeiterAskAgain:
	.string "VORARBEITER: Überleg es dir in Ruhe.\n"
	.string "Aber überleg nicht zu lange.$"

Geruestschacht_Text_StoryN3ChoiceA:
	.string "{PLAYER}: Wir machen das zusammen.\n"
	.string "Sagt den Arbeitern Bescheid!\p"
	.string "VORARBEITER: Endlich jemand, der\n"
	.string "uns zuhört! Die Leute kennen jeden\l"
	.string "Stollen und jedes Versteck.\p"
	.string "Wir lenken die Wachen ab und halten\n"
	.string "dir den Weg zur Erzkammer frei.$"

Geruestschacht_Text_StoryN3ChoiceB:
	.string "Du winkst den Rocket-Rüpel heran,\n"
	.string "der abseits bei den Kisten steht.\p"
	.string "ÜBERLÄUFER: Kluge Wahl. Ich hab die\n"
	.string "Herzsperre-Versuche satt. Hier sind\l"
	.string "die Codes für die Maschinen und die\l"
	.string "Wachpläne des AUFSEHERS.$"

Geruestschacht_Text_StoryN3ChoiceB_N1C:
	.string "ÜBERLÄUFER: Moment mal … Dein\n"
	.string "Gesicht kenne ich. Du hast DEVON\l"
	.string "auch schon ausgetrickst, stimmt's?\p"
	.string "Ich helfe dir. Aber ich behalte\n"
	.string "dich im Auge.$"

Geruestschacht_Text_StoryN3ChoiceC:
	.string "{PLAYER}: Ich gehe allein. Über die\n"
	.string "Förderbänder und die Hebel.\p"
	.string "VORARBEITER: Mutig. Oder verrückt.\n"
	.string "Pass auf die Bandsteuerung auf.\p"
	.string "Du studierst die Schaltpulte und\n"
	.string "notierst, wie sich CIPHERs\l"
	.string "Förderanlage umsteuern lässt.$"

Geruestschacht_Text_StoryN3RewardA:
	.string "VORARBEITER: Die Arbeiter haben das\n"
	.string "hier für dich gesammelt. Und wenn\l"
	.string "dein Team müde ist, päppeln wir es\l"
	.string "jederzeit wieder auf.$"

Geruestschacht_Text_StoryN3RewardB:
	.string "VORARBEITER: Der Rüpel hat das hier\n"
	.string "für dich bei mir abgegeben. Keine\l"
	.string "Ahnung, wo er es herhat.$"

Geruestschacht_Text_StoryN3RewardC:
	.string "VORARBEITER: Das lag im Schaltpult\n"
	.string "der Bandsteuerung. Nimm es mit,\l"
	.string "zusammen mit deinen Notizen.$"

Geruestschacht_Text_StoryN3RewardBagFull:
	.string "VORARBEITER: Oh, dein Beutel ist\n"
	.string "voll. Ich hebe es für dich auf.\l"
	.string "Komm wieder, wenn du Platz hast.$"

Geruestschacht_Text_VorarbeiterAfterA:
	.string "VORARBEITER: Die Arbeiter sind\n"
	.string "bereit. Der AUFSEHER wartet unten\l"
	.string "in der Erzkammer bei den Kristallen.$"

Geruestschacht_Text_VorarbeiterAfterB:
	.string "VORARBEITER: Du vertraust diesem\n"
	.string "Rüpel? Na gut … Mit seinen Codes\l"
	.string "kommst du vielleicht am AUFSEHER\l"
	.string "in der Erzkammer vorbei.$"

Geruestschacht_Text_VorarbeiterAfterC:
	.string "VORARBEITER: Mit deinen Notizen zur\n"
	.string "Bandsteuerung kannst du dem\l"
	.string "AUFSEHER in der Erzkammer das\l"
	.string "Handwerk legen.$"

Geruestschacht_Text_DevonGift:
	.string "VORARBEITER: Das hier hat DEVON für\n"
	.string "dich dagelassen. Damit steht dein\l"
	.string "Team auch nach einem harten Kampf\l"
	.string "wieder auf.$"

Geruestschacht_Text_DevonGiftBagFull:
	.string "VORARBEITER: Die DEVON-Ausrüstung\n"
	.string "liegt noch hier. Dein Beutel ist\l"
	.string "aber voll.$"

Geruestschacht_Text_HealWorkers:
	.string "VORARBEITER: Die Arbeiter kümmern\n"
	.string "sich um dein Team. Ruh dich kurz aus!$"

Geruestschacht_Text_HealN2B:
	.string "VORARBEITER: Hier sind die\n"
	.string "Heilmittel von WARREN und LYRA.\l"
	.string "Wir versorgen dein Team damit.$"

Geruestschacht_Text_HealDone:
	.string "Dein Team ist wieder topfit!$"

Geruestschacht_Text_VorarbeiterCleared:
	.string "VORARBEITER: Du hast es geschafft!\n"
	.string "Der AUFSEHER ist weg, und die\l"
	.string "Kristalllieferung ist gestoppt.\p"
	.string "Die Arbeiter lassen dir danken.$"

Geruestschacht_Text_VorarbeiterClearedA:
	.string "VORARBEITER: Ohne dich hätten wir\n"
	.string "uns nie getraut. Wenn du uns\l"
	.string "brauchst, sind wir für dich da.$"

Geruestschacht_Text_VorarbeiterClearedB:
	.string "VORARBEITER: Ich hätte nie gedacht,\n"
	.string "dass uns mal ein Rocket-Rüpel hilft.\l"
	.string "Vielleicht ist doch nicht alles\l"
	.string "verloren bei denen.$"

Geruestschacht_Text_VorarbeiterClearedC:
	.string "VORARBEITER: Ganz allein über die\n"
	.string "Maschinen … Die Arbeiter reden\l"
	.string "jetzt schon von dir.$"

Geruestschacht_Text_VorarbeiterClearedHeal:
	.string "VORARBEITER: Lass uns dein Team\n"
	.string "versorgen, bevor du weiterziehst.$"

Geruestschacht_Text_UeberlaeuferBefore:
	.string "ÜBERLÄUFER: Glotz nicht so. Ich\n"
	.string "gehöre zu TEAM ROCKET … noch.\p"
	.string "Die Herzsperre-Experimente gehen\n"
	.string "mir zu weit. Pokémon, die nichts\l"
	.string "mehr fühlen … Das ist krank.\p"
	.string "Ich kenne die Codes für CIPHERs\n"
	.string "Maschinen. Wenn du Hilfe brauchst,\l"
	.string "sag dem VORARBEITER Bescheid.$"

Geruestschacht_Text_UeberlaeuferN1C:
	.string "ÜBERLÄUFER: Dich kenne ich doch …\n"
	.string "Du hast DEVON auch schon\l"
	.string "ausgetrickst. Interessant.$"

Geruestschacht_Text_UeberlaeuferAfterB:
	.string "ÜBERLÄUFER: Mit den Codes kannst du\n"
	.string "die Förderbänder sperren. Der\l"
	.string "AUFSEHER sitzt unten in der\l"
	.string "Erzkammer.$"

Geruestschacht_Text_UeberlaeuferAfterB_N1C:
	.string "ÜBERLÄUFER: Wir zwei sind uns\n"
	.string "ähnlicher, als mir lieb ist.\l"
	.string "Verrat mich nicht, dann verrate\l"
	.string "ich dich nicht.$"

Geruestschacht_Text_UeberlaeuferNotChosen:
	.string "ÜBERLÄUFER: Du willst es also ohne\n"
	.string "mich schaffen. Gut. Ich halte mich\l"
	.string "raus und schaue zu.$"

Geruestschacht_Text_UeberlaeuferClearedB:
	.string "ÜBERLÄUFER: Der AUFSEHER ist weg.\n"
	.string "Ich verschwinde, bevor ROCKET\l"
	.string "merkt, wer geholfen hat.\p"
	.string "Vielleicht sehen wir uns wieder.$"

Geruestschacht_Text_UeberlaeuferClearedOther:
	.string "ÜBERLÄUFER: Die Mine ist frei.\n"
	.string "Dann kann ich ja auch gehen.$"

Geruestschacht_Text_AufseherBeforeChoice:
	.string "AUFSEHER: Noch ein neugieriger\n"
	.string "Trainer? Verschwinde!\p"
	.string "Diese Kristalle gehören CIPHER.\n"
	.string "Die Arbeiter fördern, bis die\l"
	.string "Lieferung voll ist.$"

Geruestschacht_Text_AufseherPathA:
	.string "AUFSEHER: Was ist da oben los?\n"
	.string "Die Arbeiter legen die Bänder\l"
	.string "still und blockieren meine Wachen!\p"
	.string "Das warst du, oder?$"

Geruestschacht_Text_AufseherPathB:
	.string "AUFSEHER: Die Maschinencodes …\n"
	.string "Wer hat sie dir gegeben?\p"
	.string "Dieser Verräter von ROCKET!$"

Geruestschacht_Text_AufseherPathC:
	.string "AUFSEHER: Du hast meine Förderbänder\n"
	.string "umgesteuert? Ganz allein?\p"
	.string "Das wirst du bereuen!$"

Geruestschacht_Text_AufseherN2C:
	.string "AUFSEHER: Moment … Dich kenne ich\n"
	.string "aus dem Funkverkehr.\p"
	.string "“SCHACHT 111 kompromittiert!”\n"
	.string "Du hast unseren Sender angezapft.\p"
	.string "Dann weißt du ja schon, was wir\n"
	.string "vorhaben. Umso schlimmer für dich!$"

Geruestschacht_Text_AufseherN2A:
	.string "Ein Arbeiter flüstert dir zu:\n"
	.string "ARBEITER: Unten bei den Kristallen\l"
	.string "stand ein Absol mit weißem Fell.\l"
	.string "Es hat alles beobachtet … und sah\l"
	.string "gar nicht mehr so leer aus.$"

Geruestschacht_Text_AufseherIntro:
	.string "AUFSEHER: Niemand stoppt CIPHERs\n"
	.string "Lieferung!$"

Geruestschacht_Text_AufseherDefeat:
	.string "AUFSEHER: Unmöglich … Meine\n"
	.string "Crypto-Truppe!$"

Geruestschacht_Text_AufseherBeaten:
	.string "AUFSEHER: Gut, du hast gewonnen.\n"
	.string "Aber die Lieferung ist längst\l"
	.string "unterwegs.\p"
	.string "Er lässt ein Frachtpapier fallen\n"
	.string "und flieht durch den Stollen.$"

Geruestschacht_Text_AufseherClue:
	.string "Auf dem Frachtpapier steht:\p"
	.string "“Nächste Lieferung: NORD, über den\n"
	.string "Wolken - Richtung Wolkengrat.”$"

Geruestschacht_Text_AufseherFreed:
	.string "Die Arbeiter jubeln. Der\n"
	.string "Gerüstschacht ist befreit, und der\l"
	.string "Kristalltransport ist gestoppt!$"

Geruestschacht_Text_AufseherCleared:
	.string "Hier liegt nur noch das Frachtpapier:\p"
	.string "“Nächste Lieferung: NORD, über den\n"
	.string "Wolken - Richtung Wolkengrat.”$"
