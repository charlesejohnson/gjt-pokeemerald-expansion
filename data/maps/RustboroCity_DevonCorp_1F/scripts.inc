RustboroCity_DevonCorp_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_1F_OnTransition
	.byte 0

RustboroCity_DevonCorp_1F_OnTransition:
	call_if_unset FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_BlockStairs
	end

RustboroCity_DevonCorp_1F_EventScript_BlockStairs::
	setobjectxyperm LOCALID_DEVON_CORP_STAIR_GUARD, 14, 2
	setobjectmovementtype LOCALID_DEVON_CORP_STAIR_GUARD, MOVEMENT_TYPE_FACE_DOWN
	return

RustboroCity_DevonCorp_1F_EventScript_Employee::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright
	msgbox RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright::
	msgbox RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered::
	msgbox RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StairGuard::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome::
	msgbox RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_Greeter::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp::
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_StaffGotRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RocksMetalDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_ProductsDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_ProductDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp:
	.string "Hello and welcome to the DEVON\n"
	.string "CORPORATION.\p"
	.string "We're proud producers of items and\n"
	.string "medicine that enhance your life.$"

RustboroCity_DevonCorp_1F_Text_StaffGotRobbed:
	.string "One of our research staff stupidly\n"
	.string "got robbed of an important parcel.$"

RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct:
	.string "Hey, those RUNNING SHOES!\n"
	.string "They're one of our products!\p"
	.string "It makes me happy when I see someone\n"
	.string "using something we made.$"

RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright:
	.string "That stolen parcel…\p"
	.string "Well, sure it's important, but it's not\n"
	.string "anything that anyone can use.\p"
	.string "In my estimation, that robber must not\n"
	.string "have been very bright.$"

RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered:
	.string "It sounds like they've recovered\n"
	.string "the ripped-off DEVON GOODS.$"

RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter:
	.string "I'm sorry, only authorized people\n"
	.string "are allowed to enter here.$"

RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed:
	.string "It's beyond stupid.\n"
	.string "How could we get robbed?$"

RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere:
	.string "Hi, there!\n"
	.string "You're always welcome here!$"

RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay:
	.string "Samples of rocks and metal are\n"
	.string "displayed in the glass case.\p"
	.string "There's a panel with some writing\n"
	.string "on it…\p"
	.string "“DEVON CORPORATION got its start as\n"
	.string "a producer of stones from quarries.\p"
	.string "“The company also produced iron from\n"
	.string "filings in the sand.\p"
	.string "“From that humble start as a producer\n"
	.string "of raw materials, DEVON developed.\p"
	.string "“DEVON is now a manufacturer of a wide\n"
	.string "range of industrial products.”$"

RustboroCity_DevonCorp_1F_Text_ProductDisplay:
	.string "Prototypes and test products fill\n"
	.string "the glass display case.\p"
	.string "There's a panel with a description…\p"
	.string "“In addition to industrial products,\n"
	.string "DEVON now markets sundries and\l"
	.string "pharmaceuticals for better lifestyles.\p"
	.string "“Recently, DEVON has begun marketing\n"
	.string "tools for POKéMON TRAINERS, including\l"
	.string "POKé BALLS and POKéNAV systems.”$"


