LavaridgeTown_Vulkanwacht_MapScripts::
	.byte 0

LavaridgeTown_Vulkanwacht_EventScript_Scientist::
	goto_if_set FLAG_DEFEATED_MESSLAGER, LavaridgeTown_Vulkanwacht_EventScript_ScientistAfter
	msgbox LavaridgeTown_Vulkanwacht_Text_Scientist, MSGBOX_NPC
	end

LavaridgeTown_Vulkanwacht_Text_Scientist:
	.string "Wir beobachten den SCHLOTBERG.\p"
	.string "In letzter Zeit gibt es seltsame\n"
	.string "Impulse, nicht nur von Team MAGMA.\p"
	.string "Etwas Kaltes mischt sich unter die\n"
	.string "Hitze. Ich mag das gar nicht.$"

LavaridgeTown_Vulkanwacht_EventScript_ScientistAfter::
	msgbox LavaridgeTown_Vulkanwacht_Text_ScientistAfter, MSGBOX_NPC
	end

LavaridgeTown_Vulkanwacht_Text_ScientistAfter:
	.string "Du warst im Messlager an Route 111?\p"
	.string "Dann war das Absol, das gestern\n"
	.string "durch die Wüste gerannt ist…\p"
	.string "Unsere Geräte haben dabei kaum\n"
	.string "Herzschlag gemessen. Unheimlich.$"
