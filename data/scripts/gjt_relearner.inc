@ GJT portable Move Relearner (key item, given with the starter).
@ Level-up and egg moves only: TM and tutor moves stay tied to the Azerite economy.

GJT_EventScript_UseMoveRelearner::
	lockall
	message MoveRelearner_Text_WouldLearnNewMoves
	waitmessage
	goto GJT_Relearner_EventScript_Menu
	end

GJT_Relearner_EventScript_Menu::
	dynmultipush MoveRelearner_Text_LevelUpMoves, 0
	dynmultipush MoveRelearner_Text_EggMoves, 1
	dynmultipush MoveRelearner_Text_SeeYa, 2
	dynmultistack 0, 0, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, GJT_Relearner_EventScript_LevelUp
	case 1, GJT_Relearner_EventScript_Egg
	releaseall
	end

GJT_Relearner_EventScript_LevelUp::
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES
	bufferstring STR_VAR_3, MoveRelearner_Text_LevelUpMoveLWR
	goto GJT_Relearner_EventScript_Teach
	end

GJT_Relearner_EventScript_Egg::
	setmoverelearnerstate MOVE_RELEARNER_EGG_MOVES
	bufferstring STR_VAR_3, MoveRelearner_Text_EggMoveLWR
	goto GJT_Relearner_EventScript_Teach
	end

GJT_Relearner_EventScript_Teach::
	getpartysize
	goto_if_eq VAR_RESULT, 0, GJT_Relearner_EventScript_Done
	msgbox MoveRelearner_Text_ChoosePkmn, MSGBOX_DEFAULT
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, GJT_Relearner_EventScript_Again
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, GJT_Relearner_EventScript_CantEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, GJT_Relearner_EventScript_CantTeach
	msgbox MoveRelearner_Text_WhichXmoveShouldTeach, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto GJT_Relearner_EventScript_Again
	end

GJT_Relearner_EventScript_CantEgg::
	msgbox MoveRelearner_Text_CantTeachMoveToEgg, MSGBOX_AUTOCLOSE
	goto GJT_Relearner_EventScript_Again
	end

GJT_Relearner_EventScript_CantTeach::
	msgbox MoveRelearner_Text_CantTeachMoveToPkmn, MSGBOX_AUTOCLOSE
	goto GJT_Relearner_EventScript_Again
	end

GJT_Relearner_EventScript_Again::
	message MoveRelearner_Text_AnythingElse
	waitmessage
	goto GJT_Relearner_EventScript_Menu
	end

GJT_Relearner_EventScript_Done::
	releaseall
	end
