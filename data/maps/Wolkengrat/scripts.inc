@ Nyxthra: Wolkengrat (Bergsiedlung ueber dem Wolkenpfad)

Wolkengrat_MapScripts::
	.byte 0

Wolkengrat_EventScript_ArenaSchild::
	msgbox Wolkengrat_Text_ArenaSchild, MSGBOX_SIGN
	end

Wolkengrat_EventScript_Ortsschild::
	msgbox Wolkengrat_Text_Ortsschild, MSGBOX_SIGN
	end

Wolkengrat_EventScript_Heilerin::
	lock
	faceplayer
	msgbox Wolkengrat_Text_HeilerinAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Wolkengrat_EventScript_HeilerinNo
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Wolkengrat_Text_HeilerinDone, MSGBOX_DEFAULT
	release
	end

Wolkengrat_EventScript_HeilerinNo::
	msgbox Wolkengrat_Text_HeilerinBye, MSGBOX_DEFAULT
	release
	end

Wolkengrat_EventScript_Wanderer::
	msgbox Wolkengrat_Text_Wanderer, MSGBOX_NPC
	end

Wolkengrat_Text_ArenaSchild:
	.string "POKéMON-ARENA VON WOLKENGRAT\n"
	.string "Leiterin: SORA\p"
	.string "Die Herrin der Höhenwinde und\n"
	.string "Drachen-Pokémon!$"

Wolkengrat_Text_Ortsschild:
	.string "WOLKENGRAT\n"
	.string "Das ruhige Felsplateau über dem\l"
	.string "Wolkenmeer.$"

Wolkengrat_Text_HeilerinAsk:
	.string "Die Höhenluft hier oben zehrt an den\n"
	.string "Kräften deiner Pokémon.\p"
	.string "Soll ich dein Team vor der Arena\n"
	.string "schnell wieder fit machen?$"

Wolkengrat_Text_HeilerinDone:
	.string "So, deine Pokémon sind wieder voller\n"
	.string "Energie! Viel Erfolg bei Sora!$"

Wolkengrat_Text_HeilerinBye:
	.string "Komm jederzeit wieder, wenn dein\n"
	.string "Team eine Verschnaufpause braucht.$"

Wolkengrat_Text_Wanderer:
	.string "Hoch über dem Wolkenpfad liegt nur\n"
	.string "dieser schmale Grat.\p"
	.string "In Soras Arena schweben sieben\n"
	.string "Felsinseln im Wind. Mit den drei\l"
	.string "Windfahnen lenkst du die Wolkenbrücken!$"

@ =====================================================================
@ Nyxthra: Story-Verzweigung Entscheidung 4 - "Wem vertraust du?"
@ Funk-Bote (16,12) auf dem Plateau von Wolkengrat, dazu Wes (6,12) sowie
@ Ethan (6,14) und Lyra (7,14) am Westrand.
@ Wahl in Bits 6-7 von VAR_NYX_STORY_CHOICES:
@ 0 offen, 1 A (Ethan & Lyra), 2 B (Wes aus ORRE), 3 C (Allein gehen).
@ FLAG_NYX_STORY_N4_DONE 0x2A7, FLAG_NYX_STORY_N4_REWARD 0x2A8.
@ Wes-Testkampf: TRAINER_NYX_STORY_WES (TRAINER_NYX_FIRST + 38).
@ Freigeschaltet mit FLAG_BADGE13_GET (Sieg ueber Sora) oder
@ FLAG_NYX_STORY_N3_CLEARED (Geruestschacht befreit). Vorher nur ein Hinweis.
@ Alte Spielstaende: Die vier NPCs haengen am Ende der Objektliste, alle
@ Flags sind neu und unbenutzt - nichts verschiebt sich.
@ =====================================================================

@ ---------------------------------------------------------------------
@ Funk-Bote
@ ---------------------------------------------------------------------
Wolkengrat_EventScript_Funkbote::
	lock
	faceplayer
	goto_if_set FLAG_NYX_STORY_N4_DONE, Wolkengrat_EventScript_FunkboteAfter
	goto_if_set FLAG_BADGE13_GET, Wolkengrat_EventScript_FunkboteIntro
	goto_if_set FLAG_NYX_STORY_N3_CLEARED, Wolkengrat_EventScript_FunkboteIntro
	msgbox Wolkengrat_Text_FunkboteTeaser, MSGBOX_DEFAULT
	release
	end

