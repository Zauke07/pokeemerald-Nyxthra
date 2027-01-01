FallarborTown_CozmosHouse_MapScripts::
	.byte 0

FallarborTown_CozmosHouse_EventScript_ProfCozmo::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_RETURN, FallarborTown_CozmosHouse_EventScript_GaveMeteorite
	checkitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_CozmosHouse_EventScript_PlayerHasMeteorite
	msgbox FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_PlayerHasMeteorite::
	call_if_unset FLAG_TEMP_2, FallarborTown_CozmosHouse_EventScript_NoticeMeteorite
	call_if_set FLAG_TEMP_2, FallarborTown_CozmosHouse_EventScript_AskForMeteorite
	goto_if_eq VAR_RESULT, NO, FallarborTown_CozmosHouse_EventScript_DeclineGiveMeteorite
	msgbox FallarborTown_CozmosHouse_Text_PleaseUseThisTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_RETURN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_0x8004, ITEM_METEORITE
	call Common_EventScript_PlayerHandedOverTheItem
	setflag FLAG_RECEIVED_TM_RETURN
	msgbox FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_NoticeMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow, MSGBOX_DEFAULT
	msgbox FallarborTown_CozmosHouse_Text_IsThatMeteoriteMayIHaveIt, MSGBOX_YESNO
	return

FallarborTown_CozmosHouse_EventScript_AskForMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_MayIHaveMeteorite, MSGBOX_YESNO
	return

FallarborTown_CozmosHouse_EventScript_DeclineGiveMeteorite::
	setflag FLAG_TEMP_2
	msgbox FallarborTown_CozmosHouse_Text_CrushedWithDisappointment, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_GaveMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmosWife::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_RETURN, FallarborTown_CozmosHouse_EventScript_CozmoIsHappy
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_CozmosHouse_EventScript_CozmoIsSad
	msgbox FallarborTown_CozmosHouse_Text_CozmoWentToMeteorFalls, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmoIsSad::
	msgbox FallarborTown_CozmosHouse_Text_FeelSorryForCozmo, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmoIsHappy::
	msgbox FallarborTown_CozmosHouse_Text_CozmoIsSoHappy, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow::
	.string "PROF. KOSMO: Wie konnte ich TEAM\n"
	.string "MAGMA nur vertrauen…\p"
	.string "Sie sagten, sie wollten untersuchen,\n"
	.string "warum der METEORIT auf dieses tiefe\l"
	.string "Summen in HOENN reagiert. Und dann\l"
	.string "haben sie ihn mir in den METEORFÄLLEN\l"
	.string "einfach entrissen!$"

FallarborTown_CozmosHouse_Text_IsThatMeteoriteMayIHaveIt::
	.string "Warte mal…\n"
	.string "Ist das etwa…?!\p"
	.string "Das ist der METEORIT aus den\n"
	.string "METEORFÄLLEN! Du hast ihn TEAM MAGMA\l"
	.string "tatsächlich wieder abgenommen!\p"
	.string "Darf ich ihn wieder in Sicherheit\n"
	.string "bringen? Ich schenke dir zum Dank\l"
	.string "diese wertvolle TM!$"

FallarborTown_CozmosHouse_Text_PleaseUseThisTM::
	.string "PROF. KOSMO: Nimm diese TM als Dank\n"
	.string "- und danke, dass du den METEORITEN\l"
	.string "aus falschen Händen gerettet hast!$"

FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch::
	.string "PROF. KOSMO: Endlich ist der METEORIT\n"
	.string "wieder sicher!\p"
	.string "Jetzt kann ich in Ruhe prüfen, warum\n"
	.string "er auf den Ruf aus der Tiefe reagiert,\l"
	.string "ohne dass jemand ihn missbraucht.$"

FallarborTown_CozmosHouse_Text_CrushedWithDisappointment::
	.string "PROF. KOSMO: Verstehe… Dann pass\n"
	.string "wenigstens gut auf den METEORITEN\l"
	.string "auf, solange du ihn bei dir trägst.$"

FallarborTown_CozmosHouse_Text_MayIHaveMeteorite::
	.string "PROF. KOSMO: Bitte, darf ich den\n"
	.string "METEORITEN wieder untersuchen? Im\l"
	.string "Gegenzug bekommst du meine TM.$"

FallarborTown_CozmosHouse_Text_CozmoWentToMeteorFalls::
	.string "PROF. KOSMO ist mit Männern von TEAM\n"
	.string "MAGMA zu den METEORFÄLLEN gegangen.\p"
	.string "Sie versprachen ihm neue Messdaten\n"
	.string "zu diesem seltsamen Summen - aber mir\l"
	.string "kamen sie überhaupt nicht geheuer vor!$"

FallarborTown_CozmosHouse_Text_FeelSorryForCozmo::
	.string "Der arme PROF. KOSMO… Er macht sich\n"
	.string "schwere Vorwürfe, weil TEAM MAGMA\l"
	.string "sein Vertrauen ausgenutzt hat.$"

FallarborTown_CozmosHouse_Text_CozmoIsSoHappy::
	.string "PROF. KOSMO strahlt endlich wieder!\n"
	.string "Vielen Dank, dass du ihm den\l"
	.string "METEORITEN zurückgebracht hast.$"

