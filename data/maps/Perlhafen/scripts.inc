Perlhafen_MapScripts::
	.byte 0

Perlhafen_EventScript_Stadtschild::
	msgbox Perlhafen_Text_Stadtschild, MSGBOX_SIGN
	end

Perlhafen_EventScript_Matrose::
	msgbox Perlhafen_Text_Matrose, MSGBOX_NPC
	end

Perlhafen_EventScript_Angler::
	msgbox Perlhafen_Text_Angler, MSGBOX_NPC
	end

Perlhafen_EventScript_Frau::
	msgbox Perlhafen_Text_Frau, MSGBOX_NPC
	end

Perlhafen_EventScript_Junge::
	msgbox Perlhafen_Text_Junge, MSGBOX_NPC
	end

Perlhafen_EventScript_AlterMann::
	msgbox Perlhafen_Text_AlterMann, MSGBOX_NPC
	end

Perlhafen_Text_Stadtschild:
	.string "PERLHAFEN\n"
	.string "Die Stadt, in der das Meer glitzert$"

Perlhafen_Text_Matrose:
	.string "Das hier ist mein Boot. Noch fährt\n"
	.string "es nirgendwohin, der Motor streikt.\p"
	.string "Aber irgendwann bringe ich Gäste\n"
	.string "zu den Inseln im Westen!$"

Perlhafen_Text_Angler:
	.string "Im Hafenbecken beißt fast immer\n"
	.string "etwas. Probier's mal mit der Angel!$"

Perlhafen_Text_Frau:
	.string "Willkommen in Perlhafen!\p"
	.string "Früher haben hier alle nach Perlen\n"
	.string "getaucht. Heute machen das nur noch\l"
	.string "die Mutigsten.$"

Perlhafen_Text_Junge:
	.string "Mein Opa sagt, im Süden der Insel\n"
	.string "gab es mal einen Leuchtturm.\p"
	.string "Ich hab ihn aber noch nie gesehen.$"

Perlhafen_Text_AlterMann:
	.string "Seit Flossbrunn einen Weg durch die\n"
	.string "Felsen hat, kommen wieder mehr\l"
	.string "Reisende zu uns. Schön ist das!$"

