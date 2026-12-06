Tiefenstollen_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Tiefenstollen_OnTransition
	.byte 0

@ Nyxthra: Vor dem 8. Orden steht der Polier vor dem Ausgang nach Moosbach
Tiefenstollen_OnTransition:
	goto_if_unset FLAG_BADGE08_GET, Tiefenstollen_OnTransition_End
	setobjectxyperm LOCALID_TIEFENSTOLLEN_POLIER, 86, 14
	setobjectmovementtype LOCALID_TIEFENSTOLLEN_POLIER, MOVEMENT_TYPE_FACE_LEFT
Tiefenstollen_OnTransition_End:
	end

Tiefenstollen_EventScript_Polier::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Tiefenstollen_EventScript_PolierFrei
	msgbox Tiefenstollen_Text_PolierGesperrt, MSGBOX_DEFAULT
	release
	end

Tiefenstollen_EventScript_PolierFrei:
	msgbox Tiefenstollen_Text_PolierFrei, MSGBOX_DEFAULT
	release
	end

Tiefenstollen_EventScript_Bergarbeiter::
	msgbox Tiefenstollen_Text_Bergarbeiter, MSGBOX_NPC
	end

Tiefenstollen_Text_PolierGesperrt:
	.string "Stopp! Ich bin hier der Polier.\n"
	.string "Der Tiefenstollen ist noch gesperrt.\p"
	.string "Durch darf nur, wer den Schauerorden\n"
	.string "aus Xeneroville hat. Unter dem Meer\l"
	.string "ist es gefährlich!$"

Tiefenstollen_Text_PolierFrei:
	.string "Willkommen im Tiefenstollen! Der Gang\n"
	.string "führt unter dem Meer durch bis zur\l"
	.string "Baustelle an Route 111.\p"
	.string "Von dort geht es mit der Leiter\n"
	.string "sogar rauf zum Wolkenpfad!$"

Tiefenstollen_Text_Bergarbeiter:
	.string "Hörst du das Rauschen? Über uns liegt\n"
	.string "das Meer! Zum Glück hält der Fels.\p"
	.string "Manchmal verirren sich hier unten\n"
	.string "seltsame Pokémon aus der Tiefe.$"
