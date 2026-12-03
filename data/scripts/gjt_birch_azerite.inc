@ GJT: Prof. Birch trades Azerite Slivers for rewards.
@ Prices: Spec Stone 5, new class 10, TMs weak 2 / medium 5 / strong 8 (v0.1.83). See wow-docs/design/azerite-and-relearner.md

GJT_Birch_EventScript_Azerite::
	msgbox GJT_Birch_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_BirchRegular
GJT_Birch_EventScript_Menu::
	dynmultipush GJT_Birch_Text_MenuTMWeak, 0
	dynmultipush GJT_Birch_Text_MenuTMMedium, 1
	dynmultipush GJT_Birch_Text_MenuTMStrong, 2
	dynmultipush GJT_Birch_Text_MenuSpecStone, 3
	dynmultipush GJT_Birch_Text_MenuClass, 4
	dynmultipush GJT_Birch_Text_MenuCancel, 5
	dynmultistack 0, 0, FALSE, 6, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, GJT_Birch_EventScript_TMWeakMenu
	case 1, GJT_Birch_EventScript_TMMediumMenu
	case 2, GJT_Birch_EventScript_TMStrongMenu
	case 3, GJT_Birch_EventScript_BuySpecStone
	case 4, GJT_Birch_EventScript_ClassMenu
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
	.string "TMs: 2, 5 or 8. Spec Stone: 5.\n"
	.string "A new class: 10. Shall we?$"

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


