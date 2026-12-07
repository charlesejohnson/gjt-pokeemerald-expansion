Route109_SeashoreHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route109_SeashoreHouse_OnTransition
	.byte 0

Route109_SeashoreHouse_OnTransition:
	setflag FLAG_LANDMARK_SEASHORE_HOUSE
	end

Route109_SeashoreHouse_EventScript_Owner::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_6_SODA_POP, Route109_SeashoreHouse_EventScript_AlreadyReceivedSodaPop
	goto_if_set FLAG_DEFEATED_SEASHORE_HOUSE, Route109_SeashoreHouse_EventScript_DefeatedTrainers
	goto_if_set FLAG_TEMP_2, Route109_SeashoreHouse_EventScript_AlreadyGaveIntroduction
	msgbox Route109_SeashoreHouse_Text_SeashoreHouseIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_2
	release
	end

Route109_SeashoreHouse_EventScript_AlreadyGaveIntroduction::
	msgbox Route109_SeashoreHouse_Text_ShowMeSomeHotMatches, MSGBOX_DEFAULT
	release
	end

Route109_SeashoreHouse_EventScript_DefeatedTrainers::
	msgbox Route109_SeashoreHouse_Text_TakeTheseSodaPopBottles, MSGBOX_DEFAULT
	checkitemspace ITEM_HP_UP, 5
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	checkitemspace ITEM_PROTEIN, 5
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	checkitemspace ITEM_IRON, 5
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	checkitemspace ITEM_CALCIUM, 5
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	checkitemspace ITEM_ZINC, 5
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	checkitemspace ITEM_CARBOS, 5
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_BagFull
	giveitem ITEM_HP_UP, 5
	giveitem ITEM_PROTEIN, 5
	giveitem ITEM_IRON, 5
	giveitem ITEM_CALCIUM, 5
	giveitem ITEM_ZINC, 5
	giveitem ITEM_CARBOS, 5
	setflag FLAG_RECEIVED_6_SODA_POP
	release
	end

Route109_SeashoreHouse_EventScript_BagFull::
	msgbox Route109_SeashoreHouse_Text_BagFull, MSGBOX_DEFAULT
	release
	end

Route109_SeashoreHouse_EventScript_AlreadyReceivedSodaPop::
	showmoneybox 0, 0
	msgbox Route109_SeashoreHouse_Text_WantToBuySodaPop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route109_SeashoreHouse_EventScript_BuySodaPop
	msgbox Route109_SeashoreHouse_Text_ThatsTooBad, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_BuySodaPop::
	checkmoney 300
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_NotEnoughMoney
	checkitemspace ITEM_SODA_POP
	goto_if_eq VAR_RESULT, FALSE, Route109_SeashoreHouse_EventScript_NotEnoughSpace
	msgbox Route109_SeashoreHouse_Text_HereYouGo, MSGBOX_DEFAULT
	removemoney 300
	updatemoneybox
.if OW_SHOW_ITEM_DESCRIPTIONS != OW_ITEM_DESCRIPTIONS_OFF
	hidemoneybox
	giveitem ITEM_SODA_POP
.else
	giveitem ITEM_SODA_POP
	hidemoneybox
.endif
	release
	end