Wolkengrat_EventScript_FunkboteIntro::
	msgbox Wolkengrat_Text_FunkboteIntro, MSGBOX_DEFAULT
	call Wolkengrat_EventScript_StoryN4Callbacks
	msgbox Wolkengrat_Text_FunkboteAsk, MSGBOX_DEFAULT
Wolkengrat_EventScript_FunkboteChoice::
	multichoice 0, 0, MULTI_NYX_STORY_TRUST, FALSE
	switch VAR_RESULT
	case 0, Wolkengrat_EventScript_StoryN4ChoiceA
	case 1, Wolkengrat_EventScript_StoryN4ChoiceB
	case 2, Wolkengrat_EventScript_StoryN4ChoiceC
	goto Wolkengrat_EventScript_FunkboteAskAgain   @ B-Taste: nochmal fragen, nichts wird gespeichert

Wolkengrat_EventScript_FunkboteAskAgain::
	msgbox Wolkengrat_Text_FunkboteAskAgain, MSGBOX_DEFAULT
	goto Wolkengrat_EventScript_FunkboteChoice

@ Rueckbezuege auf die Entscheidungen 1 bis 3.
Wolkengrat_EventScript_StoryN4Callbacks::
	call Route111_EventScript_StoryReadNode1
	goto_if_eq VAR_RESULT, 1, Wolkengrat_EventScript_StoryN4CbN1A
	goto_if_eq VAR_RESULT, 2, Wolkengrat_EventScript_StoryN4CbN1B
	goto_if_eq VAR_RESULT, 3, Wolkengrat_EventScript_StoryN4CbN1C
	goto Wolkengrat_EventScript_StoryN4CbN2
Wolkengrat_EventScript_StoryN4CbN1A::
	msgbox Wolkengrat_Text_FunkboteN1A, MSGBOX_DEFAULT
	goto Wolkengrat_EventScript_StoryN4CbN2
Wolkengrat_EventScript_StoryN4CbN1B::
	msgbox Wolkengrat_Text_FunkboteN1B, MSGBOX_DEFAULT
	goto Wolkengrat_EventScript_StoryN4CbN2
Wolkengrat_EventScript_StoryN4CbN1C::
	msgbox Wolkengrat_Text_FunkboteN1C, MSGBOX_DEFAULT

Wolkengrat_EventScript_StoryN4CbN2::
	call Route111_EventScript_StoryReadNode2
	goto_if_eq VAR_RESULT, 1, Wolkengrat_EventScript_StoryN4CbN2A
	goto_if_eq VAR_RESULT, 2, Wolkengrat_EventScript_StoryN4CbN2B
	goto_if_eq VAR_RESULT, 3, Wolkengrat_EventScript_StoryN4CbN2C
	goto Wolkengrat_EventScript_StoryN4CbN3
Wolkengrat_EventScript_StoryN4CbN2A::
	msgbox Wolkengrat_Text_FunkboteN2A, MSGBOX_DEFAULT
	goto Wolkengrat_EventScript_StoryN4CbN3
Wolkengrat_EventScript_StoryN4CbN2B::
	msgbox Wolkengrat_Text_FunkboteN2B, MSGBOX_DEFAULT
	goto Wolkengrat_EventScript_StoryN4CbN3
Wolkengrat_EventScript_StoryN4CbN2C::
	msgbox Wolkengrat_Text_FunkboteN2C, MSGBOX_DEFAULT

Wolkengrat_EventScript_StoryN4CbN3::
	call Geruestschacht_EventScript_StoryReadNode3
	goto_if_eq VAR_RESULT, 1, Wolkengrat_EventScript_StoryN4CbN3A
	goto_if_eq VAR_RESULT, 2, Wolkengrat_EventScript_StoryN4CbN3B
	goto_if_eq VAR_RESULT, 3, Wolkengrat_EventScript_StoryN4CbN3C
	return
