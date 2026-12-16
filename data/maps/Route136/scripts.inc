Route136_MapScripts::
	.byte 0

@ --- Trainer ---
Route136_EventScript_Jannes::
	trainerbattle_single TRAINER_NYX_ROUTE136_JANNES, Route136_Text_JannesIntro, Route136_Text_JannesDefeat
	msgbox Route136_Text_JannesAfter, MSGBOX_AUTOCLOSE
	end

Route136_EventScript_Wiebke::
	trainerbattle_single TRAINER_NYX_ROUTE136_WIEBKE, Route136_Text_WiebkeIntro, Route136_Text_WiebkeDefeat
	msgbox Route136_Text_WiebkeAfter, MSGBOX_AUTOCLOSE
	end

Route136_EventScript_Hauke::
	trainerbattle_single TRAINER_NYX_ROUTE136_HAUKE, Route136_Text_HaukeIntro, Route136_Text_HaukeDefeat
	msgbox Route136_Text_HaukeAfter, MSGBOX_AUTOCLOSE
	end

Route136_Text_JannesIntro:
	.string "Vorsicht, hier treiben giftige\n"
	.string "Quallen!$"

Route136_Text_JannesDefeat:
	.string "Die Quallen sind wohl doch nicht\n"
	.string "unbesiegbar.$"

Route136_Text_JannesAfter:
	.string "Im Westen liegt eine kleine Insel.\n"
	.string "Angeblich lebt dort etwas Seltenes.$"

Route136_Text_WiebkeIntro:
	.string "Ich bin bis hierher geschwommen,\n"
	.string "nur für einen guten Kampf!$"

Route136_Text_WiebkeDefeat:
	.string "Das war ihn wert!$"

Route136_Text_WiebkeAfter:
	.string "Mein Lapras trägt mich nach Hause.\n"
	.string "Zum Glück muss ich nicht zurück-\l"
	.string "schwimmen.$"

Route136_Text_HaukeIntro:
	.string "Mein Garados ist aus einem\n"
	.string "winzigen Karpador entstanden!$"

Route136_Text_HaukeDefeat:
	.string "Respekt, du hast es gezähmt.$"

Route136_Text_HaukeAfter:
	.string "Gib nie ein Karpador auf.\n"
	.string "Das ist mein Lebensmotto.$"

