Wolkenpfad_MapScripts::
	.byte 0

Wolkenpfad_EventScript_Schild::
	msgbox Wolkenpfad_Text_Schild, MSGBOX_SIGN
	end

Wolkenpfad_EventScript_Forscher::
	msgbox Wolkenpfad_Text_Forscher, MSGBOX_NPC
	end

Wolkenpfad_EventScript_Bergsteiger::
	lock
	faceplayer
	msgbox Wolkenpfad_Text_Bergsteiger, MSGBOX_DEFAULT
	applymovement LOCALID_WOLKENPFAD_BERGSTEIGER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

Wolkenpfad_Text_Schild:
	.string "WOLKENPFAD\n"
	.string "Ein Weg hoch über den Wolken.\p"
	.string "Die hellen Wolkenbänke tragen dich.\n"
	.string "Bitte nicht vom Pfad abkommen!$"

Wolkenpfad_Text_Forscher:
	.string "Ich erforsche das Wolkenmeer. Die\n"
	.string "Wolken hier oben sind so dicht, dass\l"
	.string "man auf den hellen Bänken laufen kann!\p"
	.string "Und weißt du was? Über dem Wolkengrat\n"
	.string "im Norden wurde ein Pokémon gesehen,\l"
	.string "das den Frühling bringen soll...$"

Wolkenpfad_Text_Bergsteiger:
	.string "Puh, geschafft! Der Gipfel!\p"
	.string "Siehst du den Stollen hier im Fels?\n"
	.string "Der führt nach Norden in ein\l"
	.string "verschneites Land!\p"
	.string "Dahinter liegt der FIRNPFAD und\n"
	.string "noch weiter oben FIRNSTADT.\l"
	.string "Zieh dich warm an!$"

Wolkenpfad_EventScript_WolkengratSchild::
	msgbox Wolkenpfad_Text_WolkengratSchild, MSGBOX_SIGN
	end

Wolkenpfad_Text_WolkengratSchild:
	.string "Nördlicher Aufstieg: WOLKENGRAT\n"
	.string "Pokémon-Arena von Wolkengrat.$"
