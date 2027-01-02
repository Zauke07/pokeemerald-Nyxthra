Route106_MapScripts::
	.byte 0

Route106_EventScript_TrainerTipsSign::
	msgbox Route106_Text_TrainerTips, MSGBOX_SIGN
	end

Route106_EventScript_Douglas::
	trainerbattle_single TRAINER_DOUGLAS, Route106_Text_DouglasIntro, Route106_Text_DouglasDefeated
	msgbox Route106_Text_DouglasPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_EventScript_Kyla::
	trainerbattle_single TRAINER_KYLA, Route106_Text_KylaIntro, Route106_Text_KylaDefeated
	msgbox Route106_Text_KylaPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_EventScript_Elliot::
	trainerbattle_single TRAINER_ELLIOT_1, Route106_Text_ElliotIntro, Route106_Text_ElliotDefeated, Route106_EventScript_ElliotRegisterMatchCallAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route106_EventScript_ElliotRematch
	msgbox Route106_Text_ElliotPostBattle, MSGBOX_DEFAULT
	release
	end

Route106_EventScript_ElliotRegisterMatchCallAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route106_Text_ElliotRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ELLIOT_1
	release
	end

Route106_EventScript_ElliotRematch::
	trainerbattle_rematch TRAINER_ELLIOT_1, Route106_Text_ElliotRematchIntro, Route106_Text_ElliotRematchDefeated
	msgbox Route106_Text_ElliotRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_EventScript_Ned::
	trainerbattle_single TRAINER_NED, Route106_Text_NedIntro, Route106_Text_NedDefeated
	msgbox Route106_Text_NedPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_Text_TrainerTips:
	.string "TIPPS für TRAINER\p"
	.string "Hinweis zum Fangen von POKéMON mit der\n"
	.string "ANGEL: Drücke A, wenn eines anbeißt.$"

Route106_EventScript_WrestlerMarco::
	trainerbattle_single TRAINER_NYX_WRESTLER_MARCO, Route106_Text_WrestlerMarcoIntro, Route106_Text_WrestlerMarcoDefeat
	msgbox Route106_Text_WrestlerMarcoPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_Text_WrestlerMarcoIntro:
	.string "Willkommen im Strand-Ring!\n"
	.string "Vor der Arena von Faustauhaven\l"
	.string "musst du erst an meiner Maske vorbei!$"

Route106_Text_WrestlerMarcoDefeat:
	.string "Eins, zwei, drei - ausgezählt!\n"
	.string "Was für ein Konter!$"

Route106_Text_WrestlerMarcoPostBattle:
	.string "Das Publikum hätte gejubelt!\n"
	.string "Mit der Power packst du auch Kamillo.$"

