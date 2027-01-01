SlateportCity_SternsShipyard_1F_MapScripts::
	.byte 0

SlateportCity_SternsShipyard_1F_EventScript_Dock::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, SlateportCity_SternsShipyard_1F_EventScript_FerryReady
	goto_if_set FLAG_BADGE07_GET, SlateportCity_SternsShipyard_1F_EventScript_BrineyJoined
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, SlateportCity_SternsShipyard_1F_EventScript_NeedVeteran
	goto_if_set FLAG_DOCK_REJECTED_DEVON_GOODS, SlateportCity_SternsShipyard_1F_EventScript_GoFindStern
	msgbox SlateportCity_SternsShipyard_1F_Text_CantMakeHeadsOrTails, MSGBOX_DEFAULT
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_MeetDockDeliverToStern, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DOCK, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_DOCK_REJECTED_DEVON_GOODS
	setflag FLAG_HIDE_SLATEPORT_CITY_TEAM_AQUA
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_FerryReady::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_FerryIsReady, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_BrineyJoined::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_BrineyJoinedUs, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_GoFindStern::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_CouldYouFindStern, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DOCK, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_NeedVeteran::
	applymovement LOCALID_DOCK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SlateportCity_SternsShipyard_1F_Text_CouldUseAdviceFromVeteran, MSGBOX_DEFAULT
	releaseall
	end

SlateportCity_SternsShipyard_1F_EventScript_Scientist1::
	msgbox SlateportCity_SternsShipyard_1F_Text_SeaIsLikeLivingThing, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_EventScript_Scientist2::
	msgbox SlateportCity_SternsShipyard_1F_Text_GetSeasickEasily, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_EventScript_Briney::
	msgbox SlateportCity_SternsShipyard_1F_Text_DecidedToHelpDock, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_1F_Text_CantMakeHeadsOrTails:
	.string "Hm… Wenn der Tiefseedruck hier\n"
	.string "plötzlich so stark ansteigt…\p"
	.string "Das passt doch hinten und vorne nicht\n"
	.string "zu unseren alten Seekarten!\p"
	.string "Was zur Hölle bewegt sich da unten?!$"

SlateportCity_SternsShipyard_1F_Text_MeetDockDeliverToStern:
	.string "Oh! Entschuldige, ich bin BOOTMAR.\n"
	.string "Ich leite hier den Bau für KAPT.\l"
	.string "BRIGGs Tiefsee-Projekt.\p"
	.string "Warte mal… sind das etwa die\n"
	.string "DEVON-WAREN aus METAROST?\p"
	.string "Endlich! Genau diese Druckmodule\n"
	.string "braucht das U-Boot, um dem seltsamen\l"
	.string "Ruf auf dem Meeresgrund zu folgen.\p"
	.string "Aber KAPT. BRIGG ist gerade hinüber\n"
	.string "ins OZEANMUSEUM geeilt, um alte\l"
	.string "Tiefsee-Protokolle abzugleichen.\p"
	.string "Vorhin lungerten hier zwielichtige\n"
	.string "Leute in Blau herum. Bitte bring ihm\l"
	.string "die Teile direkt ins OZEANMUSEUM!$"

SlateportCity_SternsShipyard_1F_Text_CouldYouFindStern:
	.string "BOOTMAR: KAPT. BRIGG müsste oben im\n"
	.string "OZEANMUSEUM sein.\p"
	.string "Bring ihm die DEVON-Teile bitte\n"
	.string "persönlich - und sei vorsichtig!$"

SlateportCity_SternsShipyard_1F_Text_CouldUseAdviceFromVeteran:
	.string "BOOTMAR: Danke für die Teile! Ohne\n"
	.string "dich hätte TEAM AQUA die ganze\l"
	.string "Expedition sabotiert.\p"
	.string "Für die neue Fähre bräuchte ich aber\n"
	.string "jemanden, der diese unruhigen Gewässer\l"
	.string "wie seine Westentasche kennt…$"

SlateportCity_SternsShipyard_1F_Text_BrineyJoinedUs:
	.string "BOOTMAR: MR. BRACK hilft uns jetzt\n"
	.string "beim Bau der Fähre!\p"
	.string "Mit seiner Erfahrung halten wir sogar\n"
	.string "den neuen Strömungen stand.$"

SlateportCity_SternsShipyard_1F_Text_FerryIsReady:
	.string "BOOTMAR: Die neue MS TIDE ist fast\n"
	.string "einsatzbereit!\p"
	.string "Selbst wenn das Meer draußen wieder\n"
	.string "unruhig wird - dieser Rumpf hält\l"
	.string "alles aus.$"

SlateportCity_SternsShipyard_1F_Text_DecidedToHelpDock:
	.string "MR. BRACK: Ah, {PLAYER}{KUN}!\n"
	.string "Schön, dich hier zu sehen.\p"
	.string "Seit diesem Ruf auf See wusste ich,\n"
	.string "dass ich nicht ewig in meiner Hütte\l"
	.string "sitzen kann.\p"
	.string "Darum helfe ich BOOTMAR beim Bau der\n"
	.string "Fähre. Mit seiner Technik und meiner\l"
	.string "Erfahrung trotzt sie jeder Strömung!$"

SlateportCity_SternsShipyard_1F_Text_SeaIsLikeLivingThing:
	.string "Jahreszeit, Gezeiten, Strömungen…\n"
	.string "Normalerweise folgt das Meer festen\l"
	.string "Gesetzen.\p"
	.string "Doch in diesen Tagen fühlt es sich\n"
	.string "an, als würde tief unten etwas\l"
	.string "erwachen.$"

SlateportCity_SternsShipyard_1F_Text_GetSeasickEasily:
	.string "Ich werde sehr schnell seekrank.\n"
	.string "Deshalb helfe ich lieber hier aus.$"