Route109_SeashoreHouse_EventScript_NotEnoughMoney::
	msgbox Route109_SeashoreHouse_Text_NotEnoughMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_NotEnoughSpace::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route109_SeashoreHouse_EventScript_Sam::
	trainerbattle_double TRAINER_DRAFT_SAM, Route109_SeashoreHouse_Text_SamIntro, Route109_SeashoreHouse_Text_SamDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_SamPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Meg::
	trainerbattle_double TRAINER_DRAFT_MEG, Route109_SeashoreHouse_Text_MegIntro, Route109_SeashoreHouse_Text_MegDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_MegPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Austin::
	trainerbattle_double TRAINER_DRAFT_AUSTIN, Route109_SeashoreHouse_Text_AustinIntro, Route109_SeashoreHouse_Text_AustinDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_AustinPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Tony::
	trainerbattle_double TRAINER_DRAFT_TONY, Route109_SeashoreHouse_Text_TonyIntro, Route109_SeashoreHouse_Text_TonyDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_TonyPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Charlie::
	trainerbattle_double TRAINER_DRAFT_CHARLIE, Route109_SeashoreHouse_Text_CharlieIntro, Route109_SeashoreHouse_Text_CharlieDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_CharliePostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Tim::
	trainerbattle_double TRAINER_DRAFT_TIM, Route109_SeashoreHouse_Text_TimIntro, Route109_SeashoreHouse_Text_TimDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_TimPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Zoey::
	trainerbattle_double TRAINER_DRAFT_ZOEY, Route109_SeashoreHouse_Text_ZoeyIntro, Route109_SeashoreHouse_Text_ZoeyDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_ZoeyPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Vel::
	trainerbattle_double TRAINER_DRAFT_VEL, Route109_SeashoreHouse_Text_VelIntro, Route109_SeashoreHouse_Text_VelDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_VelPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Malcolm::
	trainerbattle_double TRAINER_DRAFT_MALCOLM, Route109_SeashoreHouse_Text_MalcolmIntro, Route109_SeashoreHouse_Text_MalcolmDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_MalcolmPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_Adam::
	trainerbattle_double TRAINER_DRAFT_ADAM, Route109_SeashoreHouse_Text_AdamIntro, Route109_SeashoreHouse_Text_AdamDefeated, Route109_SeashoreHouse_Text_NeedTwoMons, Route109_SeashoreHouse_EventScript_CheckTrainersCompletion
	msgbox Route109_SeashoreHouse_Text_AdamPostBattle, MSGBOX_AUTOCLOSE
	end

Route109_SeashoreHouse_EventScript_CheckTrainersCompletion::
	goto_if_not_defeated TRAINER_DRAFT_SAM, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_MEG, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_AUSTIN, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_TONY, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_CHARLIE, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_TIM, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_ZOEY, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_VEL, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_MALCOLM, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	goto_if_not_defeated TRAINER_DRAFT_ADAM, Route109_SeashoreHouse_EventScript_TrainersNotCompleted
	setflag FLAG_DEFEATED_SEASHORE_HOUSE
	release
	end

Route109_SeashoreHouse_EventScript_TrainersNotCompleted::
	release
	end

Route109_SeashoreHouse_Text_SeashoreHouseIntro:
	.string "I'm the owner of the SEASHORE HOUSE.\n"
	.string "But you can call me MR. SEA!\p"
	.string "What I love above all is to see hot\n"
	.string "POKéMON battles.\p"
	.string "Today the DRAFT LEAGUE is in town!\p"
	.string "Ten drafters, ten hand-built teams.\n"
	.string "Every match is a DOUBLE BATTLE, and\l"
	.string "their POKéMON are all LV. 50.\p"
	.string "That's a tall order, so come back\n"
	.string "when you're strong enough.\p"
	.string "Defeat all ten and I'll reward your\n"
	.string "efforts.$"

Route109_SeashoreHouse_Text_NeedTwoMons:
	.string "Draft matches are DOUBLE BATTLES.\n"
	.string "Come back with two POKéMON that can\l"
	.string "fight.$"

Route109_SeashoreHouse_Text_ShowMeSomeHotMatches:
	.string "Show me some hot matches!\p"
	.string "I run this SEASHORE HOUSE just for\n"
	.string "that reason alone!$"

Route109_SeashoreHouse_Text_TakeTheseSodaPopBottles:
	.string "You beat the whole DRAFT LEAGUE!\n"
	.string "Those battles blazed!\p"
	.string "As thanks for the show, take these.\n"
	.string "Five of every VITAMIN, for your\l"
	.string "POKéMON to grow up big and strong!$"

Route109_SeashoreHouse_Text_BagFull:
	.string "Oh, but hey, your BAG's jammed full.\n"
	.string "I'll hang on to these for you.$"

Route109_SeashoreHouse_Text_WantToBuySodaPop:
	.string "Want to buy some SODA POP?\n"
	.string "POKéMON love it!\p"
	.string "Just ¥300 a bottle!\n"
	.string "Buy some!$"

Route109_SeashoreHouse_Text_HereYouGo:
	.string "Here you go!$"

Route109_SeashoreHouse_Text_NotEnoughMoney:
	.string "You don't have the money.$"

Route109_SeashoreHouse_Text_ThatsTooBad:
	.string "No?\n"
	.string "That's too bad.$"

