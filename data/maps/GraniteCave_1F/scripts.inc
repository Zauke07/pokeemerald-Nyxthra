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

