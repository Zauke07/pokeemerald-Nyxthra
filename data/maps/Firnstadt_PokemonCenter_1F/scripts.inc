Firnstadt_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Firnstadt_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Firnstadt_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FIRNSTADT
	end

Firnstadt_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FIRNSTADT_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Firnstadt_PokemonCenter_1F_EventScript_Skifahrer::
	msgbox Firnstadt_PokemonCenter_1F_Text_Skifahrer, MSGBOX_NPC
	end

Firnstadt_PokemonCenter_1F_EventScript_Treppe::
	msgbox Firnstadt_PokemonCenter_1F_Text_Treppe, MSGBOX_NPC
	end

Firnstadt_PokemonCenter_1F_Text_Skifahrer:
	.string "Nach einem Tag auf der Piste gibt es\n"
	.string "nichts Besseres als dieses warme\l"
	.string "POKéMON-CENTER!$"

Firnstadt_PokemonCenter_1F_Text_Treppe:
	.string "Oben wird gerade renoviert.\n"
	.string "Da darfst du leider noch nicht hin.$"
