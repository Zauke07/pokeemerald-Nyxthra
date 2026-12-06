Baustelle_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Baustelle_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Baustelle_OnTransition
	.byte 0

@ Nyxthra: Leiter (Wolkenpfad) und Loch (Tiefenstollen) erst nach dem 8. Orden (Juan) frei
Baustelle_OnLoad:
	goto_if_unset FLAG_BADGE08_GET, Baustelle_OnLoad_End
	setmetatile 4, 3, 0x201, FALSE
	setmetatile 15, 5, 0x201, FALSE
Baustelle_OnLoad_End:
	end

Baustelle_OnTransition:
	goto_if_unset FLAG_BADGE08_GET, Baustelle_OnTransition_End
	setvar VAR_TEMP_0, 1
Baustelle_OnTransition_End:
	end

Baustelle_EventScript_TriggerBlockedStairs::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_QuestionMark
	playse SE_PIN	   @ Soundeffekt für das Ausrufezeichen
	waitmovement 0
	delay 16					   @ kurze Pause (~0.25 Sekunden)
	delay 16					   @ noch eine kleine Pause für sichtbare Reaktion
	applymovement LOCALID_PLAYER, Baustelle_Movement_RunUpLook
	waitmovement 0
	msgbox Baustelle_Text_PlayerBlockedStairs, MSGBOX_DEFAULT
	setvar VAR_TEMP_0, 1
	releaseall
	end

Baustelle_Movement_RunUpLook:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_right
	delay_16
	step_end

Baustelle_Text_PlayerBlockedStairs:
	.string "{COLOR PLAYER_CLR}{PLAYER}: Hm… Beide Treppen sind mit\n"
	.string "Steinen umstellt. Da komme ich erstmal\l"
	.string "nicht weiter.\p"
	.string "Merkwürdig…{COLOR WHITE}$"

@ ---------------------------------------------------------------
@ Nyxthra: Bauarbeiter an Leiter und Loch
@ ---------------------------------------------------------------
Baustelle_EventScript_ArbeiterLeiter::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Baustelle_EventScript_ArbeiterLeiterFrei
	msgbox Baustelle_Text_ArbeiterLeiterGesperrt, MSGBOX_DEFAULT
	release
	end

Baustelle_EventScript_ArbeiterLeiterFrei:
	msgbox Baustelle_Text_ArbeiterLeiterFrei, MSGBOX_DEFAULT
	release
	end

Baustelle_EventScript_ArbeiterLoch::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Baustelle_EventScript_ArbeiterLochFrei
	msgbox Baustelle_Text_ArbeiterLochGesperrt, MSGBOX_DEFAULT
	release
	end

Baustelle_EventScript_ArbeiterLochFrei:
	msgbox Baustelle_Text_ArbeiterLochFrei, MSGBOX_DEFAULT
	release
	end

Baustelle_Text_ArbeiterLeiterGesperrt:
	.string "Halt! Die Leiter da führt rauf zum\n"
	.string "Wolkenpfad. Das ist ein uralter Weg\l"
	.string "hoch über den Wolken.\p"
	.string "Der Polier lässt nur Trainer durch,\n"
	.string "die den Schauerorden aus Xeneroville\l"
	.string "haben. Da oben weht ein rauer Wind!$"

Baustelle_Text_ArbeiterLeiterFrei:
	.string "Oh, der Schauerorden! Dann darfst du\n"
	.string "rauf. Wir haben die Felsen vor der\l"
	.string "Leiter schon weggeräumt.\p"
	.string "Über den Wolken sollen ganz besondere\n"
	.string "Pokémon leben. Pass auf dich auf!$"

Baustelle_Text_ArbeiterLochGesperrt:
	.string "Vorsicht, Loch! Da unten liegt der\n"
	.string "Tiefenstollen. Wir graben ihn unter\l"
	.string "dem Meer durch bis nach Moosbach.\p"
	.string "Ohne den Schauerorden aus Xeneroville\n"
	.string "darf da keiner runter. Befehl vom\l"
	.string "Polier!$"

Baustelle_Text_ArbeiterLochFrei:
	.string "Der Tiefenstollen ist fertig! Er führt\n"
	.string "tief unter dem Meer bis nach Moosbach.\p"
	.string "Die Felsen sind weg, du kannst runter.\n"
	.string "Eine richtige Abkürzung!$"
