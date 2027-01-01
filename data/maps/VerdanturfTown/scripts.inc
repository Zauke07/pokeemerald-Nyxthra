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