Wolkengrat_EventScript_StoryN4CbN3A::
	msgbox Wolkengrat_Text_FunkboteN3A, MSGBOX_DEFAULT
	return
Wolkengrat_EventScript_StoryN4CbN3B::
	msgbox Wolkengrat_Text_FunkboteN3B, MSGBOX_DEFAULT
	@ Misstrauen gegen Misstrauen: Wer bei Entscheidung 1 die Unterlagen
	@ kopiert hat (Weg C), wird vor dem Ueberlaeufer gewarnt.
	call Route111_EventScript_StoryReadNode1
	goto_if_ne VAR_RESULT, 3, Wolkengrat_EventScript_StoryN4CbN3BEnd
	msgbox Wolkengrat_Text_FunkboteN3B_N1C, MSGBOX_DEFAULT
Wolkengrat_EventScript_StoryN4CbN3BEnd::
	return
Wolkengrat_EventScript_StoryN4CbN3C::
	msgbox Wolkengrat_Text_FunkboteN3C, MSGBOX_DEFAULT
	return

@ A: Ethan & Lyra.
Wolkengrat_EventScript_StoryN4ChoiceA::
	msgbox Wolkengrat_Text_StoryN4ChoiceA, MSGBOX_DEFAULT
	setvar VAR_0x8006, 1
	goto Wolkengrat_EventScript_StoryN4ChoiceDone

@ B: Wes aus ORRE. Erst der Testkampf, dann wird die Wahl gespeichert.
@ (Verliert der Spieler, wird er wie ueblich zum letzten Heilpunkt
@ zurueckgebracht und kann Wes erneut herausfordern - die Wahl bleibt offen.)
Wolkengrat_EventScript_StoryN4ChoiceB::
	msgbox Wolkengrat_Text_StoryN4ChoiceB, MSGBOX_DEFAULT
	msgbox Wolkengrat_Text_WesBattleIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NYX_STORY_WES, Wolkengrat_Text_WesBattleDefeat
	msgbox Wolkengrat_Text_StoryN4ChoiceBWon, MSGBOX_DEFAULT
	setvar VAR_0x8006, 2
	goto Wolkengrat_EventScript_StoryN4ChoiceDone

@ C: Allein gehen.
Wolkengrat_EventScript_StoryN4ChoiceC::
	msgbox Wolkengrat_Text_StoryN4ChoiceC, MSGBOX_DEFAULT
	setvar VAR_0x8006, 3

Wolkengrat_EventScript_StoryN4ChoiceDone::
	call Wolkengrat_EventScript_StoryWriteNode4
	setflag FLAG_NYX_STORY_N4_DONE
	goto Wolkengrat_EventScript_StoryN4Reward

@ Belohnung je Weg. Ist der Beutel voll, bleibt sie offen und wird beim
@ naechsten Ansprechen nachgereicht.
Wolkengrat_EventScript_StoryN4Reward::
	call Wolkengrat_EventScript_StoryReadNode4
	goto_if_eq VAR_RESULT, 2, Wolkengrat_EventScript_StoryN4RewardB
	goto_if_eq VAR_RESULT, 3, Wolkengrat_EventScript_StoryN4RewardC
	checkitemspace ITEM_FULL_RESTORE, 1
	goto_if_eq VAR_RESULT, FALSE, Wolkengrat_EventScript_StoryN4RewardBagFull
	msgbox Wolkengrat_Text_StoryN4RewardA, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE
	goto Wolkengrat_EventScript_StoryN4RewardGiven

Wolkengrat_EventScript_StoryN4RewardB::
	checkitemspace ITEM_MAX_ELIXIR, 1
	goto_if_eq VAR_RESULT, FALSE, Wolkengrat_EventScript_StoryN4RewardBagFull
	msgbox Wolkengrat_Text_StoryN4RewardB, MSGBOX_DEFAULT
	giveitem ITEM_MAX_ELIXIR
	goto Wolkengrat_EventScript_StoryN4RewardGiven

Wolkengrat_EventScript_StoryN4RewardC::
	checkitemspace ITEM_MAX_REVIVE, 2
	goto_if_eq VAR_RESULT, FALSE, Wolkengrat_EventScript_StoryN4RewardBagFull
	msgbox Wolkengrat_Text_StoryN4RewardC, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 2

