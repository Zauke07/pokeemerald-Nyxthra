Wissenssee_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Wissenssee_OnResume
	.byte 0

Wissenssee_OnResume:
	setstepcallback STEP_CB_SNOW_GRASS
	end

Wissenssee_EventScript_Tafel::
	msgbox Wissenssee_Text_Tafel, MSGBOX_SIGN
	end

Wissenssee_EventScript_Forscherin::
	msgbox Wissenssee_Text_Forscherin, MSGBOX_NPC
	end

Wissenssee_Text_Tafel:
	.string "WISSENSSEE\p"
	.string "Einst ruhte hier das Wesen, das den\n"
	.string "Menschen das Wissen schenkte.\p"
	.string "Doch der See wurde still. Man sagt,\n"
	.string "es schlafe nun dort, wo die Sonne\l"
	.string "tief in den Fels hineinscheint...$"

Wissenssee_Text_Forscherin:
	.string "Früher hat man nachts ein goldenes\n"
	.string "Leuchten über dem See gesehen.\p"
	.string "Seit Jahren ist es verschwunden.\n"
	.string "Die alten Geschichten erzählen von\l"
	.string "einer Grotte voller Sonnenlicht...\p"
	.string "Ob das Wesen des Wissens dorthin\n"
	.string "geflohen ist?$"
