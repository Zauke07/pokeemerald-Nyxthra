Perlhafen_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Perlhafen_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Perlhafen_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_PERLHAFEN
	end

Perlhafen_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_PERLHAFEN_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Perlhafen_PokemonCenter_1F_EventScript_Treppe::
	msgbox Perlhafen_PokemonCenter_1F_Text_Treppe, MSGBOX_NPC
	end

Perlhafen_PokemonCenter_1F_EventScript_Seemann::
	msgbox Perlhafen_PokemonCenter_1F_Text_Seemann, MSGBOX_NPC
	end

Perlhafen_PokemonCenter_1F_Text_Treppe:
	.string "Oben wird noch gebaut.\n"
	.string "Da kann ich dich leider nicht hochlassen.$"

Perlhafen_PokemonCenter_1F_Text_Seemann:
	.string "Nach Wochen auf See tut so ein\n"
	.string "POKéMON-CENTER richtig gut!$"

