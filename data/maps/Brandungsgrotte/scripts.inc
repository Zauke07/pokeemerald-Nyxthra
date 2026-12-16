Brandungsgrotte_MapScripts::
	.byte 0

@ --- Trainer ---
Brandungsgrotte_EventScript_Bernd::
	trainerbattle_single TRAINER_NYX_BRANDUNGSGROTTE_BERND, Brandungsgrotte_Text_BerndIntro, Brandungsgrotte_Text_BerndDefeat
	msgbox Brandungsgrotte_Text_BerndAfter, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_EventScript_Morla::
	trainerbattle_single TRAINER_NYX_BRANDUNGSGROTTE_MORLA, Brandungsgrotte_Text_MorlaIntro, Brandungsgrotte_Text_MorlaDefeat
	msgbox Brandungsgrotte_Text_MorlaAfter, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_EventScript_Kenji::
	trainerbattle_single TRAINER_NYX_BRANDUNGSGROTTE_KENJI, Brandungsgrotte_Text_KenjiIntro, Brandungsgrotte_Text_KenjiDefeat
	msgbox Brandungsgrotte_Text_KenjiAfter, MSGBOX_AUTOCLOSE
	end

Brandungsgrotte_Text_BerndIntro:
	.string "Die Brandung hat diese Grotte\n"
	.string "ausgehöhlt. Und mich gestählt!$"

Brandungsgrotte_Text_BerndDefeat:
	.string "Ich war wohl zu felsenfest\n"
	.string "überzeugt…$"

Brandungsgrotte_Text_BerndAfter:
	.string "Hör mal, wie das Meer gegen\n"
	.string "die Wände donnert.$"

Brandungsgrotte_Text_MorlaIntro:
	.string "Hihihi… die Geister der\n"
	.string "Ertrunkenen flüstern mir zu…$"

Brandungsgrotte_Text_MorlaDefeat:
	.string "Die Geister sind… beleidigt.$"

Brandungsgrotte_Text_MorlaAfter:
	.string "Manche Seelen finden aus\n"
	.string "dieser Grotte nie heraus.$"

Brandungsgrotte_Text_KenjiIntro:
	.string "Ich trainiere gegen die Wellen!\n"
	.string "Jetzt gegen dich! Hah!$"

Brandungsgrotte_Text_KenjiDefeat:
	.string "Meine Fäuste… sind leer.$"

Brandungsgrotte_Text_KenjiAfter:
	.string "Wer gegen das Meer kämpft,\n"
	.string "lernt Demut.$"

