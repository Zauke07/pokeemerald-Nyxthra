Route135_MapScripts::
	.byte 0

@ --- Trainer ---
Route135_EventScript_Kai::
	trainerbattle_single TRAINER_NYX_ROUTE135_KAI, Route135_Text_KaiIntro, Route135_Text_KaiDefeat
	msgbox Route135_Text_KaiAfter, MSGBOX_AUTOCLOSE
	end

Route135_EventScript_Meri::
	trainerbattle_single TRAINER_NYX_ROUTE135_MERI, Route135_Text_MeriIntro, Route135_Text_MeriDefeat
	msgbox Route135_Text_MeriAfter, MSGBOX_AUTOCLOSE
	end

Route135_EventScript_Nils::
	trainerbattle_single TRAINER_NYX_ROUTE135_NILS, Route135_Text_NilsIntro, Route135_Text_NilsDefeat
	msgbox Route135_Text_NilsAfter, MSGBOX_AUTOCLOSE
	end

Route135_EventScript_Ronja::
	trainerbattle_single TRAINER_NYX_ROUTE135_RONJA, Route135_Text_RonjaIntro, Route135_Text_RonjaDefeat
	msgbox Route135_Text_RonjaAfter, MSGBOX_AUTOCLOSE
	end

Route135_Text_KaiIntro:
	.string "Hinter Flossbrunn wird das Meer\n"
	.string "richtig wild. Hältst du mit?$"

Route135_Text_KaiDefeat:
	.string "Du schwimmst ja schneller als\n"
	.string "mein Sharpedo!$"

Route135_Text_KaiAfter:
	.string "Weiter im Süden sollen Höhlen im\n"
	.string "Fels stecken. Pass auf dich auf!$"

Route135_Text_MeriIntro:
	.string "Die Strömung hier ist herrlich!\n"
	.string "Lass uns kämpfen!$"

Route135_Text_MeriDefeat:
	.string "Ich treib einfach ein bisschen\n"
	.string "weiter…$"

Route135_Text_MeriAfter:
	.string "Die große Insel im Osten? Dort\n"
	.string "soll eine ganze Stadt liegen.$"

Route135_Text_NilsIntro:
	.string "Meine Krebse kneifen fester als\n"
	.string "jede Welle!$"

Route135_Text_NilsDefeat:
	.string "Autsch… diesmal hat's mich\n"
	.string "erwischt.$"

Route135_Text_NilsAfter:
	.string "Ich trainiere hier jeden Tag,\n"
	.string "bis die Sonne untergeht.$"

Route135_Text_RonjaIntro:
	.string "Ein einziges Pokémon reicht mir.\n"
	.string "Es ist das schönste im Meer!$"

Route135_Text_RonjaDefeat:
	.string "So schön und trotzdem verloren…$"

Route135_Text_RonjaAfter:
	.string "Schönheit allein gewinnt eben\n"
	.string "keine Kämpfe.$"

