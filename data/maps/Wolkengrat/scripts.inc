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
