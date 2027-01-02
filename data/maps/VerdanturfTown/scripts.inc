VerdanturfTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_OnTransition
	.byte 0

VerdanturfTown_OnTransition:
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	end

VerdanturfTown_EventScript_Twin::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_TwinTunnelOpen
	msgbox VerdanturfTown_Text_ManTryingToDigTunnel, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_TwinTunnelOpen::
	msgbox VerdanturfTown_Text_ManDugTunnelForLove, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_Man::
	msgbox VerdanturfTown_Text_AirCleanHere, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Camper::
	msgbox VerdanturfTown_Text_MakeBattleTentDebut, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_BoyTunnelOpen
	msgbox VerdanturfTown_Text_GuyTryingToBustThroughCave, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_BoyTunnelOpen::
	msgbox VerdanturfTown_Text_EasyToGetToRustboroNow, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_TownSign::
	msgbox VerdanturfTown_Text_TownSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_WandasHouseSign::
	msgbox VerdanturfTown_Text_WandasHouse, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_BattleTentSign::
	msgbox VerdanturfTown_Text_BattleTentSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_RusturfTunnelSign::
	msgbox VerdanturfTown_Text_RusturfTunnelSign, MSGBOX_SIGN
	end

VerdanturfTown_Text_ManTryingToDigTunnel::
	.string "Mein Vater hat erzählt, dass die\n"
	.string "FLURMEL im Tunnel jedes Geräusch\l"
	.string "verstärkt spüren.\p"
	.string "Und seit dieser tiefe Ruf durch die\n"
	.string "Berge zieht, sind sie noch unruhiger.\l"
	.string "Darum ruhen die Maschinen im Tunnel.\p"
	.string "Nur ein junger Mann gräbt drinnen\n"
	.string "vorsichtig von Hand weiter.$"

VerdanturfTown_Text_ManDugTunnelForLove::
	.string "Der Durchbruch im METAFLURTUNNEL ist\n"
	.string "geschafft - ganz ohne laute Maschinen,\l"
	.string "damit die FLURMEL Ruhe haben!$"

VerdanturfTown_Text_AirCleanHere::
	.string "Der Wind trägt die Vulkanasche vom\n"
	.string "SCHLOTBERG an WIESENFLUR vorbei.\p"
	.string "Darum kommen viele Menschen zum\n"
	.string "Durchatmen hierher - gerade jetzt,\l"
	.string "wo ganz HOENN so unruhig wirkt.$"

VerdanturfTown_Text_MakeBattleTentDebut::
	.string "Meine POKéMON sind in Topform!\n"
	.string "Im KAMPFCAMP hier prüfe ich, ob wir\l"
	.string "für die Routen im Norden bereit sind.$"

VerdanturfTown_Text_GuyTryingToBustThroughCave::
	.string "Siehst du den Tunneleingang neben dem\n"
	.string "Markt? Dort drinnen versucht jemand,\l"
	.string "den Fels ohne Maschinen zu öffnen.\p"
	.string "Wenn der Weg nach METAROST wieder\n"
	.string "frei ist, spart das allen viel Zeit.$"

VerdanturfTown_Text_EasyToGetToRustboroNow::
	.string "Der METAFLURTUNNEL ist endlich offen!\p"
	.string "Jetzt kommt man direkt nach METAROST\n"
	.string "CITY, ohne den ganzen Umweg übers\l"
	.string "Meer nehmen zu müssen.$"

VerdanturfTown_Text_TownSign::
	.string "WIESENFLUR\n"
	.string "“Das friedliche Dorf im frischen Wind”$"

VerdanturfTown_Text_WandasHouse::
	.string "HEIKES HAUS$"

VerdanturfTown_Text_BattleTentSign::
	.string "KAMPFCAMP WIESENFLUR\n"
	.string "“Vertraue dem Herzen deiner POKéMON!”$"

VerdanturfTown_Text_RusturfTunnelSign::
	.string "METAFLURTUNNEL\n"
	.string "“Verbindung nach METAROST CITY -\l"
	.string "Bauarbeiten zum Schutz der FLURMEL\l"
	.string "ausgesetzt.”$"

@ Nyxthra: Schild vor der Gewächshaus-Arena (Arena 12)
VerdanturfTown_EventScript_GymSign::
	msgbox VerdanturfTown_Text_GymSign, MSGBOX_SIGN
	end

VerdanturfTown_Text_GymSign:
	.string "Gewächshaus-Arena von Wiesenflur -\n"
	.string "Leiter: Nils\p"
	.string "“Der Wind trägt jeden Samen dorthin,\n"
	.string "wo er wachsen soll.”$"

VerdanturfTown_EventScript_NyxNQ3Clara::
	lock
	faceplayer
	goto_if_set FLAG_NYX_NQ3_DONE, VerdanturfTown_EventScript_NyxNQ3ClaraDone
	goto_if_set FLAG_NYX_NQ3_STEP, VerdanturfTown_EventScript_NyxNQ3ClaraReward
	goto_if_set FLAG_NYX_NQ3_STARTED, VerdanturfTown_EventScript_NyxNQ3ClaraWaiting
	msgbox VerdanturfTown_Text_NyxNQ3ClaraIntro, MSGBOX_DEFAULT
	setflag FLAG_NYX_NQ3_STARTED
	release
	end

VerdanturfTown_EventScript_NyxNQ3ClaraWaiting::
	msgbox VerdanturfTown_Text_NyxNQ3ClaraWaiting, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NyxNQ3ClaraReward::
	msgbox VerdanturfTown_Text_NyxNQ3ClaraReward, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_RARE_CANDY, 2
	setflag FLAG_NYX_NQ3_DONE
	msgbox VerdanturfTown_Text_NyxNQ3ClaraAfter, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NyxNQ3ClaraDone::
	msgbox VerdanturfTown_Text_NyxNQ3ClaraDone, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_Text_NyxNQ3ClaraIntro:
	.string "CLARA: Oh je! Ich wollte gerade\n"
	.string "Honiggebäck für WIESENFLUR backen,\l"
	.string "da hat ein Trainer namens JONAS auf\l"
	.string "ROUTE 117 meinen Honigtopf stibitzt!\p"
	.string "Könntest du ihn auf ROUTE 117 stellen\n"
	.string "und mir den Topf zurückholen?$"

VerdanturfTown_Text_NyxNQ3ClaraWaiting:
	.string "CLARA: JONAS treibt sich östlich\n"
	.string "auf ROUTE 117 herum. Bitte hol meinen\l"
	.string "Honigtopf zurück!$"

VerdanturfTown_Text_NyxNQ3ClaraReward:
	.string "CLARA: Mein Blütenhonig - und noch\n"
	.string "ganz unversehrt! Tausend Dank!\p"
	.string "Nimm das hier aus meiner Backstube\n"
	.string "mit auf deine Reise!$"

VerdanturfTown_Text_NyxNQ3ClaraAfter:
	.string "CLARA: Mit WUNDERSAAT und den\n"
	.string "SONDERBONBONS wird dein Team blühen!$"

VerdanturfTown_Text_NyxNQ3ClaraDone:
	.string "CLARA: Der Duft von frischem Gebäck\n"
	.string "liegt endlich wieder über WIESENFLUR!$"
