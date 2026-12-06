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
	.string "Siehst du da hinten im Norden? Hinter\n"
	.string "dem Nebel liegt ein verschneites Land.\p"
	.string "Der Weg dorthin ist noch unter Schnee\n"
	.string "und Wolken begraben. Aber irgendwann\l"
	.string "finde ich einen Pfad, ganz sicher!$"
