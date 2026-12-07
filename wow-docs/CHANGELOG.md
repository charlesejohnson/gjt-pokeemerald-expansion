# GJT build changelog

The build version is shown at the very start of a new game (Khadgar's intro) and when you talk to the test NPC in the player's bedroom. Source: `data/text/gjt_version.inc`. ROM files are sent as `GJT-WoW-vX.Y.Z.gba` so a phone cannot reuse an older download with the same name. Bump the patch number for every ROM sent.

## v0.1.119 (2026-12-07)
- Post-Flannery scene (Lavaridge Pokemon Center): the player faces left toward Magni; Flannery now appears in the center one tile above Magni (flag `FLAG_GJT_HIDE_LAVARIDGE_FLANNERY_PC` 0x3D, has a short line when talked to); Magni and Flannery stay after the scene and vanish the next time the map loads.

## v0.1.118 (2026-12-07)
- Mauville City rocks now use temporary flags (FLAG_TEMP_11 to 18): a smashed rock stays gone while you are in Mauville, including after a rock smash battle, and comes back the next time you enter the map (normal respawn). Replaces the permanent flags from v0.1.116 (0x34-0x3B are free again).

## v0.1.117 (2026-12-07)
- Steve at Meteor Falls: levels lowered (now Pelipper 29, Poliwrath 29, Hariyama 30, Paladin Retribution 31) and a fourth Pokemon added (Poliwrath). Sam at Mt. Chimney already sits at the same tier (30-32, five Pokemon).

## v0.1.116 (2026-12-07)
Post-Mauville playtest batch.
- Firelands (Lavaridge gym) rebuilt as one floor (18x23, generator `wow-tools`-style script at `wow-docs/tools/lavaridge_new.py`): entrance corridor with Ryolith's two feet (always a double battle), a hall, side rooms for Beth'Tilac (left) and Alysrazor (right, talk to fight), and Ragnaros's platform room at the top. Staghelm blocks the corridor to Ragnaros and only fights once Ryolith, Beth'Tilac and Alysrazor are beaten (flag `FLAG_GJT_HIDE_LAVARIDGE_STAGHELM` 0x3C). Hot-spring pits, buried trainers and the B1F floor are no longer used (B1F map still exists, unreachable). Needs on-screen check: tile look and walkability.
- Gym 4 fog removed (it was summoning Misty Terrain in every battle).
- Ragnaros gets a fifth Pokemon (Volcarona 28, Quiver Dance).
- Meteor Falls: Steve's pre-fight text now explains why he fights you.
- Mt. Chimney: Sam's team rebuilt (Gabite 30, Cloyster 30, Miltank 31, Torkoal 31, Shelgon 32); friend cameos Flynn (Tabitha slot, Swoobat/Leavanny/Gigalith) and Markus (grunt 1, Croconaw/Grovyle); other Chimney trainers +6.
- Levels: Route 111 +6, 112 +8, 113 +8, 114 +9, Jagged Pass +5 for trainers; wild on Routes 111-114, Jagged Pass and Fiery Path +5.
- Mauville City: the 8 smashable rocks now stay gone (flags 0x34-0x3B); rock smash encounters there are level 18-20 (were 5). Other maps' rocks still respawn when the map reloads (vanilla behavior).

## v0.1.115 (2026-12-07)
- Random incoming Match Calls are off (`TryStartMatchCall` returns FALSE). Scripted calls and calling people from the Pokenav still work.

## v0.1.114 (2026-12-07)
- Battle style choice (Mixed or Doubles), asked right after the Adventure/QoL choice in the player's house. `FLAG_GJT_DOUBLES_MODE` (0x33). Doubles mode forces a double battle for any trainer with 2+ Pokemon when you have 2 usable Pokemon (not the tutorial rival fight; one-mon trainers stay single). Also applies to rematches. Hook: `GjtShouldForceDoubles` in `src/battle_setup.c`. Not tested on screen; existing saves are Mixed. Documented in `design/game-modes.md`.

## v0.1.113 (2026-12-07)
- Hearthstone key item (new, id 879): use from the bag to teleport to Littleroot (5,9), saving your spot (vars 0x4083/0x408B/0x4091); use it in Littleroot to return to that spot. Given by Khadgar in the Route 110 scene. Code: `src/gjt_hearthstone.c`, `data/scripts/gjt_hearthstone.inc`.
- Route 110 Khadgar scene rewritten: Azerite slivers go to the Littleroot lab, then the Hearthstone.
- Evolution items flattened into stones: Charcadet Fire Stone (Armarouge) / Dusk Stone (Ceruledge); Applin Leaf (Flapple) / Sun (Appletun) / Shiny (Dipplin); Ursaring Moon (Ursaluna); Scyther Dawn (Kleavor); Galarian Slowpoke Water (Slowbro) / Shiny (Slowking). Trade-item evolutions already worked with the Linking Cord (EVO_TRADE).
- Fortree Mart and Lilycove 3F now sell Dusk, Ice, Dawn, Shiny, Sun and Moon Stones.

## v0.1.112 (2026-12-07)
- Linking Cord (trade evolutions) is now sold at Fortree Mart and Lilycove Dept Store 3F, 5,000 each.
- Audit: 23 catchable species have an evolution item that is not obtainable anywhere (Charcadet armors, Ice/Dusk Stone, Razor Claw, Reaper Cloth, Electirizer, Magmarizer, Protector, Prism Scale, Sachet, Black Augurite, Peat Block, Galarica items, Applin apples). Pending a shop decision.

## v0.1.111 (2026-12-07)
- Lei Shen lead Raikou moveset is now Snarl / Thunderbolt / Shock Wave / Protect (original set with Volt Switch swapped for Thunderbolt).

## v0.1.110 (2026-12-07)
- Post-Slateport playtest batch. Illegal abilities fixed: Qwilfish (Derek, Tortos) now Intimidate; Lei Shen's Raichu Lightning Rod, Raikou Pressure. Lei Shen's lead Raikou now runs Thunderbolt / Volt Switch / Extrasensory / Protect (was Snarl-heavy, no real Electric STAB).
- Ra-den: Iron Hands moved to the last slot (ace).
- Rival Route 110 fights (all six variants): +4 levels and higher IVs (~20% harder).
- Mauville gym youngster (Ben) is now text only, no fight.
- Gym vitamin loot is now given by the boss defeat script (Roxanne, Wattson) like the others, not by the gym guide; guide text trimmed.
- Prof Birch (Khadgar) has four random flavour lines before the Pokedex rating prompt.

## v0.1.109 (2026-12-06)
- TM47 is now Stone Edge instead of Steel Wing (swapped in tms_hms.h; teachable lists regenerate on build, 252 species can learn it). Tony's Granite Cave reward gives it and he calls Stone Edge his favorite move. Steel Wing is no longer a TM.

## v0.1.108 (2026-12-06)
- Battle tents (Slateport, Verdanturf, Fallarbor): the 3-win prize is now one random vitamin (HP Up, Protein, Iron, Calcium, Zinc or Carbos) instead of Full Heal / Nest Ball / Hyper Potion.

## v0.1.107 (2026-12-06)
- Steve is the Aqua leader (casting fix): the three Archie battles (Slateport Harbor, Meteor Falls, Seafloor Cavern) and every Archie cutscene line are now STEVE, rewritten in his voice (super for work, drinks, "cheeks", weed-brained SAM, "I need a drink"). Sam's mentions of him say STEVE. First-draft lines for Charlie to edit; the museum lines were already his.
- Steve's team (placeholder until Charlie picks): Makuhita, Pelipper (Drizzle), Paladin Retribution at Slateport; Pelipper, Hariyama, Paladin Retribution at Meteor Falls; Pelipper, Poliwrath, Hariyama, Conkeldurr, Paladin Retribution at the cavern.
- Ed moves to the Aqua Hideout B2F admin slot (was MATT): Pelipper, Monk Brewmaster, Barraskewda, Wartortle, L33-34. His lines there are still the old Matt text.

## v0.1.106 (2026-12-06)
- Draft League house: all ten drafters are now DOUBLE battles (generator and scripts; "need two Pokemon" text if you only have one). The girl outside and Mr. Sea explain it: draft league in town, doubles, level 50, level up first.
- Brawly to Slateport level gap (the Aqua fight at Slateport Harbor is 25/27, the player arrives around the 19 cap): low in-between trainers raised: Ned 19, Elliot 18/15/18, Route 109 Chandler/Huey/Lola 21, Edmond/Hailey/Ricky 22. Dewford grass +6 (16-19), Slateport city grass was level 5 placeholder, now 18-20. Higher trainers (Routes 106-109 at 24-27) untouched. Slateport fight itself not toned down. Route 110 low trainers (14-16) not touched since they are after Slateport.

## v0.1.105 (2026-12-06)
- Playtest (Dewford): Nazgrim's Falinks now Brave (was Jolly) and Iron Defense replaces Endure, so Reversal no longer sweeps. Evasion now counts only up to +2 in the accuracy formula (all battlers). Dewford gym darkness: only 4 lieutenants stand there but the lights counted 6, so it never fully brightened; now each of the 4 visibly brightens the room and the 4th lights it fully. Illegal abilities fixed: Blackfuse Magnemite Sturdy, Zaela Hakamo-o Bulletproof, Vivian Combee Hustle. Garrosh: Machop holds Assault Vest, plus a 5th mon, Pawniard (Dark/Steel, immune to Psychic, 4x resists Fairy). Left for you to decide: Lei Shen's Raichu (Electric Surge), Raikou (Volt Absorb) and Jaina's Articuno (Snow Warning) are non-legal abilities, assumed intentional boss tricks.

## v0.1.104 (2026-12-06)
- Druid forms audit. Cat Form had the same empty-moves problem Bear Form did (only Feral learned Rake/Shred). All five Druids now learn Rake at 18 and Shred at 20, usable only in Cat Form (they never take a base move slot).
- Safety net: any Druid form that would otherwise have zero moves (Tree Form before Rejuvenation at 14, Owlkin before Wrath at 6, etc.) now fills with the already-learned moves that form is allowed to use (Moonfire, Vine Whip, Leech Seed, Growl...).
- Teaching moves to a form was already restricted to that form's allowed list.

## v0.1.103 (2026-12-06)
- Test NPC: new teleport "CALVIN (TRAINER TEST)" to Route 102 in front of Calvin, for checking the no-register trainer flow.

## v0.1.102 (2026-12-06)
- Name policy: only STEVEN himself (his speaker labels, "My name is TONY", his letter signature and his trainer name) and the Aqua/Magma/draft friends call him TONY. Everyone else (Wallace and Mr. Stone calls, Devon/Dewford/Mossdeep/Granite Cave/Fortree NPCs, the Hall of Fame readout, his rock-collection sign) says STEVEN again.
- Pokenav: regular trainers no longer offer to register (all 62 trainer scripts that did, plus the repeat-talk register prompts). Gym leaders and other important contacts are untouched. Side effect: regular trainers don't phone for rematches anymore.

## v0.1.101 (2026-12-06)
- Roxanne prep, fossil reward: after you save the Devon researcher in Petalburg Woods he tells you to visit him in the Devon Corp lobby (Rustboro). He waits there (east side, row below the entrance aisle) and lets you pick ONE level-8 fossil Pokemon: Anorith or Kabuto (Battle Armor, crit-immune), Shieldon, or Cranidos (Rock). Flag FLAG_GJT_GOT_FOSSIL_MON (0x32). Before the rescue he just says he's waiting for a colleague.

## v0.1.100 (2026-12-06)
- Modes rework per feedback: the Move Relearner key item stays for everyone, Fallarbor tutor back to Heart Scale, nothing is paid. Regular Rare Candy/Repel are normal again.
- New QoL key items (given when you pick Quality of Life): Infinite Candy (a Rare Candy that never runs out, still respects the level cap) and Infinite Repel (use it to toggle a permanent Repel; flag 0x31).

## v0.1.99 (2026-12-05)
- Game modes, stages 2-3. QoL: Rare Candy, Repel, Super Repel and Max Repel never get used up (RemoveBagItem skips them; tossing/selling still removes so no infinite money). Adventure: the Fallarbor move tutor now charges 1000 yen instead of a Heart Scale; in QoL he teaches for free.

## v0.1.98 (2026-12-05)
- Game modes, stage 1: walking into your new house the first time asks Adventure or Quality of Life (flag FLAG_GJT_QOL_MODE, 0x30). QoL = whole party shares Exp (the old toggle behaviour, now always on). Adventure = only battlers get Exp.
- Exp. Share is now a regular held item (Gen 5 style) for everyone, not a key item.
- Not done yet: infinite Rare Candy/Repel in QoL, paid move relearning in Adventure.

## v0.1.97 (2026-12-05)
- Playtest pass: the early trainers the balance passes never touched were way under the bosses. Raised levels: Route 102 +2 (Calvin 7, Rick/Tiana 6), Route 103 Andrew 7/11/15, Route 104 and Petalburg Woods +3 (Lyle +2), Route 116 +4 (12-13), Route 106 Ned/Elliot +4, Dewford gym trainers (Jocelyn/Laura/Takao) 17, Route 109 swimmers/tubers 16-17. Rival fights and already-rewritten trainers untouched. Wild levels not changed yet (still 3-8 early); say if you want those up too.
- Roxanne prep: Dwebble (Bug/Rock, Sturdy or Shell Armor = crit-immune) is now catchable at Route 102 (day, 5%, L4) and Petalburg Woods (day, 5%, L6).

## v0.1.96 (2026-12-05)
- Druid Bear Form had no usable moves until Guardian-only levels 18-28. Maul (Rock 70, spends 3 rage) is now learned at level 10 and Mangle (Rock 45, +2 rage) at level 12 by every Druid spec, so Bear Form is playable right away. Guardian's own Maul 18 and Mangle 28 entries were removed. Vine Whip stays allowed in Bear Form.

## v0.1.95 (2026-12-05)
- Fishing: the reel-in window after a bite is now about 2 seconds (120/110/100 frames for Old/Good/Super Rod, was 36/33/30), so it works on fast-forward.

## v0.1.94 (2026-12-05)
- New move Hammer of Justice (id 968): Fairy status, 100% accuracy, 2 PP, puts the target to sleep (Hypnosis rules, Magic Coat affected). All four Paladin learnsets get it at level 30. Reuses the Hypnosis animation. MOVES_COUNT is now 969.

## v0.1.93 (2026-12-05)
- Blood Death Knight now learns Blood Boil at level 14 (it was in no learnset). Blood Boil stays Dark special 35 power, both foes, plague effect.
- Moonfire stays at 20 power by decision (always-burn is strong); the design note saying 40 is superseded.
- Judgement's sleep bonus (double damage vs a sleeping target) stays on Seal of Command by decision (2026-12-05): seal ids are 1 Light, 2 Command, 3 Justice, and giving each seal its own Judgement payoff is intended. Not a bug.

## v0.1.92 (2026-12-05)
- Beating all ten Draft League friends now awards 5 each of HP Up, Protein, Iron, Calcium, Zinc and Carbos instead of the 6 Soda Pops (Soda Pop is still sold by Mr. Sea afterwards). Reward only fires if the bag has room for all six stacks; otherwise he holds them until you come back.

## v0.1.91 (2026-12-05)
- All ten Draft League friends now drop an Azerite Sliver on their first defeat (added to the possessed list via wow-tools/gen_possessed_trainers.py; reverses the v0.1.90 exclusion).

## v0.1.90 (2026-12-05)
- STEVEN is now TONY everywhere player-facing (all map text, Match Call, Pokenav, his trainer and partner entries). Internal constant names (PARTNER_STEVEN, OBJ_EVENT_GFX_STEVEN, etc.) are unchanged.
- Draft League at the Route 109 Seashore ("soda") House: Sam, Meg, Austin, Tony, Charlie, Tim, Zoey, Vel, Malcolm and Adam, each with their six-mon draft team at level 50 (teams from "Draft league sheet (in-depth)", Draft Simulator tab; movesets, items and natures are Claude's picks). Beating all ten still earns the Soda Pop reward. Dialogue lines are PLACEHOLDERS for Charlie to rewrite.
- Trainer slots: reused TRAINER_DWAYNE/JOHANNA/SIMON (renamed TRAINER_DRAFT_SAM/MEG/AUSTIN) plus seven new ids 857-863, so TRAINERS_COUNT_EMERALD is now 864 = MAX (trainer flag space is FULL; no more trainers without shifting flags). Teams live in wow-tools/gen_draft_friends.py.
- Test NPC: new DRAFT HOUSE teleport, placed after Dewford so all teleports run in progression order, with the tools (level 100, evolve, moves, supplies...) below.

## v0.1.89 (2026-12-03)
- Freed-Steven line in the Champion room is now spoken by TONY (Steven is Tony in the story). Every other STEVEN label in the game (Granite Cave, Meteor Falls, Mossdeep, Sootopolis, Routes 118/120/128, Match Call, his trainer entry) is still STEVEN.

## v0.1.88 (2026-12-03)
- Post-champion text now brings in the COREWAY: Steven's freed line says Dimensius was gnawing at it under the League, and the Hall of Fame lines frame recording names as pouring essence back into the COREWAY and restoring the essence of AZEROTH. Wording is a placeholder guess at COREWAY lore; edit freely.

## v0.1.87 (2026-12-02)
- Healthbox readout for rage and combo points: the level slot shows "R7" (rage, Warrior/Guardian) or "C3" (combo points, Feral) while the resource is above 0, and goes back to the level at 0. Refreshes with the existing rage/combo report messages (status-icon update also redraws the level slot). UNTESTED visually: no emulator here, so check width and clipping on both sides and in doubles.

## v0.1.86 (2026-12-02)
- TM/HM bag pocket raised from 64 to 112 slots (fits all 50 stock TMs, 8 HMs and 50 Azerite TMs). It overflowed SaveBlock1 (only about 60 B free), so the pocket now lives in SaveBlock3 (`gSaveBlock3Ptr->tmsHms`, 448 B). OLD SAVES WILL NOT LOAD CORRECTLY: start a new game.

## v0.1.85 (2026-12-02)
- Frost Nova now hits all targets (foes and ally, spread) at 90% accuracy; still 100% frostbite plus -1 Speed. Description updated.

## v0.1.84 (2026-12-02)
- Consumption renamed from "Death Strike" (it clashed with the real Death Strike); Birch's TM68 entry updated.
- Frost Nova description now says "frostbites and slows" (it was already 100% frostbite plus -1 Speed, single target). Sunder Armor left at -3 Defense.

## v0.1.83 (2026-12-02)
- 50 new TMs (TM51-TM100) of our WoW moves, bought from Birch: weak (2 slivers, 15 TMs), medium (5, 20), strong (8, 15). Plan and species assignments in wow-docs/design/azerite-tm-plan.md; audit in azerite-tm-audit.md. 544 of 545 obtainable species keys get at least one, at most 6 per species.
- all_learnables.json gained the six missing class keys (Warrior, Shaman, Druid, Monk, Paladin, Hunter), copied from the old hand-edited header, so teachable learnsets regenerate cleanly.
- Test NPC: SUPPLIES gives TM01-TM50 only and 99 slivers.
- NOT done: BAG_TMHM_COUNT is still 64 (needs about 112 to hold all TMs; changes save layout). Consumption still displays as Death Strike; Sunder Armor (-3 Def) and Frost Nova unchanged.

## v0.1.82 (2026-12-02)
- Birch trade-in: talk to Birch with an Azerite Sliver and he offers a Spec Stone (5) or a new level 5 class (10, one of each class per save, tracked in VAR_GJT_BIRCH_CLASSES 0x409B). TM tiers (2/5/8) come next. Test SUPPLIES also gives 20 slivers.

## v0.1.81 (2026-12-02)
- Azerite Sliver item (ITEM_AZERITE_SLIVER, 876). First win over each possessed trainer gives one: 57 trainers (every trainer renamed vs upstream except rematch tiers, plus the four Elite Four). List is generated by wow-tools/gen_possessed_trainers.py into src/data/gjt_possessed_trainers.h; rerun it after renaming more trainers. Reward is queued with GjtScriptCallGlobal so the usual item box shows right after the battle.

## v0.1.80 (2026-12-02)
- Portable Move Relearner key item (level-up and egg moves), given with the starter and in test SUPPLIES. Design notes in wow-docs/design/azerite-and-relearner.md.

## v0.1.79 (2026-12-01)
- Torchic level-up learnset (gen 9) reverted to stock: removed the Arcane Blast/Missiles/Intellect/Orb, Polymorph, Ice Block and Frost Nova test moves.

## v0.1.78 (2026-12-01)
- Test NPC: SUPPLIES now adds TM01-TM100; new EVOLVE PARTY (level/friendship evolutions, up to 4 steps) and BEST MOVES (resets each mon to its latest four level-up moves). Remove with the test NPC before release.

## v0.1.77 (2026-12-01)
- Test NPC supplies now include 10 Spec Stones.

## v0.1.76 (2026-12-01)
- Test NPC (bedroom): new CHAMPION ROOM warp and PARTY TO LV.100 (sets every party mon to level 100 and heals). Remove with the test NPC before release.

## v0.1.75 (2026-12-01)
- Champion room: Void collapse scene after Dimensius falls (narration, screen shake, fade), then freed Wallace speaks, then Steven appears (new object, flag 0x2F, now FLAG_HIDE_CHAMPIONS_ROOM_STEVEN) with his lines before the rival arrives. Draft lines from the workbook; rewrite freely.
- Skipped for now: Magni at the doors.

## v0.1.74 (2026-12-01)
- Applied Charlie's rewritten dialogue from the text workbook: Garrosh/Lei Shen/Ragnaros/Scott gym guides, Dewford (Spec Stone line, Nazgrim, badge note), Lavaridge and Fortree statues, Varimathras, the Elite Four (N'Zoth, Y'shaarj, Yogg-Saron, Xal'atath) and Dimensius/Wallace.
- Mega Bracelet now in Scott's voice. Fixed stray typos/markup from the workbook. Text rewrapped for the box.
- Not changed: Thunderfury keeps its mechanical description; found Mega Stones still have no text.

## v0.1.73
- **Mid-fight trainer slides, plumbing and placeholders.** All eight gym leaders (first fights), the four Elite Four and the Champion now have two slide lines in `sTrainerSlides` (`src/trainer_slide.c`): one when their last mon comes in (`TRAINER_SLIDE_SELF_LAST_SWITCHIN`) and one when their last mon is low on HP (`TRAINER_SLIDE_SELF_LAST_LOW_HP`). Lines are my placeholders in each boss's voice, listed in section 14 of the rewrite workbook. Rematch tiers and lieutenants have none yet. Untested in game.

## v0.1.72
- **Champion renamed to DIMENSIUS** (trainer name and the intro/post-battle speaker tags in the Champion's room). The internal id stays `TRAINER_WALLACE` and the sprite is Wallace's as a placeholder until the sprite pass. Lines are still vanilla text pending the rewrite. Wallace is kept as the freed escort in the "come with me" and Hall of Fame lines, per the plan that the real Wallace is freed after the Void collapse. Design: Dimensius loses in a Void collapse, then Wallace (and Steven) are freed and the Hall of Fame follows. Scene lines are in section 13 of the rewrite workbook.

## v0.1.71
- **Leader EVs rebuilt by role.** The flat per-stat spread from v0.1.70 is gone. Roxanne, Brawly and Wattson are back to no EVs (their IV theming stands). Flannery 216, Norman 288, Winona 360, Tate and Liza 432 and Juan 480 EVs per mon (legal), put into two stats each to fit the mon: attackers get offense plus Speed, bulky mons get HP plus the matching defense, and slow Quiet Camerupt skips Speed.

## v0.1.70
- **(superseded by v0.1.71)** Gym leader first-fight EVs. Leader mons (`TRAINER_<LEADER>_1`) now carry EVs that rise with the gym, matching the vitamins a player has by then: Roxanne 0, Brawly 12, Wattson 24, Flannery 36, Norman 48, Winona 60, Tate and Liza 72, Juan 80 on every stat (total 72 to 480, legal; Elite Four use 85 each). Rematch tiers _2 to _5 are unchanged. This is a difficulty bump from gym 2 on, so watch it in playtest and lower a row if a gym spikes.

## v0.1.69
- Docs and housekeeping only. Counted the vitamins lying on Hoenn routes (34 stat vitamins, 340 EVs, about 23% on top of the gym schedule; see `design/vitamins-and-rewards.md`). Reserved spare flags 0x2F to 0x4F and three vars for the Void arc (`design/reserved-flags.md`). No game logic changed.

## v0.1.68
- **Evolution-stage pass on ordinary trainers.** Audit script compared every party mon's level with the level its evolution chain naturally needs. 100 mons were ahead of their stage; 29 non-boss ones that were 3 or more levels ahead were stepped down to the right stage (e.g. Machoke 22 to Machop, Tentacruel 27 to Tentacool, Aggron 29 to Aron). Left alone on purpose: leaders, Elite Four, Champion, Magma/Aqua leaders and any boss-AI trainers (they keep final forms), mons only 1 to 2 levels early, and parties that deliberately field a whole evolution line (e.g. Tentacool plus Tentacruel). Mons have no explicit movesets, so they use their natural learnset.

## v0.1.67
- **Rematch tiers 2 to 5 differentiated** for all eight leaders. EVs: tier 2 none, tier 3 84/84, tier 4 168/168, tier 5 252/252 in each mon's two main stats (504 total, legal). AI: tier 3 adds Smart Mon Choices, tier 4 adds Omniscient, tier 5 adds Ace Pokemon. Moves: tier 4 swaps one move per mon, tier 5 swaps a second (tier 5 keeps the tier 4 swap). Tier 2 is unchanged. Untested in play.

## v0.1.66
- **Thunderfury is now a real held item** (still `ITEM_GLIMMERING_CHARM`, moved from Key Items to Items, cannot be sold or tossed): the holder deals 10% more damage (`HOLD_EFFECT_GJT_THUNDERFURY` in `GetAttackerItemsModifier`) and each damaging attack from an opponent has a 10% chance to be parried ("X parried the attack with THUNDERFURY!"), handled just before the Protect check in `battle_move_resolution.c`. Untested in game.

## v0.1.65
- **Leader rematch pack.** All eight gym leaders now give their Mega Stone on their first rematch, and their rematch teams (`TRAINER_<LEADER>_2` to `_5`, 4 to 6 mons, same level ranges as before, IV 31) are rebuilt around that Mega: Roxanne/C'Thun Steelix, Brawly/Garrosh Falinks, Wattson/Lei Shen Manectric, Flannery/Ragnaros Camerupt, Norman/Scott Kangaskhan, Winona/Thunderaan Altaria, Tate and Liza/Windrunner Sableye, Juan/Jaina Slowbro. Leader names in the rematch teams now match the WoW names.
- **PokeNav calls** rewritten for all eight (they thank you for freeing them, say they are not ready yet, then offer the rematch). Placeholder-quality; edit freely in `data/text/match_call.inc`.
- **Badge-time stones removed** (gyms 5 to 8). Freed stones re-homed: Excadrite to the Meteor Falls ball, Gardevoirite to the New Mauville ball, Galladite to a Route 120 ball, Gyaradosite into the Aqua group (replacing Slowbronite), Cameruptite out of the Magma group (now Houndoominite, Charizardite X and Y).
- **Flannery returns to the Lavaridge gym** after the Petalburg badge so her rematch is reachable.
- New flags: `FLAG_RECEIVED_FLANNERY_MEGA`, `_NORMAN_`, `_WINONA_`, `_TATELIZA_`, `_JUAN_`.

## v0.1.64
- **Power TMs**: gym TMs upgraded (flags unchanged, texts updated): Rustboro Iron Tail (was Rock Tomb), Dewford Brick Break (was Bulk Up), Mauville Thunderbolt (was Shock Wave), Lavaridge Overheat (kept), Petalburg Facade (kept, Scott's gag), Fortree Earthquake (was Aerial Ace), Mossdeep Shadow Ball (was Calm Mind), Sootopolis Blizzard (was Water Pulse). Table in `wow-docs/design/vitamins-and-rewards.md`.
- **Mega Stones on rematches**: Roxanne's first rematch gives Excadrite, Brawly's gives Falinksite (flags `FLAG_RECEIVED_ROXANNE_MEGA`, `FLAG_RECEIVED_BRAWLY_MEGA`), joining Wattson's Manectite.

## v0.1.63
- **Mega Stones before the Mega Bracelet moved**: Manectite is now Wattson's first rematch reward (flag `FLAG_RECEIVED_WATTSON_MEGA`), Flannery gives none, and Charizardite X joins Y in the Magma Hideout group. Nothing is given before gym 5 now.

## v0.1.62
- **27 Mega Stones placed** (list in `wow-docs/design/mega-stones.md`): gyms 3 to 8 (Tate and Liza give two), a group of three after the Magma Hideout (Maxie) and another after the Aqua Hideout (Matt), five NPC bonus gifts, and nine replacing ordinary items on the ground or hidden. Scripts in `data/scripts/gjt_mega_stones.inc`. Untested in game.
- **Mega Bracelet**: the Mega Ring key item is renamed Mega Bracelet and Norman (gym 5) gives it. Mega Evolution needs it.

## v0.1.61
- **Specialization Stone** (new item "Spec Stone", 5,000): use it from the bag on a class Pokemon, pick the Pokemon, then pick a specialization from a menu (Druid shows four). Base and middle forms evolve into the chosen spec's middle form; final forms switch to the chosen final form. Same item for first spec and respec. Code: `src/gjt_spec_stone.c`, scripts: `data/scripts/gjt_spec_stone.inc`.
- **Where to get it**: Dewford gym guide (replaces the Fire/Water/Leaf stone gift), Lavaridge Pokemon Center after the Flannery badge (a second one, for flexibility), and Lilycove Department Store 3F (5,000, first on the list).
- All class evolution table entries that used Fire/Water/Leaf/Sun/Shiny/Moon/Dawn stones now point at the Spec Stone, so ordinary stones (Mauville mart, etc.) no longer evolve class Pokemon. Non-class Pokemon are unchanged. Untested in game.

## v0.1.60
- **Vitamin scarcity pass**: the Slateport market stall no longer sells vitamins (now Energy Powder, Energy Root, Heal Powder, Revival Herb). Ever Grande Pokemon Center has a vitamin clerk (the old woman NPC, default vitamin price) so players can catch a new team member up right before the League. All 21 mints now cost 5,000 (Lilycove 3F).

## v0.1.59
- **Vitamin reward schedule**: gyms now give 10, 10, 10, 15, 20, 25, 30, 30 vitamins (150 total, 25 of each type) with an even spread of all six types, replacing the old 30-each at gyms 1, 3, 5 and 8 only. Gyms 2, 4, 6 and 7 gained rewards (leader defeat scripts via `data/scripts/gjt_gym_vitamins.inc`).
- **Lilycove Department Store 3F** now sells mints (all 21) instead of vitamins. Design: `wow-docs/design/vitamins-and-rewards.md`.

## v0.1.58
- **Dimensius hazard changed to Singularity**: no more trap. Any of your Pokemon that stays on the field two turns in a row takes 1/8 max HP at end of turn; switching resets the count. Replaces the Black Hole (Magma Storm style) from v0.1.52.
- **Boss EVs made legal**: Elite Four and Champion mons now have 85 EVs in each stat (510 total, 0 Speed on Sidney's slow Trick Room mons), replacing the 170-each placeholder.

## v0.1.57
- **Boss EVs**: every Elite Four and Champion mon now has 170 EVs in each stat (0 Speed EVs on Sidney's slow Trick Room mons). Per `wow-docs/design/power-scaling.md`, this should make the E4 an even fight for an EV-trained player while casual players stay behind. Test and tune.

## v0.1.56
- **New trainer pics**: Drake (Xal'atath) is now an original elven void-sorceress sprite and the Champion (Dimensius) is an original horned void colossus over a consumed globe. Both are placeholder art generated procedurally (scripts in `wow-tools/sprites/`), 64x64, 16 colors, replacing `elite_four_drake.png` and `champion_wallace.png`. Drake/Champion names and intro text are unchanged.

## v0.1.55
- **All five Elite Four / Champion teams finalized** with a control-leaning moveset pass (about three attacks plus one utility: Taunt, Thunder Wave, Will-O-Wisp, Encore, Toxic, Protect). Sidney's Palkia is Origin Palkia (Lustrous Globe) and he has Protect on Dhelmise/Palkia. Phoebe: Focus Sash Kleavor, Mesprit Calm Mind. Glacia: Razor Claw Weavile, Swords Dance only on Mimikyu. Drake: Taunt/Foul Play on the whisperers, Night Slash Kartana. Champion Wallace (Dimensius): Dusknoir (Trick Room), Deoxys, Dialga, Lunala, Necrozma, Eternatus. Eternamax not used. Untested.

## v0.1.54
- **Sidney is now a double battle with a Trick Room team**: Malamar (sets the room), slow Tentacruel, Octillery, Dhelmise (0 Speed IVs, Speed-lowering natures), then fast closers Darkrai and Palkia. Toxic Spikes and Absol/Toxapex dropped. Phoebe's Mesprit now has Calm Mind instead of Trick Room.

## v0.1.53
- **Elite Four teams (first four)**, level 58-60, themed on their old gods. Sidney/N'Zoth: Malamar, Tentacruel, Octillery, Absol, Darkrai, Palkia. Phoebe/Y'shaarj: Mesprit (Trick Room), Kleavor (Stone Axe), Scizor, Genesect, Hydreigon, Yveltal. Glacia/Yogg-Saron: Mega Froslass lead, Hisuian Zoroark, Mimikyu, Weavile, Kyurem, Guzzlord. Drake/Xal'atath: Gothitelle, Sableye, Kartana, Tyranitar, Mega Mewtwo Y, Giratina. Champion still vanilla. Untested on emulator (Mega use by trainers unverified).

## v0.1.52
- **Elite Four hazards, part 2.** Glacia / Yogg-Saron "Memories of Betrayal": at end of turn an echo of your last move hits you for 1/8 of the damage it dealt; a status move echoes for 1/8 max HP but fizzles 50% of the time. Drake / Xal'atath "Her Master Plan": whenever your stats are raised, her active mon gets the same raises. Champion Wallace / Dimensius "Black Hole": a Magma Storm that never expires (1/8 HP per turn, traps your Pokemon, reapplies if broken). Untested on emulator.

## v0.1.51
- **Elite Four hazards, part 1** (`src/gjt_elite_four.c`, keyed to trainer id). Sidney / N'Zoth, "Rumors of the Deep": your Pokemon alternate on switch-in (lead included), first confusion, then a Whirlpool bind credited to N'Zoth's active mon. Phoebe / Y'shaarj, "The Sha": after your Pokemon uses a move, physical = Sha of Anger (you are Taunted), status = Sha of Pride (1/8 max HP), special = Sha of Violence (-1 crit stage, stacks, clears on switch). Untested on emulator. Design in `wow-docs/design/elite-four.md`.

## v0.1.50
- Encounter tables now stack about 9 distinct species over the 12 land slots (top species about 25%), closer to the hand-made early tables. Every species in the list still appears somewhere. Seafloor Cavern and Cave of Origin are rebuilt (no more Zubat-only), and Charmeleon is a rare Magma Hideout 4F night encounter. Tables regenerated, so slots shift again.

## v0.1.49
- Type balance: added Fairy (Snubbull, Spritzee), Electric (Plusle, Pachirisu) and Ice (Snorunt, Cubchoo) to the encounter list and worked them into routes 112-114 and 119-123, Jagged Pass and the Mauville/Shoal areas. Encounter tables were regenerated, so individual slots differ from v0.1.48.

## v0.1.48
- **Encounter tables rebuilt** from the new species/stage/rarity list (`wow-docs/data/pokemon-stages.csv`). Early routes keep their Day tables; mid and late routes, caves, Safari Zone and sea routes are rebuilt by theme. Rarity decides the slot (common on top, rare in the 4% slots, extremely rare only in hand-placed 1% slots: Mew, Jirachi, Landorus, Tornadus, Thundurus, Chi-Yu).
- **Day/night encounters on.** 70 maps got a `_Night` land table (more Dark/Ghost/Poison/Psychic). Morning and evening use the Day table. Needs a clock: if your emulator has no RTC, you'll only see one of the two tables.
- Details and per-map lists: `wow-docs/design/encounter-tables.md`; tool: `wow-tools/rebuild_encounters.py`.

## Tooling (no ROM): mandatory-trainer finder
- `wow-tools/mandatory_trainers.py` finds which trainers are unavoidable between a map's entrances/exits (path search that avoids sight lines). `MAP_X` for one map, `--all` writes `wow-docs/design/mandatory-trainers.md` (scan of every map). Limits: per-map only (multi-floor dungeons need manual chaining), ledges one-way, water/NPCs block, elevation and bridges ignored.

## v0.1.47
- **Trainer pass retuned (v0.1.46 was too hard).** Held items are now scarce: none below level 20; level 20-34 only some aces (Sitrus Berry/Leftovers); level 35+ aces get Life Orb/Leftovers, some unevolved mons Eviolite, a few Sitrus Berries. Extra mons now only go to trainers with 2 or fewer mons whose top level is 15+ (so early routes are unchanged).

## v0.1.46
- **Trainer difficulty pass.** 692 regular trainers (routes, class trainers, grunts, admins and their rematches) now carry held items and most gained one extra Pokémon (cap 6, only trainers with a mon at level 8+). Skipped: gym leaders, Elite Four, Champion, rivals, frontier heads, and every trainer that already had hand-picked items.
- Items: Eviolite on unevolved mons (level 10+); Oran/Sitrus Berry below level 20; at 20+ the ace gets Life Orb (strong attackers) or Leftovers (bulky), the lead gets Focus Sash, others Sitrus Berry/Leftovers.
- Extra mons are copied from another trainer of the same class at a similar level, at the party's top level. Script used: one-off, results are in `src/data/trainers.party`.
- Not done: gym leader/E4 retune, level bumps, middle-form usage by trainers.

## v0.1.45
- **Three-stage class evolutions.** Base + spec stone now gives a middle form (same name/art/ability as the final spec, BST about 465); middle evolves to the final at level 34. 25 new species (ids 1612-1636) covering DK, Mage, Warrior, Shaman, Druid, Monk, Paladin, Hunter.
- Druid/Warrior species checks go through `NormalizeClassSpecies` so middle forms behave like finals.
- **Save safety:** dex flag area fixed at 256 bytes (new species no longer shift the save). Added `VAR_GJT_SAVE_VERSION` stamped on load. NOTE: this changes the save layout once, so saves from v0.1.44 and earlier will not load correctly.

## v0.1.44
- **Maxie is now SAM, Archie is now ED** (stand-in sprites; names, speaker tags and mentions in other characters' text changed).
- Sam fields a sun team (Torkoal with Drought, Dragon line, Miltank, Cloyster, Blood DK). Ed fields a rain team (Pelipper with Drizzle, Kingdra, Barraskewda, Brew Monk, Blastoise).
- Two new Ed battles: Slateport Harbor and Meteor Falls (new trainers 855 and 856).

## v0.1.43
- **Tame Beast** (move 967, Beast Hunter learns it at 10): catch a wild Pokémon as your one pet. Odds are a Poké Ball's x1.5, no ball needed. The pet fights with +10% Atk/Def/SpA/SpD/Spe and Spirit Bond. Fails on trainers or if you already have a pet.

## v0.1.42
- **Hunter class added** (Accelgor art, recolored). Hunter (Bug, Compound Eyes), Beast Hunter (Spirit Bond), Marks Hunter (Trueshot Aura), Surv Hunter (Bug/Fighting, Relentless Hunter). Khadgar and the test guide hand out Hunter.
- New moves (954-966): Concussive Shot, Arcane Shot, Serpent Sting, Raptor Strike, Steady Shot, Immolation/Snake/Freezing Trap (consumed on first affected switch-in), Disengage, Kill Command, Sniper Shot, Mongoose Bite (needs a missed attack first), Chimaera Shot.
- **Tame Beast and forced doubles are not in yet.** Spirit Bond treats the doubles partner as the pet for now. Learnsets are drafts. Tests: `hunter.c` (11).

## v0.1.41
- **Paladin class added** (Bisharp art recolored by spec). Species: Paladin (Steel/Fairy, Justified), Prot Paladin (Devotion Aura), Holy Paladin (Concentration Aura), Ret Paladin (Steel/Fire, Retribution Aura). Khadgar and the test guide hand out Paladin.
- New moves (940-953): Avenger's Shield, Blessing of Kings/Wisdom/Might, Avenging Wrath, Holy Shock, Consecration, Repentance, Holy Strike, Seals of Light/Command/Justice, Judgement, plus a hidden Command Strike.
- Judgement consumes the active seal (my default, tell me if you'd rather it keep it). Learnsets are drafts. Tests: `paladin.c`.

## v0.1.40
- **Monk class added.** Four species on recolored Sawk art (sea-green skin; belt: brown base, white Mistweaver, orange Brewmaster, red Windwalker): Monk (Fairy, Limber), Mist Monk (Fairy), Brew Monk (Fire/Fairy), Wind Monk (Fairy/Fighting). Stats are the approved draft: Brewmaster 115/95/105/65/95/60, Windwalker 85/120/80/60/80/115. Evolve by Moon Stone (Mistweaver), Sun Stone (Brewmaster) or Shiny Stone (Windwalker). Khadgar and the test guide hand out Monk.
- New moves (ids 928-939): Tiger Palm, Rising Sun Kick (2 PP), Blackout Kick (2 hits, 20% per hit to refund a Rising Sun Kick PP), Spinning Crane Kick (one 60-power spread hit, because the engine can't multi-hit spread moves), Jade Lightning, Whirling Dragon (needs Rising Sun Kick and Blackout Kick used first, then resets both), Keg Smash (-1 accuracy, soaks the foe in liquor), Breath of Fire (35% burn, 100% and consumes the liquor), Purifying Brew, Celestial Brew, Life Cocoon (free Substitute + Aqua Ring, 1 PP), Ring of Peace (protect; physical attackers lose 1 Speed).
- New abilities: **Stagger** (Brewmaster: incoming damage -25%, each hit adds a stagger level up to 3, ticking 1/16, 1/8, 1/4 max HP per turn; the level eases down 1 per turn it isn't hit; level 3 gives +1 Atk and +1 Speed), **Soothing Mist** (Mistweaver: double Shell Bell that heals the lowest-HP party member, benched mons included), **Combo Strikes** (Windwalker: +20% damage when not repeating the previous move).
- Purifying Brew banks the stagger cleared (up to 3 stacks). Celestial Brew turns the stacks into a shield worth 25/50/100% max HP that absorbs damage until switch-out.
- Learnsets are first drafts. Tests: `monk.c` (11 tests).

## v0.1.39
- Warrior's Charge lost its exclamation point.

## v0.1.38
- Moonfire power 40 -> 20.
- Charge (Warrior) now has +1 priority. Still first turn only after switch-in, -1 foe Speed, +5 rage.
- A Druid trainer (Hiker, right wall at 12,5) now stands in the 1F of 15 Pokémon Centers using the standard layout (Oldale, Petalburg, Rustboro, Dewford, Slateport, Mauville, Verdanturf, Fallarbor, Fortree, Lilycove, Mossdeep, Sootopolis, Pacifidlog, Ever Grande, Battle Frontier). Lavaridge's center has its own layout and is not done.

## v0.1.37
- Khadgar's class picker now offers Warrior, Shaman and Druid alongside Death Knight and Mage.
- Druid forms have their own allowed-move lists (`IsMoveAllowedInDruidForm`). Each form takes its own affinity moves plus a shared list; Moonfire is open to all. Bear: Growl, Vine Whip, Bulk Up, Rock Throw, Rock Slide, Body Press, Stone Edge, Earthquake. Cat: Growl, Vine Whip, Razor Leaf, Quick Attack, Slash, Poison Jab, X-Scissor, Swords Dance. Tree: Leech Seed, Mega Drain, Synthesis, Aromatherapy, Giga Drain, Ingrain, Solar Beam. Owlkin: Leech Seed, Fairy Wind, Disarming Voice, Energy Ball, Dazzling Gleam, Calm Mind, Moonblast, Solar Beam. The trainer menu only lists allowed moves, and a disallowed stored move is skipped in battle.

## v0.1.36
- Druid trainer menu (test guide in the bedroom, new "DRUID TRAINER" option). Pick a Druid, a form (Bear, Cat, plus Tree for Resto and Owlkin for Boomy), a slot, then a move. Known moves = the Druid's learnset up to its level, minus the shift moves. "Clear slot" leaves a slot empty and it stays empty (no auto-fill). Picking a move already in another slot of that form moves it.
- Becomes a real NPC once a town is chosen.

## v0.1.35
- Druid form loadouts. Shifting swaps the move list: each form has up to 3 assigned moves plus Unshift (always last). Base form keeps the Pokémon's own moves.
- Bear and Cat moves (and Unshift) no longer take normal move slots. They are auto-assigned to their form as learned (first 3, in level order). A 4th one waits for the Druid trainer NPC (not built yet).
- Tree Form auto-fills with Resto's heals and Owlkin Form with Boomy's spells (Wrath, Starfire, Starsurge, Celestial Alignment). These are also normal moves.
- Form moves keep their own PP. It is saved per Druid in SaveBlock3 (20 Druids, 800 bytes) and refilled at a Pokémon Center. Base-move PP is untouched by shifting.
- To switch forms you now Unshift first (Unshift is in every form's list).
- Moved 3 class statics from IWRAM to EWRAM.

## v0.1.34
- Shared Druid moves: Wrath (Grass special, 45, lv6), Moonfire (Fairy special, 40, always burns, lv10). Rake moved to lv18.
- Boomy: Starfire (Grass special 80, 20% lower Sp. Def, lv26), Starsurge (Fairy special 70, 20% +1 Sp. Atk, lv32), Solar Beam (lv40, no charge turn in Owlkin Form), Celestial Alignment (lv46, Boomy only, 1 PP: +2 Sp. Atk and +1 crit stage for 2 turns, then both removed).
- Resto: Rejuvenation (lv14, self or ally, no upfront heal, 1/8 max HP at the end of each of 3 turns, stacks with the Efflorescence bloom), Swiftmend (lv30, consumes Rejuvenation, heals 50%, fails without it), Wild Growth (lv38, user and ally 25%), Solar Beam (lv40), Tranquility (lv50, whole team 35%, +1 Sp. Def, 1 PP).
- Tranquility's and Celestial Alignment's stat changes apply silently (no "rose" message yet).

## v0.1.33
- Feral combo points (cap 5, shown after each change). Shred (Normal, 40 power, +1 point, +2 on a crit, always crits the first turn after switching in or shifting form), Rake (Grass, 35 power, always poisons, +1), Ferocious Bite (Normal, 20 power +20 per point, spends all). All need Cat Form.
- Bear rage: a Druid in Bear Form builds rage exactly like the Warrior (+1 hitting, +1 being hit, cap 10). Maul (Rock, 70, costs 3), Mangle (Rock, 45, +2 rage), Ironfur (+2 Def, costs 4), Thrash (Grass, 50, hits both foes, +2 rage, 35% poison), Frenzied Regen (heals 60%, costs 5). All need Bear Form.
- Survival Instincts is now once per battle, not per switch-in.
- Learnsets: Feral Rake 16, Shred 20, Ferocious Bite 24. Guardian Maul 18, Thrash 22, Ironfur 26, Mangle 28, Frenzied Regen 34.
- Still to come: Boomy and Resto moves, Moonfire, Wrath.

## v0.1.32
- Guardian's ability is now Survival Instincts (replaces Thick Hide): the first time its HP falls to 30% or less, it heals 60% for free (once per switch-in).

## v0.1.31
- Druid abilities live. Efflorescence (Resto): on switch-in, a bloom on your side heals every ally 1/16 max HP at the end of each of the next 3 turns. Predatory Swiftness (Feral): after a move that crits, the next move gains +1 priority. Thick Hide (Guardian): at half HP or less, takes 25% less damage. Eclipse (Boomy): Grass moves hit 30% harder on odd turns (1, 3, ...), Fairy moves on even turns.
- Numbers for Thick Hide and Eclipse were my picks; easy to tune.

## v0.1.30
- Druid forms live. Bear Form (+1 Def/Sp. Def), Cat Form (+1 Atk/Speed), Tree Form (Resto only: +1 Sp. Def, your healing moves 25% stronger), Owlkin Form (Boomy only: +1 Sp. Atk), Unshift (Protect that returns you to base form). Switching forms swaps the old boosts for the new ones and counts as switching in.
- Forms swap the battle sprite only: Bear = Grotle (Torterra for Guardian), Cat = Purrloin (Liepard for Feral), Tree = Sudowoodo, Owlkin = Noctowl. Evolved Druids are now the green Sunflora in their base form.
- Learnsets: Unshift 8, Bear Form 10, Cat Form 18 for everyone; Tree/Owlkin Form on evolution.
- Not yet: Efflorescence and other Druid abilities, combo points, bear rage, the custom Druid attacks/heals.

## v0.1.29
- Boomy Druid: Noctowl's brow tufts and eye band recolored blue (beak and talons pick up the blue too).

## v0.1.28
- Druid line (stage 1): Druid (Grass, Sunkern art), Resto (Sudowoodo art, orange wood), Feral (Grass/Normal, brown Liepard), Guardian (Grass/Rock, brown Torterra), Boomy (Grass/Fairy, Noctowl with blue eyes). Sheet stats; base Druid 65/55/70/70/70/60.
- Evolution (assumed): Moon -> Resto, Shiny -> Feral, Dawn -> Guardian, Sun -> Boomy.
- Abilities registered with no effect yet: Efflorescence, Predatory Swiftness, Thick Hide, Eclipse. Natural Cure on the base.
- Learnsets use regular Pokemon moves only so far (fillers); forms, combo points, bear rage and the custom Druid moves come next.
- Test NPC also hands out a Druid and Dawn Stones.

## v0.1.27
- Magma Totem: 30% chance to burn each foe it hits.
- Chain Lightning is a normal pick-your-target move again. After it hits, the lightning arcs to the other foe (doubles) for half of the damage it would have dealt there.

## v0.1.26
- Shaman stage 2: Windfury Weapon and Elemental Overload live (20% to repeat, chaining up to 5 repeats; shows as a multi-hit). Plain single-hit damaging moves only.
- Totems (4 turns, own side): Stoneskin (-25% physical damage taken), Searing (foes lose 1/8 per turn), Windfury (allies' physical hits can repeat), Healing Stream (team heals 1/16 per turn), Grounding (Light Screen + Mud Sport), Earthbind (foes' Speed held at -1 stage), Magma Totem (Lava Plume on foes at end of each of the 2 turns after the cast; no burn chance yet).
- New moves: Lava Burst (always crits a burned target), Riptide (12.5% now, 1/16 for 4 turns), Chain Lightning (main target full, other foe half; in doubles the first foe is main, no target menu), totems.
- Learnsets updated (Stoneskin 16, Searing 20, Earthbind 30, Grounding 46, Healing Wave 16, Stormstrike 20, Lava Burst 24, Riptide 28, Chain Lightning 32, Windfury Totem 42, Healing Stream 44, Magma Totem 44).
- All Warrior sprites recolored (Arms red, Fury orange, Protection steel blue, base bronze).

## v0.1.25
- Shaman line (stage 1): Shaman (Electric), Resto (Electric/Water), Enhancement (Electric/Flying), Elemental (Electric/Fire). Evolve with Moon/Shiny/Sun stones (Moon -> Resto, Shiny -> Enhancement, Sun -> Elemental). Placeholder Timburr/Conkeldurr sprites, recolored per spec.
- Abilities registered: Static, Storm Drain, Windfury Weapon and Elemental Overload (the last two have no effect yet).
- New moves: Lightning Bolt, Flame Shock, Stormstrike, Healing Wave (any friendly target, 40%), Earth Shock, Frost Shock, Bloodlust (+2 Atk/Sp. Atk to user and allies).
- Not yet in: Lava Burst, Riptide, Chain Lightning, all totems, the repeat-attack abilities.
- Test NPC now also hands out a Shaman.

## v0.1.24
- Spell Reflect now reflects the real damage the blocked special move would have dealt (1x, not Mirror Coat's 2x), instead of a flat 1/4 HP.

## v0.1.23
- Spell Reflect (Protection, Steel, 3 PP, priority +4): blocks special attacks this turn and throws them back, so the attacker loses 1/4 of its max HP. Not true Mirror Coat damage yet.
- Sweeping Strikes (Arms/Fury, 5 PP): for 4 turns, the user's single-target attacks hit every foe.
- Learned at 44 (Arms/Fury: Sweeping Strikes, Protection: Spell Reflect).
- Bleed confirmed absent from this codebase; Rend still poisons.

## v0.1.22
- Warrior rage display (interim): a battle message "<name>'s rage: N/10" whenever a Warrior's rage changes. A healthbox number or bar is still wanted but needs on-screen testing.

## v0.1.21
- Warrior rage (stage 2): new rage counter (max 10, resets on switch-out). Warriors gain 1 rage when they damage an opponent and 1 when an opponent damages them. Rage-cost moves fail if you can't afford them.
- New moves: Mortal Strike (4 rage, 60 power, heal block), Execute (spends all rage, 15 power per point), Charge! (first turn only, slows the foe, +5 rage), Victory Rush (heals 25% after a KO), Rampage (5 rage, 4 hits, +1 crit stage afterwards). Rend now costs 2 rage.
- Abilities live: Sudden Death (20% to refund a move's rage cost), Enrage (a KO raises Attack or Speed at random), Shield Specialization (20% to negate a physical hit).
- Not yet: Spell Reflect, Sweeping Strikes, rage display in battle, bleed (Rend/Whirlwind use poison/plain damage).

## v0.1.20
- Warrior line added (stage 1): Warrior (Fighting) evolves by Moon / Sun / Shiny Stone into Arms, Fury or Protection (all Fighting/Steel). Placeholder sprites: Timburr, Machamp, Mienshao, Bastiodon.
- New moves: Sunder Armor (-3 Def), Battle Shout, Command Shout (heal 40% self + ally), Colossus, Challenge (Warrior Taunt, Follow Me redirect), W. Whirlwind, Rend (poisons; bleed isn't implemented).
- New abilities registered (effects pending): Sudden Death, Enrage, Shield Specialization.
- Test NPC now also gives a level 5 Warrior and Moon/Sun/Shiny Stones.
- Not yet in: rage counter, rage-cost moves (Mortal Strike, Execute, Rampage, Charge, Victory Rush, Sweeping Strikes, Spell Reflect), ability effects.

## v0.1.19
- Sootopolis B1F filler texts rewritten (Dalaran mages Tiffany, Bethany, Crissy, Olivia; Kul Tiran sailors Bridget, Daphne, Annika).
- Warrior class design notes added (Arms ability: Sudden Death).

## v0.1.18
- Magni's Sootopolis Gym Guide texts (ice cracks then breaks, admiral warning, League foreshadowing).

## v0.1.17
- Jaina (Sootopolis) full text set: defeat, badge, TM, after-fight, Fortree reminder, plaque, rematch placeholders.
- Daelin's title is now ADMIRAL (new trainer class `TRAINER_CLASS_ADMIRAL`).

## v0.1.16 (2026-11-16)
- Daelin uses Drake's overworld and battle sprites. Jaina intro added (body swap with Juan; she keeps Juan's sprite).

## v0.1.15 (2026-11-16)
- Sootopolis: Taelia and Daelin texts, Daelin ace line (trainer slide), Daelin vitamin reward (5 of each, once, `FLAG_RECEIVED_DAELIN_VITAMINS`), Jaina's Articuno (Snow Warning) replacing Alolan Ninetales.

## v0.1.14 (2026-11-16)
- Mekkatorque ace line: trainer slide on his last switch-in (`sTrainerSlides` in `src/trainer_slide.c`, keyed by trainer constant `TRAINER_ANDREA`).

## v0.1.13 (2026-11-16)
- Sootopolis: Taelia moved to the left side of Jaina's room so she no longer blocks access to Jaina.

## v0.1.12 (2026-11-16)
- Sootopolis gym drafted: Jaina (dual weather), Mekkatorque (entrance, 1F), Taelia Fordragon (below Jaina, 1F), secret boss Daelin Proudmoore (top of B1F), seven Dalaran mage / Kul Tiran sailor fillers on B1F. Ice-floor puzzle kept. Trainer and Jaina texts are still vanilla. Test NPC: Sootopolis warp (entry 12). Magni no longer reintroduces himself after Rustboro.

## v0.1.11 (2026-11-16)
- Mossdeep gym texts: all six lieutenants (Nathanos, Varimathras, Arator, Turalyon, Rhonin, Vereesa), the Sylvanas + Alleria double battle, badge/TM text, Magni's guide lines, statue plaque and placeholder rematch lines. Saved in `design/mossdeep-texts.md`.

## v0.1.10 (2026-11-16)
- Mossdeep gym hall shortened (10x31) and decorated: side walls, center runner, statue pairs. Lieutenants now fight in back-to-back pairs two rows apart (Nathanos then Varimathras, Arator then Turalyon, Rhonin then Vereesa), so each pair feels like one chained encounter. Test NPC Mossdeep warp updated.

## v0.1.9 (2026-11-16)
- Mossdeep gym: statue tops added (metatile 516 sits above 524). Map renderer and layout script saved in `wow-docs/tools/`.

## v0.1.8 (2026-11-16)
- Mossdeep gym drafted: six lieutenants (Nathanos, Varimathras, Arator, Turalyon, Rhonin, Vereesa), Hunter's Mark text for opponent Dire Hit, and the Sylvanas + Alleria double battle (see `design/bosses.md`).
- Mossdeep gym map replaced with a straight hall (10x35): enter at the bottom, trainers alternate left and right walls, sisters at the top. Warp pads and rotating-tile puzzle removed. Trainer and sister texts are still the old vanilla texts.
- Test NPC: Mossdeep gym warp (entry 11).

## v0.1.7 (2026-11-16)
- Test NPC: warps for the Petalburg gym (skips the Wally tutorial by setting the gym ready state) and Fortree gym; supplies now include the Windseeker Binding for testing the Thunderaan seal.

## v0.1.6 (2026-11-16)
- Fortree boss-by-boss pass: Anshal (Sitrus Tropius, Castform sun), Nezir (hail: Delibird, Glalie, Alolan Sandslash, Swanna, Castform), Rohash (Shiftry Wind Rider, Castform rain), Faceless One (toned down, Octillery, Explosion Claydol, Will Suicide AI), Thunderaan (5 mons: Mega Pidgeot added, Altaria without Roost). AI test: Castform uses Weather Ball once weather is set.

## v0.1.5 (2026-11-16)
- Fortree gym draft (Prince Thunderaan, Conclave of the Wind, Faceless One), Windseeker Binding from the Ragnaros scene, sealing scene giving Thunderfury (placeholder item, no effect yet).

## v0.1.4 (2026-11-16)
- Petalburg gym first draft: Scott in Norman's body (humor cameo), 4-mon team, gym trainers swapped to Swimmer/Black Belt/Beauty with 2 mons each and "stunned by Scott" lines, Magni confused guide text, one-time vitamins from Scott.

## v0.1.3 (2026-11-16)
- Ragnaros team: Magmar, Heatmor, Camerupt, Typhlosion (ace). Victory cutscene: defeat narration, forced warp to the Lavaridge Pokemon Center, Nurse Joy takes Flannery, Magni gives badge and TM. Lavaridge gym guide rewritten in Magni's voice.

## v0.1.2 (2026-11-16)
- Lavaridge lieutenants redesigned with Charlie: Beth'tilac (web control, DPS-check Larvesta), Alysrazor (Fly phases, Talonflame ace), Staghelm (Cat and Moonkin forms, Scovillain), Ryolith feet (mirrored Rock/Fire, Carkol aces). Ryolith's feet now face each other on B1F row 17 and should trigger one two-trainer double battle (untested). Ragnaros still draft.

## v0.1.1 (2026-11-16)
- Lavaridge gym first draft (Firelands): Ragnaros (leader, cap 29), Staghelm, Alysrazor, Beth'tilac, Ryolith's left and right feet. Cole, Gerald and Jeff removed; vanilla hot-sand puzzle kept. All teams and text are DRAFT.
- Test NPC: Lavaridge Gym warp.

## v0.1.0 (2026-11-16)
First numbered build.
- Synced to upstream pokeemerald-expansion v1.17.3.
- Death Knight (Blood/Frost/Unholy) and Mage (Frost/Fire/Arcane) classes, moves, abilities, recolored sprites.
- Gym text pass (Rustboro, Dewford, Mauville), Mauville post-win fix, unterminated-string fixes, one-time guide loot.
- Test NPC in the player's bedroom: gym warps, supplies, class Pokémon, per-badge toggles.