Wolkengrat_EventScript_StoryN4RewardGiven::
	setflag FLAG_NYX_STORY_N4_REWARD
	goto Wolkengrat_EventScript_FunkboteFinale

Wolkengrat_EventScript_StoryN4RewardBagFull::
	msgbox Wolkengrat_Text_StoryN4RewardBagFull, MSGBOX_DEFAULT
	release
	end

@ Nach der Wahl: Belohnung nachreichen, falls der Beutel voll war,
@ sonst kurzer Rueckblick je Weg, Weg A mit Heilung auf Wunsch.
Wolkengrat_EventScript_FunkboteAfter::
	goto_if_unset FLAG_NYX_STORY_N4_REWARD, Wolkengrat_EventScript_StoryN4RewardRetry
	call Wolkengrat_EventScript_StoryReadNode4
	goto_if_eq VAR_RESULT, 2, Wolkengrat_EventScript_FunkboteAfterB
	goto_if_eq VAR_RESULT, 3, Wolkengrat_EventScript_FunkboteAfterC
	msgbox Wolkengrat_Text_FunkboteAfterA, MSGBOX_DEFAULT
	msgbox Wolkengrat_Text_FunkboteHealAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Wolkengrat_EventScript_FunkboteFinale
	closemessage
	call Wolkengrat_EventScript_StoryN4Heal
	goto Wolkengrat_EventScript_FunkboteFinale

Wolkengrat_EventScript_StoryN4RewardRetry::
	msgbox Wolkengrat_Text_StoryN4RewardRetry, MSGBOX_DEFAULT
	goto Wolkengrat_EventScript_StoryN4Reward

Wolkengrat_EventScript_FunkboteAfterB::
	msgbox Wolkengrat_Text_FunkboteAfterB, MSGBOX_DEFAULT
	goto Wolkengrat_EventScript_FunkboteFinale

Wolkengrat_EventScript_FunkboteAfterC::
	msgbox Wolkengrat_Text_FunkboteAfterC, MSGBOX_DEFAULT

Wolkengrat_EventScript_FunkboteFinale::
	call Wolkengrat_EventScript_StoryReadNode4
	goto_if_eq VAR_RESULT, 2, Wolkengrat_EventScript_FunkboteFinaleB
	goto_if_eq VAR_RESULT, 3, Wolkengrat_EventScript_FunkboteFinaleC
	msgbox Wolkengrat_Text_FinaleA, MSGBOX_DEFAULT
	release
	end
Wolkengrat_EventScript_FunkboteFinaleB::
	msgbox Wolkengrat_Text_FinaleB, MSGBOX_DEFAULT
	release
	end
Wolkengrat_EventScript_FunkboteFinaleC::
	msgbox Wolkengrat_Text_FinaleC, MSGBOX_DEFAULT
	release
	end

Wolkengrat_EventScript_StoryN4Heal::
	fadescreenswapbuffers FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Wolkengrat_Text_HealDone, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------------
@ Wes aus ORRE
@ ---------------------------------------------------------------------
Wolkengrat_EventScript_Wes::
	lock
	faceplayer
	goto_if_set FLAG_NYX_STORY_N4_DONE, Wolkengrat_EventScript_WesAfter
	goto_if_set FLAG_BADGE13_GET, Wolkengrat_EventScript_WesBefore
	goto_if_set FLAG_NYX_STORY_N3_CLEARED, Wolkengrat_EventScript_WesBefore
	msgbox Wolkengrat_Text_WesTeaser, MSGBOX_DEFAULT
	release
	end

Wolkengrat_EventScript_WesBefore::
	msgbox Wolkengrat_Text_WesBefore, MSGBOX_DEFAULT
	release
	end

Wolkengrat_EventScript_WesAfter::
	call Wolkengrat_EventScript_StoryReadNode4
	goto_if_ne VAR_RESULT, 2, Wolkengrat_EventScript_WesAfterOther
	msgbox Wolkengrat_Text_WesAfterB, MSGBOX_DEFAULT
	release
	end
Wolkengrat_EventScript_WesAfterOther::
	msgbox Wolkengrat_Text_WesAfterOther, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ Ethan und Lyra
