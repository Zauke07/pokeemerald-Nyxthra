FieryPath_Chamber_MapScripts::
	.byte 0

FieryPath_Chamber_EventScript_Logbook::
	msgbox FieryPath_Chamber_Text_Logbook, MSGBOX_SIGN
	end

FieryPath_Chamber_EventScript_LogbookObj::
	lockall
	msgbox FieryPath_Chamber_Text_Logbook, MSGBOX_DEFAULT
	releaseall
	end

FieryPath_Chamber_EventScript_Cage::
	msgbox FieryPath_Chamber_Text_Cage, MSGBOX_SIGN
	end

FieryPath_Chamber_Text_Logbook:
	.string "Ein Logbuch, die Seiten sind\n"
	.string "teilweise verbrannt.\p"
	.string "“Test 3. Das Herz reagiert nicht\n"
	.string "mehr. Der Blick bleibt kalt.\p"
	.string "Nächste Sendung: ORRE. - R.”$"

FieryPath_Chamber_Text_Cage:
	.string "Ein leerer Käfig. Darin liegt nur\n"
	.string "noch etwas Asche.$"
