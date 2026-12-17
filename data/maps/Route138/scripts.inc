Route138_MapScripts::
	.byte 0

Route138_EventScript_Schild::
	msgbox Route138_Text_Schild, MSGBOX_SIGN
	end

Route138_Text_Schild:
	.string "ROUTE 138\n"
	.string "{RIGHT_ARROW} PERLHAFEN$"

@ --- Trainer ---
Route138_EventScript_Lina::
	trainerbattle_single TRAINER_NYX_ROUTE138_LINA, Route138_Text_LinaIntro, Route138_Text_LinaDefeat
	msgbox Route138_Text_LinaAfter, MSGBOX_AUTOCLOSE
	end

Route138_EventScript_Timo::
	trainerbattle_single TRAINER_NYX_ROUTE138_TIMO, Route138_Text_TimoIntro, Route138_Text_TimoDefeat
	msgbox Route138_Text_TimoAfter, MSGBOX_AUTOCLOSE
	end

Route138_EventScript_Selma::
	trainerbattle_single TRAINER_NYX_ROUTE138_SELMA, Route138_Text_SelmaIntro, Route138_Text_SelmaDefeat
	msgbox Route138_Text_SelmaAfter, MSGBOX_AUTOCLOSE
	end

Route138_EventScript_Ruben::
	trainerbattle_single TRAINER_NYX_ROUTE138_RUBEN, Route138_Text_RubenIntro, Route138_Text_RubenDefeat
	msgbox Route138_Text_RubenAfter, MSGBOX_AUTOCLOSE
	end

Route138_Text_LinaIntro:
	.string "Picknick auf der Perleninsel!\n"
	.string "Störst du etwa meine Ruhe?$"

Route138_Text_LinaDefeat:
	.string "Na gut, iss halt mit.$"

Route138_Text_LinaAfter:
	.string "Die Beeren hier sind süßer als\n"
	.string "irgendwo sonst.$"

Route138_Text_TimoIntro:
	.string "Ich zelte seit Wochen hier.\n"
	.string "Neue Gegner gibt's selten!$"

Route138_Text_TimoDefeat:
	.string "Wow, das hat sich gelohnt!$"

Route138_Text_TimoAfter:
	.string "Nachts glitzert der Strand.\n"
	.string "Daher hat Perlhafen seinen Namen.$"

Route138_Text_SelmaIntro:
	.string "Die Insel ist so schön wie ich.\n"
	.string "Fast jedenfalls.$"

Route138_Text_SelmaDefeat:
	.string "Selbst meine Blumen\n"
	.string "lassen die Köpfe hängen…$"

Route138_Text_SelmaAfter:
	.string "In Perlhafen gibt es echte\n"
	.string "Perlen zu kaufen. Teuer, aber schön!$"

Route138_Text_RubenIntro:
	.string "Auf dieser Insel krabbeln Käfer,\n"
	.string "die es sonst nirgends gibt!$"

Route138_Text_RubenDefeat:
	.string "Meine Käfer… alle k.o.!$"

Route138_Text_RubenAfter:
	.string "Ganz im Süden der Insel soll ein\n"
	.string "riesiger Käfer leben. Ich such ihn!$"