GJT_Birch_EventScript_TMWeakMenu::
	dynmultipush GJT_Birch_Text_TM51, 0
	dynmultipush GJT_Birch_Text_TM52, 1
	dynmultipush GJT_Birch_Text_TM53, 2
	dynmultipush GJT_Birch_Text_TM54, 3
	dynmultipush GJT_Birch_Text_TM55, 4
	dynmultipush GJT_Birch_Text_TM56, 5
	dynmultipush GJT_Birch_Text_TM57, 6
	dynmultipush GJT_Birch_Text_TM58, 7
	dynmultipush GJT_Birch_Text_TM59, 8
	dynmultipush GJT_Birch_Text_TM60, 9
	dynmultipush GJT_Birch_Text_TM61, 10
	dynmultipush GJT_Birch_Text_TM62, 11
	dynmultipush GJT_Birch_Text_TM63, 12
	dynmultipush GJT_Birch_Text_TM64, 13
	dynmultipush GJT_Birch_Text_TM65, 14
	dynmultipush GJT_Birch_Text_MenuCancel, 15
	dynmultistack 0, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, GJT_Birch_EventScript_BuyTM51
	case 1, GJT_Birch_EventScript_BuyTM52
	case 2, GJT_Birch_EventScript_BuyTM53
	case 3, GJT_Birch_EventScript_BuyTM54
	case 4, GJT_Birch_EventScript_BuyTM55
	case 5, GJT_Birch_EventScript_BuyTM56
	case 6, GJT_Birch_EventScript_BuyTM57
	case 7, GJT_Birch_EventScript_BuyTM58
	case 8, GJT_Birch_EventScript_BuyTM59
	case 9, GJT_Birch_EventScript_BuyTM60
	case 10, GJT_Birch_EventScript_BuyTM61
	case 11, GJT_Birch_EventScript_BuyTM62
	case 12, GJT_Birch_EventScript_BuyTM63
	case 13, GJT_Birch_EventScript_BuyTM64
	case 14, GJT_Birch_EventScript_BuyTM65
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_TMMediumMenu::
	dynmultipush GJT_Birch_Text_TM66, 0
	dynmultipush GJT_Birch_Text_TM67, 1
	dynmultipush GJT_Birch_Text_TM68, 2
	dynmultipush GJT_Birch_Text_TM69, 3
	dynmultipush GJT_Birch_Text_TM70, 4
	dynmultipush GJT_Birch_Text_TM71, 5
	dynmultipush GJT_Birch_Text_TM72, 6
	dynmultipush GJT_Birch_Text_TM73, 7
	dynmultipush GJT_Birch_Text_TM74, 8
	dynmultipush GJT_Birch_Text_TM75, 9
	dynmultipush GJT_Birch_Text_TM76, 10
	dynmultipush GJT_Birch_Text_TM77, 11
	dynmultipush GJT_Birch_Text_TM78, 12
	dynmultipush GJT_Birch_Text_TM79, 13
	dynmultipush GJT_Birch_Text_TM80, 14
	dynmultipush GJT_Birch_Text_TM81, 15
	dynmultipush GJT_Birch_Text_TM82, 16
	dynmultipush GJT_Birch_Text_TM83, 17
	dynmultipush GJT_Birch_Text_TM84, 18
	dynmultipush GJT_Birch_Text_TM85, 19
	dynmultipush GJT_Birch_Text_MenuCancel, 20
	dynmultistack 0, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, GJT_Birch_EventScript_BuyTM66
	case 1, GJT_Birch_EventScript_BuyTM67
	case 2, GJT_Birch_EventScript_BuyTM68
	case 3, GJT_Birch_EventScript_BuyTM69
	case 4, GJT_Birch_EventScript_BuyTM70
	case 5, GJT_Birch_EventScript_BuyTM71
	case 6, GJT_Birch_EventScript_BuyTM72
	case 7, GJT_Birch_EventScript_BuyTM73
	case 8, GJT_Birch_EventScript_BuyTM74
	case 9, GJT_Birch_EventScript_BuyTM75
	case 10, GJT_Birch_EventScript_BuyTM76
	case 11, GJT_Birch_EventScript_BuyTM77
	case 12, GJT_Birch_EventScript_BuyTM78
	case 13, GJT_Birch_EventScript_BuyTM79
	case 14, GJT_Birch_EventScript_BuyTM80
	case 15, GJT_Birch_EventScript_BuyTM81
	case 16, GJT_Birch_EventScript_BuyTM82
	case 17, GJT_Birch_EventScript_BuyTM83
	case 18, GJT_Birch_EventScript_BuyTM84
	case 19, GJT_Birch_EventScript_BuyTM85
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_TMStrongMenu::
	dynmultipush GJT_Birch_Text_TM86, 0
	dynmultipush GJT_Birch_Text_TM87, 1
	dynmultipush GJT_Birch_Text_TM88, 2
	dynmultipush GJT_Birch_Text_TM89, 3
	dynmultipush GJT_Birch_Text_TM90, 4
	dynmultipush GJT_Birch_Text_TM91, 5
	dynmultipush GJT_Birch_Text_TM92, 6
	dynmultipush GJT_Birch_Text_TM93, 7
	dynmultipush GJT_Birch_Text_TM94, 8
	dynmultipush GJT_Birch_Text_TM95, 9
	dynmultipush GJT_Birch_Text_TM96, 10
	dynmultipush GJT_Birch_Text_TM97, 11
	dynmultipush GJT_Birch_Text_TM98, 12
	dynmultipush GJT_Birch_Text_TM99, 13
	dynmultipush GJT_Birch_Text_TM100, 14
	dynmultipush GJT_Birch_Text_MenuCancel, 15
	dynmultistack 0, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, GJT_Birch_EventScript_BuyTM86
	case 1, GJT_Birch_EventScript_BuyTM87
	case 2, GJT_Birch_EventScript_BuyTM88
	case 3, GJT_Birch_EventScript_BuyTM89
	case 4, GJT_Birch_EventScript_BuyTM90
	case 5, GJT_Birch_EventScript_BuyTM91
	case 6, GJT_Birch_EventScript_BuyTM92
	case 7, GJT_Birch_EventScript_BuyTM93
	case 8, GJT_Birch_EventScript_BuyTM94
	case 9, GJT_Birch_EventScript_BuyTM95
	case 10, GJT_Birch_EventScript_BuyTM96
	case 11, GJT_Birch_EventScript_BuyTM97
	case 12, GJT_Birch_EventScript_BuyTM98
	case 13, GJT_Birch_EventScript_BuyTM99
	case 14, GJT_Birch_EventScript_BuyTM100
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM51::
	checkitem ITEM_TM_CHIMAERA_SHOT
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_CHIMAERA_SHOT
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_CHIMAERA_SHOT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM52::
	checkitem ITEM_TM_CONCUSSIVE_SHOT
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_CONCUSSIVE_SHOT
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_CONCUSSIVE_SHOT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM53::
	checkitem ITEM_TM_PHOENIX_FLAMES
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_PHOENIX_FLAMES
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_PHOENIX_FLAMES
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM54::
	checkitem ITEM_TM_MOONFIRE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_MOONFIRE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_MOONFIRE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM55::
	checkitem ITEM_TM_TIGER_PALM
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_TIGER_PALM
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_TIGER_PALM
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM56::
	checkitem ITEM_TM_BATTLE_SHOUT
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_BATTLE_SHOUT
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_BATTLE_SHOUT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM57::
	checkitem ITEM_TM_BLACKOUT_KICK
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_BLACKOUT_KICK
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_BLACKOUT_KICK
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM58::
	checkitem ITEM_TM_FLAME_SHOCK
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_FLAME_SHOCK
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_FLAME_SHOCK
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM59::
	checkitem ITEM_TM_AMS
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_AMS
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_AMS
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM60::
	checkitem ITEM_TM_WRATH
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_WRATH
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_WRATH
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM61::
	checkitem ITEM_TM_ICEBOUND_FORTITUDE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_ICEBOUND_FORTITUDE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_ICEBOUND_FORTITUDE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM62::
	checkitem ITEM_TM_ICE_LANCE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_ICE_LANCE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_ICE_LANCE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM63::
	checkitem ITEM_TM_WAR_WHIRLWIND
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_WAR_WHIRLWIND
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_WAR_WHIRLWIND
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM64::
	checkitem ITEM_TM_SERPENT_STING
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_SERPENT_STING
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_SERPENT_STING
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM65::
	checkitem ITEM_TM_ARCANE_MISSILES
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 2
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_ARCANE_MISSILES
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 2
	giveitem ITEM_TM_ARCANE_MISSILES
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM66::
	checkitem ITEM_TM_DISENGAGE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_DISENGAGE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_DISENGAGE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM67::
	checkitem ITEM_TM_STEADY_SHOT
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_STEADY_SHOT
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_STEADY_SHOT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM68::
	checkitem ITEM_TM_CONSUMPTION
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_CONSUMPTION
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_CONSUMPTION
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM69::
	checkitem ITEM_TM_LIGHTNING_BOLT
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_LIGHTNING_BOLT
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_LIGHTNING_BOLT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM70::
	checkitem ITEM_TM_STORMSTRIKE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_STORMSTRIKE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_STORMSTRIKE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM71::
	checkitem ITEM_TM_HOLY_SHOCK
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_HOLY_SHOCK
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_HOLY_SHOCK
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM72::
	checkitem ITEM_TM_RING_OF_PEACE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_RING_OF_PEACE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_RING_OF_PEACE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM73::
	checkitem ITEM_TM_STARSURGE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_STARSURGE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_STARSURGE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM74::
	checkitem ITEM_TM_RAPTOR_STRIKE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_RAPTOR_STRIKE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_RAPTOR_STRIKE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM75::
	checkitem ITEM_TM_BLAST_WAVE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_BLAST_WAVE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_BLAST_WAVE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM76::
	checkitem ITEM_TM_KEG_SMASH
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_KEG_SMASH
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_KEG_SMASH
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM77::
	checkitem ITEM_TM_REJUVENATION
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_REJUVENATION
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_REJUVENATION
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM78::
	checkitem ITEM_TM_STARFIRE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_STARFIRE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_STARFIRE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM79::
	checkitem ITEM_TM_WILD_GROWTH
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_WILD_GROWTH
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_WILD_GROWTH
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM80::
	checkitem ITEM_TM_EARTH_SHOCK
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_EARTH_SHOCK
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_EARTH_SHOCK
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM81::
	checkitem ITEM_TM_MARROWREND
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_MARROWREND
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_MARROWREND
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM82::
	checkitem ITEM_TM_FROST_SHOCK
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_FROST_SHOCK
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_FROST_SHOCK
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM83::
	checkitem ITEM_TM_SNAKE_TRAP
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_SNAKE_TRAP
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_SNAKE_TRAP
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM84::
	checkitem ITEM_TM_AVENGERS_SHIELD
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_AVENGERS_SHIELD
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_AVENGERS_SHIELD
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM85::
	checkitem ITEM_TM_RIPTIDE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 5
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_RIPTIDE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 5
	giveitem ITEM_TM_RIPTIDE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM86::
	checkitem ITEM_TM_REPENTANCE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_REPENTANCE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_REPENTANCE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM87::
	checkitem ITEM_TM_PYROBLAST
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_PYROBLAST
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_PYROBLAST
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM88::
	checkitem ITEM_TM_SEARING_TOTEM
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_SEARING_TOTEM
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_SEARING_TOTEM
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM89::
	checkitem ITEM_TM_WINDFURY_TOTEM
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_WINDFURY_TOTEM
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_WINDFURY_TOTEM
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM90::
	checkitem ITEM_TM_ARMY_OF_THE_DEAD
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_ARMY_OF_THE_DEAD
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_ARMY_OF_THE_DEAD
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM91::
	checkitem ITEM_TM_HOWLING_BLAST
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_HOWLING_BLAST
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_HOWLING_BLAST
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM92::
	checkitem ITEM_TM_OBLITERATE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_OBLITERATE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_OBLITERATE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM93::
	checkitem ITEM_TM_SUNDER_ARMOR
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_SUNDER_ARMOR
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_SUNDER_ARMOR
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM94::
	checkitem ITEM_TM_SUMMON_GARGOYLE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_SUMMON_GARGOYLE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_SUMMON_GARGOYLE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM95::
	checkitem ITEM_TM_ARCANE_ORB
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_ARCANE_ORB
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_ARCANE_ORB
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM96::
	checkitem ITEM_TM_POLYMORPH
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_POLYMORPH
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_POLYMORPH
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM97::
	checkitem ITEM_TM_STONESKIN_TOTEM
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_STONESKIN_TOTEM
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_STONESKIN_TOTEM
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM98::
	checkitem ITEM_TM_SPELL_REFLECT
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_SPELL_REFLECT
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_SPELL_REFLECT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM99::
	checkitem ITEM_TM_HEALING_STREAM_TOTEM
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_HEALING_STREAM_TOTEM
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_HEALING_STREAM_TOTEM
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_BuyTM100::
	checkitem ITEM_TM_HEALING_WAVE
	goto_if_eq VAR_RESULT, TRUE, GJT_Birch_EventScript_HaveTM
	checkitem ITEM_AZERITE_SLIVER, 8
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NotEnough
	checkitemspace ITEM_TM_HEALING_WAVE
	goto_if_eq VAR_RESULT, FALSE, GJT_Birch_EventScript_NoRoom
	removeitem ITEM_AZERITE_SLIVER, 8
	giveitem ITEM_TM_HEALING_WAVE
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_EventScript_HaveTM::
	msgbox GJT_Birch_Text_HaveTM, MSGBOX_DEFAULT
	goto GJT_Birch_EventScript_Again
	end

