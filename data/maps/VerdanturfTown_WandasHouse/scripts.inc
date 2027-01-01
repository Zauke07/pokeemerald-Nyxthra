VerdanturfTown_WandasHouse_MapScripts::
	.byte 0

VerdanturfTown_WandasHouse_EventScript_Wally::
	lock
	faceplayer
	goto_if_set FLAG_WALLY_SPEECH, VerdanturfTown_WandasHouse_EventScript_WallyShortSpeech
	msgbox VerdanturfTown_WandasHouse_Text_StrongerSpeech, MSGBOX_DEFAULT
	setflag FLAG_WALLY_SPEECH
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallyShortSpeech::
	msgbox VerdanturfTown_WandasHouse_Text_StrongerSpeechShort, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, VerdanturfTown_WandasHouse_EventScript_WallysUncleEverGrande
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WallysUncleSlippedOff
	msgbox VerdanturfTown_WandasHouse_Text_WallysNextDoor, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncleSlippedOff::
	msgbox VerdanturfTown_WandasHouse_Text_WallySlippedOff, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncleEverGrande::
	msgbox VerdanturfTown_WandasHouse_Text_WallyGoneThatFar, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WandasBoyfriend::
	msgbox VerdanturfTown_WandasHouse_Text_CanSeeGirlfriendEveryDay, MSGBOX_NPC
	end

VerdanturfTown_WandasHouse_EventScript_Wanda::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WandaDontWorry
	goto_if_set FLAG_DEFEATED_WALLY_MAUVILLE, VerdanturfTown_WandasHouse_EventScript_MeetWanda
	msgbox VerdanturfTown_WandasHouse_Text_DontWorryAboutWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_MeetWanda::
	msgbox VerdanturfTown_WandasHouse_Text_MeetWanda, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WandaDontWorry::
	msgbox VerdanturfTown_WandasHouse_Text_DontWorryAboutWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAunt::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, VerdanturfTown_WandasHouse_EventScript_WallysAuntEverGrande
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WallysAuntAnythingHappened
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_WandasHouse_EventScript_WallysAuntTunnelOpen
	msgbox VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendDriven, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntTunnelOpen::
	msgbox VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendWasDigging, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntAnythingHappened::
	msgbox VerdanturfTown_WandasHouse_Text_IfAnythingHappenedToWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntEverGrande::
	msgbox VerdanturfTown_WandasHouse_Text_WallyWasInEverGrande, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_Text_StrongerSpeech::
	.string "ONKEL: Ah, {PLAYER}{KUN}!\n"
	.string "HEIKO hat viel von eurem Kampf in\l"
	.string "MALVENFROH erzählt.\p"
	.string "Seitdem trainiert er ruhiger und\n"
	.string "überlegter - die Niederlage hat ihm\l"
	.string "wirklich gutgetan.$"

VerdanturfTown_WandasHouse_Text_StrongerSpeechShort::
	.string "ONKEL: HEIKO wirkt viel gefasster,\n"
	.string "seit ihr in MALVENFROH gekämpft habt.$"

VerdanturfTown_WandasHouse_Text_WallysNextDoor::
	.string "ONKEL: HEIKO ist im Nebenzimmer bei\n"
	.string "seinen POKéMON.$"

VerdanturfTown_WandasHouse_Text_WallySlippedOff::
	.string "ONKEL: Stell dir vor… HEIKO ist ganz\n"
	.string "allein aufgebrochen, um stärker zu\l"
	.string "werden!\p"
	.string "Ein bisschen Sorge macht man sich ja\n"
	.string "schon - aber er weiß, was er tut.$"

VerdanturfTown_WandasHouse_Text_WallyGoneThatFar::
	.string "ONKEL: Ernsthaft?\n"
	.string "HEIKO ist ganz alleine abgehauen?\p"
	.string "Na endlich! Ich dachte schon, ich\n"
	.string "muss den Kerl bis zur Rente füttern…$"

VerdanturfTown_WandasHouse_Text_MeetWanda::
	.string "HEIKE: Du musst {PLAYER} sein!\n"
	.string "HEIKO hat mir von dir erzählt.\p"
	.string "Ich bin seine Cousine. Seit er hier\n"
	.string "in WIESENFLUR ist, geht es ihm viel\l"
	.string "besser.\p"
	.string "Nur seit diesem seltsamen Summen in\n"
	.string "den Bergen wirkt er so entschlossen,\l"
	.string "als wolle er ganz HOENN schützen.$"

VerdanturfTown_WandasHouse_Text_DontWorryAboutWally::
	.string "HEIKE: Mach dir keine Sorgen um HEIKO.\n"
	.string "Er ist zäher, als viele denken - und\l"
	.string "sein TRASLA lässt ihn nicht im Stich.$"

VerdanturfTown_WandasHouse_Text_CanSeeGirlfriendEveryDay::
	.string "Dank dir kann ich HEIKE jetzt jeden\n"
	.string "Tag besuchen, ohne den weiten Weg\l"
	.string "übers Meer. Vielen Dank nochmal!$"

VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendDriven::
	.string "Der Freund meiner Tochter arbeitet\n"
	.string "jeden Tag still im METAFLURTUNNEL,\l"
	.string "damit die beiden sich sehen können.\p"
	.string "Und weil er keine lauten Maschinen\n"
	.string "nutzt, bleiben auch die FLURMEL ruhig.$"

VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendWasDigging::
	.string "Unglaublich - mit deiner Hilfe ist\n"
	.string "der Tunnel endlich durchbrochen!\l"
	.string "Die beiden sind überglücklich.$"

VerdanturfTown_WandasHouse_Text_IfAnythingHappenedToWally::
	.string "Hoffentlich passiert HEIKO unterwegs\n"
	.string "nichts… Seine Eltern in BLÜTENBURG\l"
	.string "machen sich sicher schon Gedanken.$"

VerdanturfTown_WandasHouse_Text_WallyWasInEverGrande::
	.string "HEIKO hat es bis PRACHTPOLIS CITY\n"
	.string "geschafft? Seine Eltern in BLÜTENBURG\l"
	.string "werden vor Stolz platzen!$"

