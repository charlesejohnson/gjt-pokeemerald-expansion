@ GJT game mode: chosen once when you first walk into the new house.
@ FLAG_GJT_QOL_MODE set = Quality of Life, clear = Adventure.

GJT_Mode_EventScript_Choose::
	msgbox GJT_Mode_Text_Intro, MSGBOX_DEFAULT
	message GJT_Mode_Text_Which
	waitmessage
	dynmultipush GJT_Mode_Text_Adventure, 0
	dynmultipush GJT_Mode_Text_QoL, 1
	dynmultistack 0, 0, FALSE, 2, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 1, GJT_Mode_EventScript_QoL
	case 0, GJT_Mode_EventScript_Adventure
	goto GJT_Mode_EventScript_Adventure
	end

GJT_Mode_EventScript_QoL::
	setflag FLAG_GJT_QOL_MODE
	msgbox GJT_Mode_Text_ChoseQoL, MSGBOX_DEFAULT
	return

GJT_Mode_EventScript_Adventure::
	clearflag FLAG_GJT_QOL_MODE
	msgbox GJT_Mode_Text_ChoseAdventure, MSGBOX_DEFAULT
	return

GJT_Mode_Text_Intro:
	.string "Before you settle in...\n"
	.string "how do you want to play?\p"
	.string "ADVENTURE: only Pokémon that battle\n"
	.string "earn Exp. Relearning moves costs\l"
	.string "money. A tougher road.\p"
	.string "QUALITY OF LIFE: the whole party\n"
	.string "shares Exp., Rare Candies and\l"
	.string "Repels never run out, relearning\l"
	.string "moves is free.$"

GJT_Mode_Text_Which:
	.string "Which will it be?$"

GJT_Mode_Text_Adventure:
	.string "Adventure$"

GJT_Mode_Text_QoL:
	.string "Quality of Life$"

GJT_Mode_Text_ChoseAdventure:
	.string "Adventure it is. Good luck out there!$"

GJT_Mode_Text_ChoseQoL:
	.string "Quality of Life it is. Enjoy the ride!$"
