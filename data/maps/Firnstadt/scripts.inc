Firnstadt_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Firnstadt_OnResume
	.byte 0

Firnstadt_OnResume:
	setstepcallback STEP_CB_SNOW_GRASS
	end


Firnstadt_EventScript_Ortsschild::
	msgbox Firnstadt_Text_Ortsschild, MSGBOX_SIGN
	end

Firnstadt_EventScript_ArenaSchild::
	msgbox Firnstadt_Text_ArenaSchild, MSGBOX_SIGN
	end

Firnstadt_EventScript_ArenaTuer::
	msgbox Firnstadt_Text_ArenaTuer, MSGBOX_SIGN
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
	.string "POKéMON-ARENA FIRNSTADT\n"
	.string "Arenaleitung: ???\p"
	.string "Wegen Bauarbeiten geschlossen!$"

Firnstadt_Text_ArenaTuer:
	.string "Die Tür ist mit Brettern vernagelt.\n"
	.string "Die ARENA ist noch im Bau.$"

Firnstadt_Text_Laden:
	.string "Ein Schild hängt an der Tür:\p"
	.string "Wegen Schneesturm geschlossen.\n"
	.string "Bald wieder für euch da!$"

Firnstadt_Text_Verschlossen:
	.string "Die Tür ist verschlossen.\n"
	.string "Niemand scheint zu Hause zu sein.$"

Firnstadt_Text_Bauarbeiter:
	.string "Halt, hier ist Baustelle!\p"
	.string "Die ARENA von FIRNSTADT wird gerade\n"
	.string "gebaut. Bei dem Schnee dauert das\l"
	.string "leider etwas länger...\p"
	.string "Komm später wieder, dann ist auch\n"
	.string "der Arenaleiter da!$"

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
