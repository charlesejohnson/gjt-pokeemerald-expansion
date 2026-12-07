@ GJT game mode: chosen once when you first walk into the new house.
@ FLAG_GJT_QOL_MODE set = Quality of Life, clear = Adventure.

GJT_Mode_EventScript_Choose::
	call GJT_Mode_EventScript_ChooseMode
	call GJT_Mode_EventScript_ChooseStyle
	return

GJT_Mode_EventScript_ChooseMode::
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

GJT_Mode_EventScript_ChooseStyle::
	msgbox GJT_Mode_Text_StyleIntro, MSGBOX_DEFAULT
	message GJT_Mode_Text_Which
	waitmessage
	dynmultipush GJT_Mode_Text_Mixed, 0
	dynmultipush GJT_Mode_Text_Doubles, 1
	dynmultistack 0, 0, FALSE, 2, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 1, GJT_Mode_EventScript_Doubles
	clearflag FLAG_GJT_DOUBLES_MODE
	msgbox GJT_Mode_Text_ChoseMixed, MSGBOX_DEFAULT
	return

GJT_Mode_EventScript_Doubles::
	setflag FLAG_GJT_DOUBLES_MODE
	msgbox GJT_Mode_Text_ChoseDoubles, MSGBOX_DEFAULT
	return

GJT_Mode_EventScript_QoL::
	setflag FLAG_GJT_QOL_MODE
	additem ITEM_INFINITE_CANDY
	additem ITEM_INFINITE_REPEL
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
	.string "earn Exp. A tougher road.\p"
	.string "QUALITY OF LIFE: the whole party\n"
	.string "shares Exp., plus you get an\l"
	.string "Infinite Candy and Infinite Repel.$"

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

GJT_Mode_Text_StyleIntro:
	.string "And how do you like your battles?\p"
	.string "MIXED: the intended game. Some\n"
	.string "trainers fight in doubles, most in\l"
	.string "singles.\p"
	.string "DOUBLES: every trainer with two or\n"
	.string "more POKéMON fights in doubles.\l"
	.string "Not what the game was balanced for!$"

GJT_Mode_Text_Mixed:
	.string "Mixed$"

GJT_Mode_Text_Doubles:
	.string "Doubles$"

GJT_Mode_Text_ChoseMixed:
	.string "Mixed battles. As intended!$"

GJT_Mode_Text_ChoseDoubles:
	.string "Doubles it is. Bring a buddy.$"