@ ---------------------------------------------------------------------
Wolkengrat_EventScript_Ethan::
	lock
	faceplayer
	goto_if_set FLAG_NYX_STORY_N4_DONE, Wolkengrat_EventScript_EthanAfter
	msgbox Wolkengrat_Text_EthanBefore, MSGBOX_DEFAULT
	release
	end
Wolkengrat_EventScript_EthanAfter::
	call Wolkengrat_EventScript_StoryReadNode4
	goto_if_ne VAR_RESULT, 1, Wolkengrat_EventScript_EthanAfterOther
	msgbox Wolkengrat_Text_EthanAfterA, MSGBOX_DEFAULT
	release
	end
Wolkengrat_EventScript_EthanAfterOther::
	msgbox Wolkengrat_Text_EthanAfterOther, MSGBOX_DEFAULT
	release
	end

Wolkengrat_EventScript_Lyra::
	lock
	faceplayer
	goto_if_set FLAG_NYX_STORY_N4_DONE, Wolkengrat_EventScript_LyraAfter
	msgbox Wolkengrat_Text_LyraBefore, MSGBOX_DEFAULT
	release
	end
Wolkengrat_EventScript_LyraAfter::
	call Wolkengrat_EventScript_StoryReadNode4
	goto_if_ne VAR_RESULT, 1, Wolkengrat_EventScript_LyraAfterOther
	msgbox Wolkengrat_Text_LyraAfterA, MSGBOX_DEFAULT
	release
	end
Wolkengrat_EventScript_LyraAfterOther::
	msgbox Wolkengrat_Text_LyraAfterOther, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ Bit-Helfer fuer VAR_NYX_STORY_CHOICES
@ ---------------------------------------------------------------------
@ Liefert Entscheidung 4 (Bits 6-7 von VAR_NYX_STORY_CHOICES) in VAR_RESULT.
Wolkengrat_EventScript_StoryReadNode4::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
	setvar VAR_RESULT, 0
Wolkengrat_EventScript_StoryReadNode4Loop::
	goto_if_lt VAR_0x8007, 64, Wolkengrat_EventScript_StoryReadNode4Done
	subvar VAR_0x8007, 64
	addvar VAR_RESULT, 1
	goto Wolkengrat_EventScript_StoryReadNode4Loop
Wolkengrat_EventScript_StoryReadNode4Done::
	return

@ Schreibt VAR_0x8006 (1 = A, 2 = B, 3 = C) in die Bits 6-7 von
@ VAR_NYX_STORY_CHOICES. Bits 0-5 (Entscheidungen 1 bis 3) bleiben erhalten.
Wolkengrat_EventScript_StoryWriteNode4::
	copyvar VAR_0x8007, VAR_NYX_STORY_CHOICES
Wolkengrat_EventScript_StoryWriteNode4Loop::
	goto_if_lt VAR_0x8007, 64, Wolkengrat_EventScript_StoryWriteNode4Low
	subvar VAR_0x8007, 64
	goto Wolkengrat_EventScript_StoryWriteNode4Loop
Wolkengrat_EventScript_StoryWriteNode4Low::
	copyvar VAR_NYX_STORY_CHOICES, VAR_0x8007   @ Bits 0-5
	goto_if_eq VAR_0x8006, 2, Wolkengrat_EventScript_StoryWriteNode4B
	goto_if_eq VAR_0x8006, 3, Wolkengrat_EventScript_StoryWriteNode4C
	addvar VAR_NYX_STORY_CHOICES, 64
	return
Wolkengrat_EventScript_StoryWriteNode4B::
	addvar VAR_NYX_STORY_CHOICES, 128
	return
Wolkengrat_EventScript_StoryWriteNode4C::
	addvar VAR_NYX_STORY_CHOICES, 192
	return

@ ---------------------------------------------------------------------
@ Texte
@ ---------------------------------------------------------------------
Wolkengrat_Text_FunkboteTeaser:
	.string "FUNK-BOTE: Pst! Mein Funkgerät hat\n"
	.string "eben etwas Seltsames aufgefangen.\p"
	.string "Ein verschlüsselter CIPHER-Funkspruch,\n"
	.string "irgendwo über den Wolken im Norden.\p"
	.string "Noch ist das Signal zu schwach.\n"
	.string "Besieg erst SORA in der ARENA -\l"
	.string "dann weiß ich vielleicht mehr.$"