GJT_Birch_Text_HaveTM:
	.string "Ye've already got that TM!$"

GJT_Birch_Text_MenuTMWeak:
	.string "WEAK TM (2)$"

GJT_Birch_Text_MenuTMMedium:
	.string "MEDIUM TM (5)$"

GJT_Birch_Text_MenuTMStrong:
	.string "STRONG TM (8)$"

GJT_Birch_Text_TM51:
	.string "TM51 CHIMAERA SHOT$"

GJT_Birch_Text_TM52:
	.string "TM52 CONCUSSIVE SHOT$"

GJT_Birch_Text_TM53:
	.string "TM53 PHOENIX FLAMES$"

GJT_Birch_Text_TM54:
	.string "TM54 MOONFIRE$"

GJT_Birch_Text_TM55:
	.string "TM55 TIGER PALM$"

GJT_Birch_Text_TM56:
	.string "TM56 BATTLE SHOUT$"

GJT_Birch_Text_TM57:
	.string "TM57 BLACKOUT KICK$"

GJT_Birch_Text_TM58:
	.string "TM58 FLAME SHOCK$"

GJT_Birch_Text_TM59:
	.string "TM59 AMS$"

GJT_Birch_Text_TM60:
	.string "TM60 WRATH$"

GJT_Birch_Text_TM61:
	.string "TM61 ICEBOUND FORT.$"

