Route137_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route137_OnTransition
	.byte 0

@ Wer von der Insel im Süden wegsurft, statt mit dem Schiff zurückzufahren,
@ lässt das Schiff dort nicht dauerhaft vor Anker liegen.
Route137_OnTransition:
	setflag FLAG_HIDE_SOUTHERN_ISLAND_SHIP
	end

@ --- Trainer ---
Route137_EventScript_Insa::
	trainerbattle_single TRAINER_NYX_ROUTE137_INSA, Route137_Text_InsaIntro, Route137_Text_InsaDefeat
	msgbox Route137_Text_InsaAfter, MSGBOX_AUTOCLOSE
	end

Route137_EventScript_Tjark::
	trainerbattle_single TRAINER_NYX_ROUTE137_TJARK, Route137_Text_TjarkIntro, Route137_Text_TjarkDefeat
	msgbox Route137_Text_TjarkAfter, MSGBOX_AUTOCLOSE
	end

Route137_EventScript_Fenja::
	trainerbattle_single TRAINER_NYX_ROUTE137_FENJA, Route137_Text_FenjaIntro, Route137_Text_FenjaDefeat
	msgbox Route137_Text_FenjaAfter, MSGBOX_AUTOCLOSE
	end

Route137_Text_InsaIntro:
	.string "Fast an der Insel im Süden!\n"
	.string "Aber erst kämpfen wir!$"

Route137_Text_InsaDefeat:
	.string "Na gut, schwimm schon weiter.$"

Route137_Text_InsaAfter:
	.string "Auf der Insel steht ein alter\n"
	.string "Tempel. Was der wohl verbirgt?$"

Route137_Text_TjarkIntro:
	.string "Kaltes Wasser macht hart!\n"
	.string "Zeig mir, was du drauf hast!$"

Route137_Text_TjarkDefeat:
	.string "Brrr… jetzt friere ich doch.$"

Route137_Text_TjarkAfter:
	.string "Ich wärme mich mal auf der\n"
	.string "Insel auf.$"

Route137_Text_FenjaIntro:
	.string "Drachen im Meer? Oh ja!\n"
	.string "Und sie beißen!$"

Route137_Text_FenjaDefeat:
	.string "Meine Drachen brauchen wohl\n"
	.string "noch Training.$"

Route137_Text_FenjaAfter:
	.string "Seedraking und Tandrak, das\n"
	.string "perfekte Team für tiefe See.$"

