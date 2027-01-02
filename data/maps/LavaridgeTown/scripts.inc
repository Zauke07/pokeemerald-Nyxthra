LavaridgeTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavaridgeTown_OnFrame
	.byte 0

LavaridgeTown_OnTransition:
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	call_if_set FLAG_WHITEOUT_TO_LAVARIDGE, LavaridgeTown_EventScript_ClearLavaridgeWhiteOut
	call_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, LavaridgeTown_EventScript_ShowMtChimneyTrainers
	call Common_EventScript_SetupRivalGfxId_FromPlayerStyle
	call Common_EventScript_SetupRivalOnBikeGfxId
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_CheckSetRivalPos
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_HideMapNamePopup
	end

LavaridgeTown_EventScript_ClearLavaridgeWhiteOut::
	clearflag FLAG_WHITEOUT_TO_LAVARIDGE
	return

LavaridgeTown_EventScript_CheckSetRivalPos::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 9, LavaridgeTown_EventScript_SetRivalPos
	return

LavaridgeTown_EventScript_SetRivalPos::
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL, 11, 9
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL_ON_BIKE, 9, 8
	setobjectmovementtype LOCALID_LAVARIDGE_RIVAL_ON_BIKE, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_HIDE_LAVARIDGE_TOWN_RIVAL
	return

LavaridgeTown_EventScript_ShowMtChimneyTrainers::
	clearflag FLAG_HIDE_MT_CHIMNEY_TRAINERS
	return

LavaridgeTown_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

LavaridgeTown_OnFrame:
	map_script_2 VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_RivalGiveGoGoggles
	.2byte 0

LavaridgeTown_EventScript_RivalGiveGoGoggles::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalNoticePlayer
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExitHerbShop
	delay 20
	lockall
	call Common_EventScript_SetupRivalMusic
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer2
	
	goto_if_eq VAR_RESULT, STYLE_BRENDAN, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_MAY, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_RED, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_LEAF, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_ETHAN, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_LYRA, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_LUCAS, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_DAWN, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_HILBERT, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_HILDA, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_NATE, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_ROSA, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_CALEM, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_SERENA, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_ELIO, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_SELENE, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_VICTOR, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_GLORIA, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_FLORIAN, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, STYLE_JULIANA, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	end

LavaridgeTown_EventScript_MayGiveGoGoggles::
	msgbox LavaridgeTown_Text_MayNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_MayExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_BrendanGiveGoGoggles::
	msgbox LavaridgeTown_Text_BrendanNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_RivalExit::
	closemessage
	removeobject LOCALID_LAVARIDGE_RIVAL
	addobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	delay 30
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit2
	removeobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	setvar VAR_LAVARIDGE_TOWN_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LavaridgeTown_EventScript_RivalNoticePlayer::
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExitHerbShop::
	opendoor 12, 15
	waitdooranim
	setvar VAR_0x8004, LOCALID_LAVARIDGE_RIVAL
	spawnrival_style
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalExitHerbShop
	waitmovement 0
	closedoor 12, 15
	waitdooranim
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer1::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer2::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer2
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit1::
	applymovement LOCALID_PLAYER, LavaridgeTown_Movement_PlayerWatchRivalExit
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit2::
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit2
	waitmovement 0
	return

LavaridgeTown_Movement_RivalExit2:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

LavaridgeTown_Movement_PlayerWatchRivalExit:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LavaridgeTown_Movement_RivalExit1:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

LavaridgeTown_Movement_RivalApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

LavaridgeTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	walk_up
	step_end

LavaridgeTown_Movement_RivalExitHerbShop:
	walk_down
	step_end

LavaridgeTown_EventScript_HotSpringsTrigger::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_SOUTH, LavaridgeTown_EventScript_EnteredHotSprings
	end

LavaridgeTown_EventScript_EnteredHotSprings::
	incrementgamestat GAME_STAT_ENTERED_HOT_SPRINGS
	end

LavaridgeTown_EventScript_ExpertM::
	msgbox LavaridgeTown_Text_HotSpringsNeverRunDry, MSGBOX_NPC
	end

LavaridgeTown_EventScript_OldMan::
	msgbox LavaridgeTown_Text_PokemonNippedBackside, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_Twin::
	msgbox LavaridgeTown_Text_BatheInHotSpringsEveryDay, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman1::
	msgbox LavaridgeTown_Text_IfPokemonInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman2::
	msgbox LavaridgeTown_Text_HotSpringsClaims, MSGBOX_NPC
	end

