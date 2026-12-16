Route137_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route137_OnTransition
	.byte 0

@ Wer von der Insel im Süden wegsurft, statt mit dem Schiff zurückzufahren,
@ lässt das Schiff dort nicht dauerhaft vor Anker liegen.
Route137_OnTransition:
	setflag FLAG_HIDE_SOUTHERN_ISLAND_SHIP
	end
