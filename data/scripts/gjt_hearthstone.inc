GJT_EventScript_UseHearthstone::
	lockall
	special GjtHearthstoneMode
	goto_if_eq VAR_RESULT, 0, GJT_Hearthstone_EventScript_NoReturn
	goto_if_eq VAR_RESULT, 2, GJT_Hearthstone_EventScript_Return
	msgbox GJT_Hearthstone_Text_Home, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GJT_Hearthstone_EventScript_Cancel
	closemessage
	playse SE_WARP_IN
	special GjtHearthstoneWarp
	waitstate
	end

GJT_Hearthstone_EventScript_Return::
	msgbox GJT_Hearthstone_Text_Return, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GJT_Hearthstone_EventScript_Cancel
	closemessage
	playse SE_WARP_IN
	special GjtHearthstoneWarp
	waitstate
	end

GJT_Hearthstone_EventScript_NoReturn::
	msgbox GJT_Hearthstone_Text_NoReturn, MSGBOX_DEFAULT
	releaseall
	end

GJT_Hearthstone_EventScript_Cancel::
	releaseall
	end

GJT_Hearthstone_Text_Home:
	.string "The HEARTHSTONE glows warmly.\p"
	.string "Teleport to LITTLEROOT TOWN?\n"
	.string "You can come back here after.$"

GJT_Hearthstone_Text_Return:
	.string "The HEARTHSTONE remembers where\n"
	.string "you left off.\p"
	.string "Teleport back there?$"

GJT_Hearthstone_Text_NoReturn:
	.string "You're already home.\n"
	.string "The HEARTHSTONE has nowhere else\l"
	.string "to take you.$"
