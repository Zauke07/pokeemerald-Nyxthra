Nebelriff_MapScripts::
	.byte 0

Nebelriff_EventScript_Sperre::
	goto_if_unset FLAG_ALLIANZ_PLASMA_DONE, Nebelriff_EventScript_Blockiert
	goto_if_unset FLAG_ALLIANZ_FLARE_DONE, Nebelriff_EventScript_Blockiert
	goto_if_unset FLAG_ALLIANZ_GALACTIC_DONE, Nebelriff_EventScript_Blockiert
	end

Nebelriff_EventScript_Blockiert::
	lockall
	msgbox Nebelriff_Text_Kraftfeld, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Allianz_Movement_Zurueck
	waitmovement 0
	releaseall
	end

Nebelriff_Text_Kraftfeld:
	.string "Ein seltsames Kraftfeld versperrt\n"
	.string "die Höhle…\p"
	.string "Es wird von woanders gespeist.\n"
	.string "Vielleicht aus PERLHAFEN, der\p"
	.string "BRANDUNGSGROTTE und der\n"
	.string "STERNENHÖHLE?$"