GJT_Birch_Text_TM62:
	.string "TM62 ICE LANCE$"

GJT_Birch_Text_TM63:
	.string "TM63 W. WHIRLWIND$"

GJT_Birch_Text_TM64:
	.string "TM64 SERPENT STING$"

GJT_Birch_Text_TM65:
	.string "TM65 ARCANE MISSILES$"

GJT_Birch_Text_TM66:
	.string "TM66 DISENGAGE$"

GJT_Birch_Text_TM67:
	.string "TM67 STEADY SHOT$"

GJT_Birch_Text_TM68:
	.string "TM68 DEATH STRIKE$"

GJT_Birch_Text_TM69:
	.string "TM69 LIGHTNING BOLT$"

GJT_Birch_Text_TM70:
	.string "TM70 STORMSTRIKE$"

GJT_Birch_Text_TM71:
	.string "TM71 HOLY SHOCK$"

GJT_Birch_Text_TM72:
	.string "TM72 RING OF PEACE$"

GJT_Birch_Text_TM73:
	.string "TM73 STARSURGE$"

GJT_Birch_Text_TM74:
	.string "TM74 RAPTOR STRIKE$"

GJT_Birch_Text_TM75:
	.string "TM75 BLAST WAVE$"

GJT_Birch_Text_TM76:
	.string "TM76 KEG SMASH$"

