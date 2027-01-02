GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Halt, warte kurz!\n"
	.string "Weiter unten ist es stockfinster -\l"
	.string "und heute ist die Höhle unruhiger\l"
	.string "als sonst.\p"
	.string "Die Felsen brummen im Takt, und die\n"
	.string "wilden POKéMON sind aufgescheucht.\p"
	.string "Vorhin ist ein Mann namens TROY mit\n"
	.string "BLITZ hinabgestiegen, um das Gestein\l"
	.string "zu untersuchen.\p"
	.string "Wenn du ihm folgst, geh nicht blind\n"
	.string "hinein. Nimm das hier mit!$"

GraniteCave_1F_Text_ExplainFlash:
	.string "Bring einem deiner POKéMON die VM\n"
	.string "BLITZ bei, dann siehst du den Weg\l"
	.string "tief in der GRANITHÖHLE.\p"
	.string "Ohne den ORDEN von FAUSTAUHAVEN\n"
	.string "kannst du BLITZ allerdings noch nicht\l"
	.string "außerhalb von Kämpfen einsetzen.$"

GraniteCave_1F_EventScript_NyxNQ2Timo::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ2_DONE, GraniteCave_1F_EventScript_NyxNQ2TimoDone
	goto_if_set FLAG_NYX_NQ2_STEP, GraniteCave_1F_EventScript_NyxNQ2TimoDone
	goto_if_set FLAG_NYX_NQ2_STARTED, GraniteCave_1F_EventScript_NyxNQ2TimoBattle
	msgbox GraniteCave_1F_Text_NyxNQ2TimoIdle, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_NyxNQ2TimoBattle::
	msgbox GraniteCave_1F_Text_NyxNQ2TimoPreBattle, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NYX_NQ_TIMO, GraniteCave_1F_Text_NyxNQ2TimoDefeat
	msgbox GraniteCave_1F_Text_NyxNQ2TimoPostBattle, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ2_STEP
	release
	end

GraniteCave_1F_EventScript_NyxNQ2TimoDone::
	msgbox GraniteCave_1F_Text_NyxNQ2TimoDone, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_NyxNQ2TimoIdle:
	.string "TIMO: Puh, die Felsen hier brummen\n"
	.string "wie eine riesige Glocke… NORA in\l"
	.string "FAUSTAUHAVEN wartet auf meine Daten.$"

GraniteCave_1F_Text_NyxNQ2TimoPreBattle:
	.string "TIMO: NORA schickt dich? Perfekt!\n"
	.string "Meine POKéMON sind von dem Brummen\l"
	.string "ganz nervös - lass uns sie kurz im\l"
	.string "Kampf beruhigen!$"

GraniteCave_1F_Text_NyxNQ2TimoDefeat:
	.string "Puh… genau das hat ihnen geholfen!$"

GraniteCave_1F_Text_NyxNQ2TimoPostBattle:
	.string "TIMO: Danke! Jetzt sind die Messwerte\n"
	.string "sauber. Bring diese Daten bitte direkt\l"
	.string "zu NORA nach FAUSTAUHAVEN!$"

GraniteCave_1F_Text_NyxNQ2TimoDone:
	.string "TIMO: Sag NORA, dass das Echo tief aus\n"
	.string "dem Meer kommt!$"
