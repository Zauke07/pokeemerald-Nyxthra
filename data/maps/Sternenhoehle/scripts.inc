Sternenhoehle_MapScripts::
	.byte 0

@ --- Trainer ---
Sternenhoehle_EventScript_Orion::
	trainerbattle_single TRAINER_NYX_STERNENHOEHLE_ORION, Sternenhoehle_Text_OrionIntro, Sternenhoehle_Text_OrionDefeat
	msgbox Sternenhoehle_Text_OrionAfter, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_Selene::
	trainerbattle_single TRAINER_NYX_STERNENHOEHLE_SELENE, Sternenhoehle_Text_SeleneIntro, Sternenhoehle_Text_SeleneDefeat
	msgbox Sternenhoehle_Text_SeleneAfter, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_EventScript_Draco::
	trainerbattle_single TRAINER_NYX_STERNENHOEHLE_DRACO, Sternenhoehle_Text_DracoIntro, Sternenhoehle_Text_DracoDefeat
	msgbox Sternenhoehle_Text_DracoAfter, MSGBOX_AUTOCLOSE
	end

Sternenhoehle_Text_OrionIntro:
	.string "Hier ist einst ein Stern\n"
	.string "eingeschlagen. Ich spüre seine Kraft!$"

Sternenhoehle_Text_OrionDefeat:
	.string "Die Sterne… haben sich geirrt.$"

Sternenhoehle_Text_OrionAfter:
	.string "Nachts leuchten die Wände.\n"
	.string "Das ist Sternenstaub.$"

Sternenhoehle_Text_SeleneIntro:
	.string "Mondlicht und Sternenstaub…\n"
	.string "Meine Feen lieben diesen Ort.$"

Sternenhoehle_Text_SeleneDefeat:
	.string "Ein wahrhaft funkelnder Sieg.$"

Sternenhoehle_Text_SeleneAfter:
	.string "Ein Piepi soll hier aus einem\n"
	.string "Meteoriten geschlüpft sein.$"

Sternenhoehle_Text_DracoIntro:
	.string "Ganz hinten in der Höhle wartet\n"
	.string "nur einer: ich und meine Drachen!$"

Sternenhoehle_Text_DracoDefeat:
	.string "Unglaublich… du bist stärker\n"
	.string "als meine Drachen.$"

Sternenhoehle_Text_DracoAfter:
	.string "Mit dir als Gegner werden meine\n"
	.string "Drachen noch stärker. Danke!$"

