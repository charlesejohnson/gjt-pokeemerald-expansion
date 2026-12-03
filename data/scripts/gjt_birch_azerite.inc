@ GJT: Prof. Birch trades Azerite Slivers for rewards.
@ Prices: Spec Stone 5, new class 10 (TM tiers 2/5/8 to follow). See wow-docs/design/azerite-and-relearner.md

GJT_Birch_EventScript_Azerite::
	msgbox GJT_Birch_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_BirchRegular
GJT_Birch_EventScript_Menu::
	dynmultipush GJT_Birch_Text_MenuSpecStone, 0
	dynmultipush GJT_Birch_Text_MenuClass, 1
	dynmultipush GJT_Birch_Text_MenuCancel, 2
	dynmultistack 0, 0, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, GJT_Birch_EventScript_BuySpecStone
	case 1, GJT_Birch_EventScript_ClassMenu
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchRegular
	end

GJT_Birch_EventScript_NotEnough::
	msgbox GJT_Birch_Text_NotEnough, MSGBOX_DEFAULT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Again::
	checkitem ITEM_AZERITE_SLIVER
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_Done
	message GJT_Birch_Text_Anything
	waitmessage
	goto GJT_Birch_EventScript_Menu
	end

GJT_Birch_EventScript_Done::
	msgbox GJT_Birch_Text_Thanks, MSGBOX_DEFAULT
	release
	end

GJT_Birch_EventScript_BuySpecStone::
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_SPECIALIZATION_STONE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_SPECIALIZATION_STONE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_NoRoom::
	msgbox GJT_Birch_Text_NoRoom, MSGBOX_DEFAULT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_ClassMenu::
	dynmultipush GJT_Birch_Text_Class0, 0
	dynmultipush GJT_Birch_Text_Class1, 1
	dynmultipush GJT_Birch_Text_Class2, 2
	dynmultipush GJT_Birch_Text_Class3, 3
	dynmultipush GJT_Birch_Text_Class4, 4
	dynmultipush GJT_Birch_Text_Class5, 5
	dynmultipush GJT_Birch_Text_Class6, 6
	dynmultipush GJT_Birch_Text_Class7, 7
	dynmultipush GJT_Birch_Text_MenuCancel, 8
	dynmultistack 0, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, GJT_Birch_EventScript_Class0
	case 1, GJT_Birch_EventScript_Class1
	case 2, GJT_Birch_EventScript_Class2
	case 3, GJT_Birch_EventScript_Class3
	case 4, GJT_Birch_EventScript_Class4
	case 5, GJT_Birch_EventScript_Class5
	case 6, GJT_Birch_EventScript_Class6
	case 7, GJT_Birch_EventScript_Class7
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class0::
	setvar VAR_0x8004, 0
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_DEATHKNIGHT, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 0
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass0, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class1::
	setvar VAR_0x8004, 1
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_MAGE, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 1
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass1, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class2::
	setvar VAR_0x8004, 2
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_WARRIOR, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 2
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass2, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class3::
	setvar VAR_0x8004, 3
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_SHAMAN, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 3
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass3, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class4::
	setvar VAR_0x8004, 4
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_DRUID, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 4
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass4, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class5::
	setvar VAR_0x8004, 5
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_MONK, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 5
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass5, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class6::
	setvar VAR_0x8004, 6
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_PALADIN, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 6
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass6, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_Class7::
	setvar VAR_0x8004, 7
	special GjtBirchClassClaimed
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_AlreadyClass
	checkitem ITEM_AZERITE_SLIVER, 10
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	givemon SPECIES_HUNTER, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeitem ITEM_AZERITE_SLIVER, 10
	setvar VAR_0x8004, 7
	special GjtBirchClassClaim
	playfanfare MUS_OBTAIN_ITEM
	msgbox GJT_Birch_Text_GotClass7, MSGBOX_DEFAULT
	waitfanfare
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_AlreadyClass::
	msgbox GJT_Birch_Text_AlreadyClass, MSGBOX_DEFAULT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_Text_Offer:
	.string "PROF. BIRCH: Is that AZERITE?\n"
	.string "Fascinating! I'll trade ye fer it.\p"
	.string "Spec Stone: 5. A new class: 10.\n"
	.string "Shall we?$"

GJT_Birch_Text_Anything:
	.string "Anything else?$"

GJT_Birch_Text_Thanks:
	.string "Splendid! Come back with more!$"

GJT_Birch_Text_NotEnough:
	.string "Och, ye need more AZERITE fer that.$"

GJT_Birch_Text_NoRoom:
	.string "Yer BAG is full, laddie.$"

GJT_Birch_Text_AlreadyClass:
	.string "Ye've already taken that one from\n"
	.string "me. Pick another!$"

GJT_Birch_Text_MenuSpecStone:
	.string "SPEC STONE (5)$"

GJT_Birch_Text_MenuClass:
	.string "NEW CLASS (10)$"

GJT_Birch_Text_MenuCancel:
	.string "CANCEL$"

GJT_Birch_Text_Class0:
	.string "DEATH KNIGHT$"

GJT_Birch_Text_GotClass0:
	.string "{PLAYER} received a DEATH KNIGHT!$"

GJT_Birch_Text_Class1:
	.string "MAGE$"

GJT_Birch_Text_GotClass1:
	.string "{PLAYER} received a MAGE!$"

GJT_Birch_Text_Class2:
	.string "WARRIOR$"

GJT_Birch_Text_GotClass2:
	.string "{PLAYER} received a WARRIOR!$"

GJT_Birch_Text_Class3:
	.string "SHAMAN$"

GJT_Birch_Text_GotClass3:
	.string "{PLAYER} received a SHAMAN!$"

GJT_Birch_Text_Class4:
	.string "DRUID$"

GJT_Birch_Text_GotClass4:
	.string "{PLAYER} received a DRUID!$"

GJT_Birch_Text_Class5:
	.string "MONK$"

GJT_Birch_Text_GotClass5:
	.string "{PLAYER} received a MONK!$"

GJT_Birch_Text_Class6:
	.string "PALADIN$"

GJT_Birch_Text_GotClass6:
	.string "{PLAYER} received a PALADIN!$"

GJT_Birch_Text_Class7:
	.string "HUNTER$"

GJT_Birch_Text_GotClass7:
	.string "{PLAYER} received a HUNTER!$"

