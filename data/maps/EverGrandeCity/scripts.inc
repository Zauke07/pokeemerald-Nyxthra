EverGrandeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_OnTransition
	.byte 0

EverGrandeCity_OnTransition:
	call Allianz_EventScript_SetzeFlags
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	end

EverGrandeCity_EventScript_VictoryRoadSign::
	msgbox EverGrandeCity_Text_EnteringVictoryRoad, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_CitySign::
	msgbox EverGrandeCity_Text_CitySign, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_PokemonLeagueSign::
	msgbox EverGrandeCity_Text_EnteringPokemonLeague, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_SetVisitedEverGrande::
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setvar VAR_TEMP_1, 1
	end

EverGrandeCity_Text_EnteringVictoryRoad:
	.string "EINGANG ZUR SIEGESSTRASSE$"

EverGrandeCity_Text_EnteringPokemonLeague:
	.string "EINGANG ZUR POKéMON-LIGA\n"
	.string "CENTER-TOR$"

EverGrandeCity_Text_CitySign:
	.string "PRACHTPOLIS CITY\p"
	.string "“Das Paradies aus Blumen, Meer\n"
	.string "und Pokémon.“$"