Wolkengrat_Text_FunkboteIntro:
	.string "FUNK-BOTE: Endlich bist du da!\n"
	.string "Ich habe eine dringende Nachricht.\p"
	.string "CIPHER hat das CRYPTO-ABSOL nach\n"
	.string "Norden gebracht, hinauf zu ihrer\l"
	.string "Basis in den eisigen Höhen.\p"
	.string "Von dort wollen sie die HERZSPERRE\n"
	.string "über ganz HOENN senden!$"

Wolkengrat_Text_FunkboteN1A:
	.string "FUNK-BOTE: Übrigens lässt DEVON\n"
	.string "grüßen. Weil du die Unterlagen\l"
	.string "damals sofort zurückgegeben hast,\l"
	.string "steht DEVON voll hinter dir.$"

Wolkengrat_Text_FunkboteN1B:
	.string "FUNK-BOTE: Du hast die DEVON-\n"
	.string "Unterlagen damals selbst gelesen.\p"
	.string "Dann weißt du ja, was der RESONANZ-\n"
	.string "STABILISATOR mit der HERZSPERRE\l"
	.string "anrichten kann.$"

Wolkengrat_Text_FunkboteN1C:
	.string "FUNK-BOTE: Es geht das Gerücht um,\n"
	.string "dass jemand die DEVON-Unterlagen\l"
	.string "heimlich kopiert hat.\p"
	.string "CIPHER sucht angeblich nach dieser\n"
	.string "Abschrift. Pass gut auf dich auf.$"

Wolkengrat_Text_FunkboteN2A:
	.string "FUNK-BOTE: Und noch etwas: Im\n"
	.string "Funkverkehr heißt es, das weiße\l"
	.string "ABSOL sei unruhig.\p"
	.string "Als würde es sich an jemanden\n"
	.string "erinnern, der ihm damals ruhig und\l"
	.string "sanft begegnet ist. An dich?$"

Wolkengrat_Text_FunkboteN2B:
	.string "FUNK-BOTE: WARREN und LYRA haben\n"
	.string "über ihr Netzwerk schon Hinweise\l"
	.string "gesammelt.\p"
	.string "Sie wissen, dass du sie damals an\n"
	.string "der ROUTE 111 eingeweiht hast.$"

Wolkengrat_Text_FunkboteN2C:
	.string "FUNK-BOTE: Seit jemand an der\n"
	.string "ROUTE 111 ihren Sender angezapft\l"
	.string "hat, ist CIPHER auf der Hut.\p"
	.string "Ihre Wachen sind nervös und\n"
	.string "kontrollieren jeden Funkspruch.$"

Wolkengrat_Text_FunkboteN3A:
	.string "FUNK-BOTE: Die Arbeiter aus dem\n"
	.string "GERÜSTSCHACHT haben dir warme\l"
	.string "Kleidung nach WOLKENGRAT geschickt.\p"
	.string "“Für den kalten Weg nach Norden”,\n"
	.string "steht auf dem Paket.$"

Wolkengrat_Text_FunkboteN3B:
	.string "FUNK-BOTE: Der ROCKET-Überläufer aus\n"
	.string "dem GERÜSTSCHACHT hat mir einen\l"
	.string "Frequenzcode von CIPHER mitgegeben.\p"
	.string "Damit kannst du ihren Funkverkehr\n"
	.string "vor der Basis mithören.$"

Wolkengrat_Text_FunkboteN3B_N1C:
	.string "FUNK-BOTE: Aber unter uns: Trau dem\n"
	.string "Überläufer nicht blind. Wer selbst\l"
	.string "Geheimnisse hat, wird schnell\l"
	.string "misstrauisch beäugt.$"

Wolkengrat_Text_FunkboteN3C:
	.string "FUNK-BOTE: Du hast CIPHERs Förder-\n"
	.string "bänder und Maschinen im GERÜSTSCHACHT\l"
	.string "ganz allein überlistet.\p"
	.string "Ihre Basis im Norden läuft mit\n"
	.string "derselben Technik.$"

