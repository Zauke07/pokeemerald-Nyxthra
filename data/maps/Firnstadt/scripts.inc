Firnstadt_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Firnstadt_OnResume
	.byte 0

Firnstadt_OnResume:
	setstepcallback STEP_CB_SNOW_GRASS
	callnative StartFirnquelleSteam+1
	end


Firnstadt_EventScript_Hafenschild::
	msgbox Firnstadt_Text_Hafenschild, MSGBOX_SIGN
	end

Firnstadt_EventScript_Quellenschild::
	msgbox Firnstadt_Text_Quellenschild, MSGBOX_SIGN
	end

Firnstadt_EventScript_Quellenwaerterin::
	lock
	faceplayer
	msgbox Firnstadt_Text_QuelleFrage, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Firnstadt_EventScript_QuelleBaden
	msgbox Firnstadt_Text_QuelleNein, MSGBOX_DEFAULT
	release
	end

Firnstadt_EventScript_QuelleBaden::
	msgbox Firnstadt_Text_QuelleJa, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen FADE_FROM_BLACK
	msgbox Firnstadt_Text_QuelleFertig, MSGBOX_DEFAULT
	release
	end

Firnstadt_EventScript_Ortsschild::
	msgbox Firnstadt_Text_Ortsschild, MSGBOX_SIGN
	end

Firnstadt_EventScript_ArenaSchild::
	msgbox Firnstadt_Text_ArenaSchild, MSGBOX_SIGN
	end

Firnstadt_EventScript_Laden::
	msgbox Firnstadt_Text_Laden, MSGBOX_SIGN
	end

Firnstadt_EventScript_Verschlossen::
	msgbox Firnstadt_Text_Verschlossen, MSGBOX_SIGN
	end

Firnstadt_EventScript_Bauarbeiter::
	msgbox Firnstadt_Text_Bauarbeiter, MSGBOX_NPC
	end

Firnstadt_EventScript_Alter::
	msgbox Firnstadt_Text_Alter, MSGBOX_NPC
	end

Firnstadt_EventScript_Kind::
	msgbox Firnstadt_Text_Kind, MSGBOX_NPC
	end

Firnstadt_EventScript_Bergsteiger::
	msgbox Firnstadt_Text_Bergsteiger, MSGBOX_NPC
	end

Firnstadt_Text_Ortsschild:
	.string "FIRNSTADT\n"
	.string "Die Stadt im ewigen Schnee$"

Firnstadt_Text_ArenaSchild:
	.string "Arena von Firnstadt -\n"
	.string "Leiterin: Lenka Reif\p"
	.string "“Eis hält nur, wo man es wärmt.”$"

Firnstadt_Text_Laden:
	.string "Ein Schild hängt an der Tür:\p"
	.string "Wegen Schneesturm geschlossen.\n"
	.string "Bald wieder für euch da!$"

Firnstadt_Text_Verschlossen:
	.string "Die Tür ist verschlossen.\n"
	.string "Niemand scheint zu Hause zu sein.$"

Firnstadt_Text_Bauarbeiter:
	.string "Geschafft! Die Arena ist endlich\n"
	.string "fertig und hat geöffnet!\p"
	.string "Lenka Reif ist die neue Leiterin.\n"
	.string "Drinnen wartet ein kniffliges Rätsel\l"
	.string "aus Wärme und Licht auf dich.\p"
	.string "Wir haben extra Wärmeplatten\n"
	.string "eingebaut. Viel Glück!$"

Firnstadt_Text_Alter:
	.string "Hier oben schmilzt der Schnee nie.\p"
	.string "Die Alten erzählen von einem POKéMON\n"
	.string "über dem Wolkengrat, das eines Tages\l"
	.string "den Frühling bringen soll...$"

Firnstadt_Text_Kind:
	.string "Ich will mal die beste Skifahrerin\n"
	.string "von ganz FIRNSTADT werden!$"

Firnstadt_Text_Bergsteiger:
	.string "Der Weg im Süden führt über den\n"
	.string "FIRNPFAD zurück zum Wolkenpfad.\p"
	.string "Pass im Tiefschnee gut auf, da\n"
	.string "lauern starke Eis-POKéMON!$"

Firnstadt_Text_Hafenschild:
	.string "FIRNHAFEN\n"
	.string "Das Eis trägt im Winter jedes Boot.\p"
	.string "Aber Vorsicht: Nur der Holzsteg ist\n"
	.string "wirklich sicher!$"

Firnstadt_Text_Quellenschild:
	.string "FIRNQUELLE\n"
	.string "Heiße Quelle direkt aus dem Berg.\p"
	.string "Bitte nicht rennen - der Rand\n"
	.string "ist glatt!$"

Firnstadt_Text_QuelleFrage:
	.string "Willkommen an der FIRNQUELLE!\p"
	.string "Das Wasser kommt tief aus dem Berg\n"
	.string "und bleibt auch im härtesten Winter\l"
	.string "herrlich warm.\p"
	.string "Möchtest du ein Bad nehmen? Danach\n"
	.string "sind deine POKéMON wieder topfit!$"

Firnstadt_Text_QuelleNein:
	.string "Kein Problem! Komm einfach wieder,\n"
	.string "wenn dir oder deinen POKéMON kalt\l"
	.string "wird.$"

Firnstadt_Text_QuelleJa:
	.string "Dann nichts wie rein ins Warme!\p"
	.string "Ahhh... Das tut gut!$"

Firnstadt_Text_QuelleFertig:
	.string "Na, wie war es?\p"
	.string "Deine POKéMON strahlen ja richtig!\n"
	.string "Bis zum nächsten Mal!$"