Route109_SeashoreHouse_Text_SamIntro:
	.string "Dragons only. It's a lifestyle and also a\n"
	.string "budget problem.$"

Route109_SeashoreHouse_Text_SamDefeated:
	.string "Fine. The dragons are tired anyway.$"

Route109_SeashoreHouse_Text_SamPostBattle:
	.string "Garchomp wants a rematch. Garchomp always wants a rematch.$"

Route109_SeashoreHouse_Text_MegIntro:
	.string "Welcome to my draft! Please do not\n"
	.string "look at the Jynx.$"

Route109_SeashoreHouse_Text_MegDefeated:
	.string "Okay, the Jynx was a mistake.$"

Route109_SeashoreHouse_Text_MegPostBattle:
	.string "Next draft I'm picking Porygon-Z\n"
	.string "twice. Is that legal?$"

Route109_SeashoreHouse_Text_AustinIntro:
	.string "The ghosts and I have been waiting.\n"
	.string "Snorlax is also waiting, asleep.$"

Route109_SeashoreHouse_Text_AustinDefeated:
	.string "Even Snorlax saw that coming.$"

Route109_SeashoreHouse_Text_AustinPostBattle:
	.string "Snorlax is a very good point sponge.$"

Route109_SeashoreHouse_Text_TonyIntro:
	.string "Eevee is the best pick. I will not\n"
	.string "take questions.$"

Route109_SeashoreHouse_Text_TonyDefeated:
	.string "Eevee, you were great. Ampharos, not so much.$"

Route109_SeashoreHouse_Text_TonyPostBattle:
	.string "Parasect is carrying more of this team\n"
	.string "than anyone knows.$"

Route109_SeashoreHouse_Text_CharlieIntro:
	.string "This is my team. Please be gentle.\n"
	.string "Or don't, that's more fun.$"

Route109_SeashoreHouse_Text_CharlieDefeated:
	.string "Honchkrow, you had one job.$"

Route109_SeashoreHouse_Text_CharliePostBattle:
	.string "I wrote the game you're playing.\n"
	.string "I still lose to Rhyperior drops.$"

Route109_SeashoreHouse_Text_TimIntro:
	.string "Slaking is not lazy. Slaking is\n"
	.string "conserving energy.$"

Route109_SeashoreHouse_Text_TimDefeated:
	.string "Slaking was conserving energy.\n"
	.string "On the wrong turn.$"

Route109_SeashoreHouse_Text_TimPostBattle:
	.string "Blissey says hi. Blissey also says\n"
	.string "no.$"

Route109_SeashoreHouse_Text_ZoeyIntro:
	.string "Incineroar's got my back. Mostly\n"
	.string "by standing in front of me.$"

Route109_SeashoreHouse_Text_ZoeyDefeated:
	.string "Azumarill carried and still lost.$"

Route109_SeashoreHouse_Text_ZoeyPostBattle:
	.string "Klefki has too many keys and not\n"
	.string "enough turns.$"

Route109_SeashoreHouse_Text_VelIntro:
	.string "Frogs, mushrooms and a ghost tea\n"
	.string "set. Respect the vibes.$"

Route109_SeashoreHouse_Text_VelDefeated:
	.string "The vibes were not enough.$"

Route109_SeashoreHouse_Text_VelPostBattle:
	.string "Sinistcha was a ghost, not a drink.\n"
	.string "Or both.$"

Route109_SeashoreHouse_Text_MalcolmIntro:
	.string "I drafted Dragonite. Obviously.\n"
	.string "The rest is decoration.$"

Route109_SeashoreHouse_Text_MalcolmDefeated:
	.string "Dragonite did its best. Clodsire did\n"
	.string "its best at doing nothing.$"

Route109_SeashoreHouse_Text_MalcolmPostBattle:
	.string "Avalugg is slow. Avalugg is also\n"
	.string "an ice cube. Respect it.$"

Route109_SeashoreHouse_Text_AdamIntro:
	.string "Sand, steel and a hedgehog that\n"
	.string "bites back. Try me.$"

Route109_SeashoreHouse_Text_AdamDefeated:
	.string "Quagsire never panics. Quagsire\n"
	.string "was also not there.$"

Route109_SeashoreHouse_Text_AdamPostBattle:
	.string "Togedemaru deserves a better\n"
	.string "draft position.$"