Wolkengrat_Text_FunkboteAsk:
	.string "FUNK-BOTE: Bevor du nach FIRNSTADT\n"
	.string "aufbrichst, bieten dir drei Seiten\l"
	.string "ihre Hilfe an.\p"
	.string "ETHAN und LYRA sind aus ORRE zurück.\n"
	.string "WES aus ORRE kennt CRYPTO-POKéMON\l"
	.string "wie kein Zweiter.\p"
	.string "Oder du gehst ganz allein.\n"
	.string "Wem vertraust du?$"

Wolkengrat_Text_FunkboteAskAgain:
	.string "FUNK-BOTE: Die Zeit drängt, aber\n"
	.string "diese Entscheidung solltest du in\l"
	.string "Ruhe treffen. Wem vertraust du?$"

Wolkengrat_Text_StoryN4ChoiceA:
	.string "Du winkst ETHAN und LYRA zu.\p"
	.string "ETHAN: Wir sind aus ORRE zurück und\n"
	.string "haben gesehen, was CIPHER dort\l"
	.string "angerichtet hat.\p"
	.string "LYRA: Ab jetzt gehen wir diesen Weg\n"
	.string "gemeinsam. Bis zur CIPHER-BASIS!$"

Wolkengrat_Text_StoryN4ChoiceB:
	.string "Du gehst hinüber zu WES.\p"
	.string "WES: … Du willst mit mir gegen\n"
	.string "CIPHER ziehen?\p"
	.string "Dann zeig mir erst, ob du es ernst\n"
	.string "meinst. Ein Kampf sagt mehr als\l"
	.string "jedes Versprechen.$"

Wolkengrat_Text_WesBattleIntro:
	.string "WES: Komm. Zeig mir dein Herz!$"

Wolkengrat_Text_WesBattleDefeat:
	.string "WES: … Noch nicht.$"

Wolkengrat_Text_StoryN4ChoiceBWon:
	.string "WES: … Gut. Deine POKéMON kämpfen\n"
	.string "für dich, nicht weil man sie zwingt.\p"
	.string "Ich komme mit. In ORRE haben wir\n"
	.string "gelernt, wie CRYPTO-POKéMON auf\l"
	.string "Resonanz reagieren.\p"
	.string "Diese Aufzeichnungen zur CRYPTO-\n"
	.string "Resonanz wirst du im Finale brauchen.$"

Wolkengrat_Text_StoryN4ChoiceC:
	.string "Du schüttelst den Kopf. Diesen Weg\n"
	.string "willst du allein gehen.\p"
	.string "FUNK-BOTE: Allein? Das ist mutig.\n"
	.string "Aber vielleicht spürt das ABSOL\l"
	.string "genau das.$"

Wolkengrat_Text_StoryN4RewardA:
	.string "LYRA: Hier, nimm das mit. Und wenn\n"
	.string "dein Team eine Pause braucht, sag\l"
	.string "einfach Bescheid - wir heilen es.$"

Wolkengrat_Text_StoryN4RewardB:
	.string "WES drückt dir ein TOP-ELIXIER und\n"
	.string "seine ORRE-Aufzeichnungen zur\l"
	.string "CRYPTO-Resonanz in die Hand.$"

Wolkengrat_Text_StoryN4RewardC:
	.string "Zwischen den Felsen am Nordrand\n"
	.string "findest du ein verlassenes Lager.\p"
	.string "Darin liegen zwei TOP-BELEBER.$"

Wolkengrat_Text_StoryN4RewardBagFull:
	.string "Dein BEUTEL ist voll. Schaff erst\n"
	.string "Platz und sprich mich dann noch\l"
	.string "einmal an.$"

Wolkengrat_Text_StoryN4RewardRetry:
	.string "FUNK-BOTE: Da bist du ja wieder.\n"
	.string "Deine Belohnung wartet noch.$"

Wolkengrat_Text_FunkboteAfterA:
	.string "FUNK-BOTE: ETHAN und LYRA stehen\n"
	.string "bereit. Gemeinsam schafft ihr das!$"

