AquaHideout_1F_MapScripts::
	.byte 0

@ The below two entrance guards give hints about what to do to progress the story
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint1
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint1
	msgbox AquaHideout_1F_Text_OurBossIsSnatchingSomething, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint1::
	msgbox AquaHideout_1F_Text_WhereMightMagmaHideoutBe, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint1::
	msgbox AquaHideout_1F_Text_BossWentToJackASubmarine, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint2
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint2
	msgbox AquaHideout_1F_Text_BossIsOnRoute122, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint2::
	msgbox AquaHideout_1F_Text_TeamMagmaAtMtChimney, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint2::
	msgbox AquaHideout_1F_Text_BossIsInSlateportCity, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_OurBossIsSnatchingSomething::
	.string "He! Was suchst du im Versteck von\n"
	.string "TEAM AQUA?!\p"
	.string "ADRIAN ist nicht hier - er holt sich\n"
	.string "gerade das letzte Stück für unsere\l"
	.string "Expedition! Mehr erfährst du nicht!$"

AquaHideout_1F_Text_WhereMightMagmaHideoutBe::
	.string "Bist du ein Spion von TEAM MAGMA?!\p"
	.string "Wir wissen, dass MARC ein uraltes\n"
	.string "POKéMON im Vulkan wecken will - aber\l"
	.string "wo liegt ihr Versteck bloß?$"

AquaHideout_1F_Text_BossWentToJackASubmarine::
	.string "Stehen bleiben! ADRIAN ist gerade in\n"
	.string "GRAPHITPORT, um ein Tauchboot für die\l"
	.string "Tiefsee zu sichern…\p"
	.string "Äh - vergiss, was ich gesagt habe!$"

AquaHideout_1F_Text_BossIsOnRoute122::
	.string "Was willst du hier?! ADRIAN ist mit\n"
	.string "einem Trupp zum PYROBERG aufgebrochen!\p"
	.string "Und jetzt raus mit dir!$"

AquaHideout_1F_Text_TeamMagmaAtMtChimney::
	.string "Gehörst du zu TEAM MAGMA?! Man sagt,\n"
	.string "MARC sucht am SCHLOTBERG nach einer\l"
	.string "uralten Kreatur…$"

AquaHideout_1F_Text_BossIsInSlateportCity::
	.string "ADRIAN ist nicht im Versteck - er ist\n"
	.string "in GRAPHITPORT CITY! Und mehr verrate\l"
	.string "ich dir sicher nicht!$"

AquaHideout_1F_Text_Grunt1Intro::
	.string "Alarm! Ein Eindringling im Versteck\n"
	.string "von TEAM AQUA!$"

AquaHideout_1F_Text_Grunt1Defeat::
	.string "Grrr… Ich konnte dich nicht stoppen!$"

AquaHideout_1F_Text_Grunt1PostBattle::
	.string "Selbst wenn du mich schlägst - du\n"
	.string "kommst für das Tauchboot zu spät!$"