RustboroCity_DevonCorp_1F_EventScript_FossilResearcher::
	lock
	faceplayer
	goto_if_set FLAG_GJT_GOT_FOSSIL_MON, RustboroCity_DevonCorp_1F_EventScript_FossilAlreadyGave
	compare VAR_PETALBURG_WOODS_STATE, 1
	goto_if_ne RustboroCity_DevonCorp_1F_EventScript_FossilNotYet
	msgbox RustboroCity_DevonCorp_1F_Text_FossilThere, MSGBOX_DEFAULT
	message RustboroCity_DevonCorp_1F_Text_FossilPick
	waitmessage
	dynmultipush RustboroCity_DevonCorp_1F_Text_Anorith, 0
	dynmultipush RustboroCity_DevonCorp_1F_Text_Kabuto, 1
	dynmultipush RustboroCity_DevonCorp_1F_Text_Shieldon, 2
	dynmultipush RustboroCity_DevonCorp_1F_Text_Cranidos, 3
	dynmultipush RustboroCity_DevonCorp_1F_Text_NotNow, 4
	dynmultistack 0, 0, FALSE, 5, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, RustboroCity_DevonCorp_1F_EventScript_GiveAnorith
	case 1, RustboroCity_DevonCorp_1F_EventScript_GiveKabuto
	case 2, RustboroCity_DevonCorp_1F_EventScript_GiveShieldon
	case 3, RustboroCity_DevonCorp_1F_EventScript_GiveCranidos
	msgbox RustboroCity_DevonCorp_1F_Text_FossilLater, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GiveAnorith::
	givemon SPECIES_ANORITH, 8
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	bufferspeciesname STR_VAR_1, SPECIES_ANORITH
	goto RustboroCity_DevonCorp_1F_EventScript_FossilGiven
	end

RustboroCity_DevonCorp_1F_EventScript_GiveKabuto::
	givemon SPECIES_KABUTO, 8
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	bufferspeciesname STR_VAR_1, SPECIES_KABUTO
	goto RustboroCity_DevonCorp_1F_EventScript_FossilGiven
	end

RustboroCity_DevonCorp_1F_EventScript_GiveShieldon::
	givemon SPECIES_SHIELDON, 8
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	bufferspeciesname STR_VAR_1, SPECIES_SHIELDON
	goto RustboroCity_DevonCorp_1F_EventScript_FossilGiven
	end

RustboroCity_DevonCorp_1F_EventScript_GiveCranidos::
	givemon SPECIES_CRANIDOS, 8
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	bufferspeciesname STR_VAR_1, SPECIES_CRANIDOS
	goto RustboroCity_DevonCorp_1F_EventScript_FossilGiven
	end

RustboroCity_DevonCorp_1F_EventScript_FossilGiven::
	setflag FLAG_GJT_GOT_FOSSIL_MON
	playfanfare MUS_OBTAIN_ITEM
	msgbox RustboroCity_DevonCorp_1F_Text_FossilGot, MSGBOX_DEFAULT
	waitfanfare
	release
	end

RustboroCity_DevonCorp_1F_EventScript_FossilNotYet::
	msgbox RustboroCity_DevonCorp_1F_Text_FossilNotYet, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_FossilAlreadyGave::
	msgbox RustboroCity_DevonCorp_1F_Text_FossilAlreadyGave, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_Text_FossilThere:
	.string "You made it! Thanks again for the\n"
	.string "rescue in PETALBURG WOODS.\p"
	.string "Our lab revived a few ancient\n"
	.string "POKéMON from fossils. Please pick\l"
	.string "one. Think of it as a thank you.$"

RustboroCity_DevonCorp_1F_Text_FossilPick:
	.string "Which one would you like?$"

RustboroCity_DevonCorp_1F_Text_Anorith:
	.string "Anorith$"

RustboroCity_DevonCorp_1F_Text_Kabuto:
	.string "Kabuto$"

RustboroCity_DevonCorp_1F_Text_Shieldon:
	.string "Shieldon$"

RustboroCity_DevonCorp_1F_Text_Cranidos:
	.string "Cranidos$"

RustboroCity_DevonCorp_1F_Text_NotNow:
	.string "Not now$"

RustboroCity_DevonCorp_1F_Text_FossilLater:
	.string "Take your time. They're not\n"
	.string "going anywhere. Literally.$"

RustboroCity_DevonCorp_1F_Text_FossilGot:
	.string "{PLAYER} received {STR_VAR_1}!\p"
	.string "Take good care of it. It's been\n"
	.string "asleep for a very long time.$"

RustboroCity_DevonCorp_1F_Text_FossilNotYet:
	.string "I'm waiting for a colleague who got\n"
	.string "held up on the way here.\p"
	.string "He's... a bit scatterbrained.$"

RustboroCity_DevonCorp_1F_Text_FossilAlreadyGave:
	.string "Enjoying your fossil POKéMON?\n"
	.string "Ancient and adorable.$"