Wolkengrat_Text_FunkboteHealAsk:
	.string "Sollen ETHAN und LYRA dein Team\n"
	.string "jetzt heilen?$"

Wolkengrat_Text_HealDone:
	.string "ETHAN und LYRA haben dein Team\n"
	.string "wieder fit gemacht!$"

Wolkengrat_Text_FunkboteAfterB:
	.string "FUNK-BOTE: WES sagt nicht viel, aber\n"
	.string "er behält den Norden im Blick.$"

Wolkengrat_Text_FunkboteAfterC:
	.string "FUNK-BOTE: Du gehst allein. Dann\n"
	.string "pass da draußen gut auf dich auf.$"

Wolkengrat_Text_FinaleA:
	.string "ETHAN: Der Weg nach Norden führt\n"
	.string "über den WOLKENPFAD zum Gipfel-\l"
	.string "stollen und weiter nach FIRNSTADT.\p"
	.string "LYRA: Dahinter liegt die CIPHER-\n"
	.string "BASIS. Dort entscheidet sich alles -\l"
	.string "und wir sind an deiner Seite!$"

Wolkengrat_Text_FinaleB:
	.string "WES: Norden. Gipfelstollen.\n"
	.string "FIRNSTADT. Dann die CIPHER-BASIS.\p"
	.string "Dort oben wird sich zeigen, was du\n"
	.string "bisher entschieden hast. Ich bin\l"
	.string "bereit.$"

Wolkengrat_Text_FinaleC:
	.string "Im Lager liegt ein Büschel weißes\n"
	.string "Fell. Daneben eine frische\l"
	.string "Krallenspur im Fels.\p"
	.string "Beides zeigt nach Norden: über den\n"
	.string "Gipfelstollen nach FIRNSTADT.\p"
	.string "Dort wartet die CIPHER-BASIS - und\n"
	.string "das ABSOL. Du gehst allein weiter.$"

Wolkengrat_Text_WesTeaser:
	.string "WES: …$"

Wolkengrat_Text_WesBefore:
	.string "WES: … Ich bin WES. Aus ORRE.\p"
	.string "CIPHER ist mir bis hierher gefolgt.\n"
	.string "Wenn du meine Hilfe willst, musst\l"
	.string "du sie dir verdienen.$"

Wolkengrat_Text_WesAfterB:
	.string "WES: Die CRYPTO-Resonanz verrät,\n"
	.string "wie tief die HERZSPERRE sitzt.\p"
	.string "In der CIPHER-BASIS zeige ich dir,\n"
	.string "wie man sie löst.$"

Wolkengrat_Text_WesAfterOther:
	.string "WES: … Deine Entscheidung.\n"
	.string "Ich halte CIPHER trotzdem im Auge.$"

Wolkengrat_Text_EthanBefore:
	.string "ETHAN: Wir sind gerade erst aus ORRE\n"
	.string "zurück. Dort haben wir CIPHERs\l"
	.string "CRYPTO-POKéMON mit eigenen Augen\l"
	.string "gesehen.\p"
	.string "Wenn du uns vertraust, kämpfen wir\n"
	.string "an deiner Seite.$"

Wolkengrat_Text_EthanAfterA:
	.string "ETHAN: In ORRE habe ich gelernt:\n"
	.string "Gegen die HERZSPERRE hilft nur ein\l"
	.string "starkes Herz. Deins ist stark genug!$"

Wolkengrat_Text_EthanAfterOther:
	.string "ETHAN: Egal, wie du dich entschieden\n"
	.string "hast - wir drücken dir die Daumen!$"

Wolkengrat_Text_LyraBefore:
	.string "LYRA: ETHAN hat mir alles über ORRE\n"
	.string "erzählt. CIPHER darf die HERZSPERRE\l"
	.string "nicht über HOENN bringen!$"

Wolkengrat_Text_LyraAfterA:
	.string "LYRA: Zusammen holen wir das ABSOL\n"
	.string "da raus. Versprochen!$"

Wolkengrat_Text_LyraAfterOther:
	.string "LYRA: Pass auf dich auf, ja?\n"
	.string "Wir bleiben hier und halten Funk-\l"
	.string "kontakt.$"