GJT_Birch_Text_TM77:
	.string "TM77 REJUVENATION$"

GJT_Birch_Text_TM78:
	.string "TM78 STARFIRE$"

GJT_Birch_Text_TM79:
	.string "TM79 WILD GROWTH$"

GJT_Birch_Text_TM80:
	.string "TM80 EARTH SHOCK$"

GJT_Birch_Text_TM81:
	.string "TM81 MARROWREND$"

GJT_Birch_Text_TM82:
	.string "TM82 FROST SHOCK$"

GJT_Birch_Text_TM83:
	.string "TM83 SNAKE TRAP$"

GJT_Birch_Text_TM84:
	.string "TM84 AVENGER'S SHIELD$"

GJT_Birch_Text_TM85:
	.string "TM85 RIPTIDE$"

GJT_Birch_Text_TM86:
	.string "TM86 REPENTANCE$"

GJT_Birch_Text_TM87:
	.string "TM87 PYROBLAST$"

GJT_Birch_Text_TM88:
	.string "TM88 SEARING TOTEM$"

GJT_Birch_Text_TM89:
	.string "TM89 WINDFURY TOTEM$"

GJT_Birch_Text_TM90:
	.string "TM90 ARMY OF DEAD$"

GJT_Birch_Text_TM91:
	.string "TM91 HOWL BLST$"

GJT_Birch_Text_TM92:
	.string "TM92 OBLITERATE$"

GJT_Birch_Text_TM93:
	.string "TM93 SUNDER ARMOR$"

GJT_Birch_Text_TM94:
	.string "TM94 SUMMON GARGOYLE$"

GJT_Birch_Text_TM95:
	.string "TM95 ARCANE ORB$"

GJT_Birch_Text_TM96:
	.string "TM96 POLYMORPH$"

GJT_Birch_Text_TM97:
	.string "TM97 STONESKIN TOTEM$"

GJT_Birch_Text_TM98:
	.string "TM98 SPELL REFLECT$"

GJT_Birch_Text_TM99:
	.string "TM99 HEAL STREAM TOTEM$"

GJT_Birch_Text_TM100:
	.string "TM100 HEALING WAVE$"