LavaridgeTown_EventScript_ExpertF::
	msgbox LavaridgeTown_Text_OhYouLikeHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_EggWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LAVARIDGE_EGG, LavaridgeTown_EventScript_ReceivedEgg
	msgbox LavaridgeTown_Text_HaveEggWillYouTakeIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_DeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_EventScript_NoRoomForEgg
	msgbox LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_LAVARIDGE_EGG
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_WYNAUT
	release
	end

LavaridgeTown_EventScript_ReceivedEgg::
	msgbox LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NoRoomForEgg::
	msgbox LavaridgeTown_Text_NoRoomForThisEgg, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_DeclineEgg::
	msgbox LavaridgeTown_Text_AsYouWishThen, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TownSign::
	msgbox LavaridgeTown_Text_TownSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_GymSign::
	msgbox LavaridgeTown_Text_GymSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HerbShopSign::
	msgbox LavaridgeTown_Text_HerbShopSign, MSGBOX_SIGN
	end

LavaridgeTown_Text_MayNiceBadgesTakeThis::
	.string "{COLOR RIVAL_CLR}{RIVAL}: {PLAYER}{KUN}! Endlich sehe ich\n"
	.string "dich wieder!\p"
	.string "Die Beben vom SCHLOTBERG waren bis\n"
	.string "hier hinunter zu spüren - und jetzt\l"
	.string "hast du nicht nur TEAM MAGMA gestoppt,\l"
	.string "sondern auch FLAVIAs Orden geholt!\p"
	.string "Hier, nimm das mit. Das wirst du auf\n"
	.string "ROUTE 111 gut gebrauchen können.{COLOR DARK_GRAY}$"

LavaridgeTown_Text_MayExplainGoGogglesChallengeDad::
	.string "{COLOR RIVAL_CLR}{RIVAL}: Das ist ein WÜSTENGLAS. Damit\n"
	.string "kommst du sicher durch den Sandsturm\l"
	.string "auf ROUTE 111.\p"
	.string "Gerüchten zufolge wurden dort draußen\n"
	.string "ebenfalls seltsame Werte gemessen…\p"
	.string "Ich selbst mache mich jetzt auf den\n"
	.string "Weg nach BLÜTENBURG CITY, um deinen\l"
	.string "Vater herauszufordern. Wenn wir\l"
	.string "mithalten wollen, brauchen wir jede\l"
	.string "Erfahrung. Wir sehen uns, {PLAYER}{KUN}!{COLOR DARK_GRAY}$"

LavaridgeTown_Text_BrendanNiceBadgesTakeThis::
	.string "{COLOR RIVAL_CLR}{RIVAL}: {PLAYER}! Gut, dass du heil vom\n"
	.string "SCHLOTBERG zurück bist.\p"
	.string "Dass du MARC oben gestoppt und auch\n"
	.string "noch FLAVIA besiegt hast, spricht sich\l"
	.string "hier schon herum.\p"
	.string "Hier - ich habe etwas besorgt, das\n"
	.string "dir in der Wüste hilft.{COLOR DARK_GRAY}$"

LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad::
	.string "{COLOR RIVAL_CLR}{RIVAL}: Mit diesem WÜSTENGLAS hält dich\n"
	.string "der Sandsturm auf ROUTE 111 nicht\l"
	.string "mehr auf.\p"
	.string "Ich ziehe jetzt Richtung BLÜTENBURG\n"
	.string "CITY, um deinen Vater in der ARENA\l"
	.string "herauszufordern. Du solltest das auch\l"
	.string "versuchen, sobald du bereit bist.\p"
	.string "Bleib vorsichtig, {PLAYER}!{COLOR DARK_GRAY}$"

LavaridgeTown_Text_HaveEggWillYouTakeIt::
	.string "Ich hüte hier schon eine ganze Weile\n"
	.string "dieses POKéMON-EI im warmen Sand.\p"
	.string "Aber Wärme allein reicht wohl nicht -\n"
	.string "es braucht Bewegung und starke\l"
	.string "Gefährten an seiner Seite.\p"
	.string "Du wirkst wie jemand, dem man ein\n"
	.string "junges Leben anvertrauen kann. Nimmst\l"
	.string "du dieses EI mit auf deine Reise?$"

LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg::
	.string "Wunderbar! Geh viel mit ihm spazieren\n"
	.string "- dann schlüpft es bestimmt bald!$"

LavaridgeTown_Text_NoRoomForThisEgg::
	.string "Oh, du hast gerade keinen Platz mehr\n"
	.string "im Team. Komm einfach wieder, wenn\l"
	.string "du einen Platz frei hast!$"

LavaridgeTown_Text_AsYouWishThen::
	.string "Verstehe… Ich passe weiter gut auf\n"
	.string "das EI auf. Sag einfach Bescheid,\l"
	.string "falls du es dir anders überlegst.$"

LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare::
	.string "In der PENSION auf ROUTE 117 werden\n"
	.string "manchmal POKéMON-EIER gefunden - ein\l"
	.string "kleines Wunder in unruhigen Zeiten.$"

LavaridgeTown_Text_HotSpringsNeverRunDry::
	.string "Das Wasser der heißen Quellen wird\n"
	.string "direkt vom SCHLOTBERG erwärmt.\p"
	.string "Als der Berg eben bebte, wurde das\n"
	.string "Becken plötzlich kochend heiß - zum\l"
	.string "Glück hat sich alles wieder beruhigt!$"

LavaridgeTown_Text_PokemonNippedBackside::
	.string "Sich im warmen Sand zu entspannen ist\n"
	.string "herrlich… Au! Hey, da hat mich gerade\l"
	.string "ein kleines POKéMON gezwickt!$"

LavaridgeTown_Text_OhYouLikeHotSprings::
	.string "Magst du die heißen Quellen auch?\n"
	.string "Nach einem harten Aufstieg gibt es\l"
	.string "nichts Besseres zum Durchatmen.$"

LavaridgeTown_Text_BatheInHotSpringsEveryDay::
	.string "Ich bade jeden Tag hier - das hält\n"
	.string "Körper und Geist genauso wach wie\l"
	.string "FLAVIAs Feuer-POKéMON!$"

LavaridgeTown_Text_IfPokemonInHotSprings::
	.string "Stell dir vor, die Menschen müssten\n"
	.string "auf die Wärme des Vulkans verzichten -\l"
	.string "oder er bräche aus. Beides wäre fatal.$"

LavaridgeTown_Text_HotSpringsClaims::
	.string "Man sagt, das Quellwasser vertreibt\n"
	.string "Müdigkeit und Sorgen. Gerade heute\l"
	.string "können wir das alle gut gebrauchen!$"

LavaridgeTown_Text_TownSign::
	.string "BAD LAVASTADT\n"
	.string "“Heilende Quellen am Fuß des\l"
	.string "SCHLOTBERGS”$"

LavaridgeTown_Text_GymSign::
	.string "POKéMON-ARENA BAD LAVASTADT\n"
	.string "LEITERIN: FLAVIA\l"
	.string "“Eine Flamme voller Leidenschaft!”$"

LavaridgeTown_Text_HerbShopSign::
	.string "POKéMON-KRÄUTERLADEN\n"
	.string "“Bitter im Geschmack, stark in der\l"
	.string "Wirkung!”$"

LavaridgeTown_Text_ReceivedTheEgg::
	.string "{PLAYER} nimmt das POKéMON-EI\n"
	.string "behutsam entgegen!$"

LavaridgeTown_EventScript_VulkanwachtSign::
	msgbox LavaridgeTown_Text_VulkanwachtSign, MSGBOX_SIGN
	end

LavaridgeTown_Text_VulkanwachtSign:
	.string "VULKANWACHT\n"
	.string "Beobachtung des SCHLOTBERGS.$"

LavaridgeTown_EventScript_NyxAtmoKarl::
	msgbox LavaridgeTown_Text_NyxAtmoKarl, MSGBOX_NPC
	end

LavaridgeTown_Text_NyxAtmoKarl:
	.string "OPA KARL: Oben am SCHLOTBERG zanken\n"
	.string "sich die Teams, und ich liege hier\l"
	.string "im heißen Wasser.\p"
	.string "Glaub mir: Kein Schurke der Welt ist\n"
	.string "entspannter als ein warmes Bad!$"
