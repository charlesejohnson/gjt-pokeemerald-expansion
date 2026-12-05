# Azerite TM compatibility: independent audit

Audit date: 2026-12-02, branch `gjt`. Subject: `wow-docs/design/azerite-tm-compat.md` (the "plan"). Method: every claim re-derived from `src/data/moves_info.h`, `src/battle_move_resolution.c`, `src/battle_util.c`, `src/battle_script_commands.c`, `src/battle_set_effect.c`, `data/battle_scripts_1.s`, `src/data/wild_encounters.json`, `data/**/*.inc`, `src/data/pokemon/species_info/*`, `src/data/pokemon/all_learnables.json`, `tools/learnset_helpers/*`, `include/constants/{tms_hms,items,global}.h`, `src/data/items.h`. Nothing in `src/`, `include/`, `data/` was edited.

## Verdict summary

| Step | Verdict |
|---|---|
| 1. Facts | OK with minor fixes (table is accurate; 4 of 4 oddities real; 7 new oddities found) |
| 2. Exclusions | NEEDS FIXES (only 9 of the 40 exclusions are truly class-only; 18 can ship now) |
| 3. Species coverage | NEEDS FIXES (list is close, but 19 keys depend on unplaced items and 5 real ones are missing) |
| 4. Thematic audit | NEEDS FIXES (systematic evolution-line gaps, 67 weak/wrong pairs, whole types starved) |
| 5. Recommendation | see below (widen to 25-60 per move, 0-6 per species; +505 pairs for 20 moves) |
| 6. Implementation notes | NEEDS FIXES (3 blockers, 2 wrong claims) |

Headline numbers: the plan's own scorer matched **1,585** species-move pairs (sum of the "Pool" column) and then truncated to 898 with the 14-per-move and 4-per-species caps. 101 of the 361 species that got moves are sitting exactly on the cap of 4. 161 of 208 evolution families that got any move have only part of the line covered (753 pairs would be needed to complete them).

---

## 1. FACTS

### 1a. Table accuracy

I parsed the plan's section 1 table (120 rows) and compared id-name, in-game name, type, category, power, accuracy and PP against `moves_info.h`. **120 of 120 rows match.** Effect text was then read by hand for 30 moves (list below).

### 1b. The four claimed data oddities

| Claim | Real? | Evidence |
|---|---|---|
| Moonfire coded 20 BP, design says 40 | **Real** | `moves_info.h` `MOVE_MOONFIRE` power 20, Fairy special, always burns (100% `MOVE_EFFECT_BURN`). `wow-docs/design/classes.md:115` says "Fairy special, 40 power, 15 PP, 100% acc, lv10 ... Both approved". |
| Consumption displays as "Death Strike" | **Real** | `MOVE_CONSUMPTION` `.name = "Death Strike"` (75 BP, hits both foes, 50% drain, `EFFECT_HIT`), while the real `MOVE_DEATH_STRIKE` (70 BP, `EFFECT_DEATH_STRIKE`, costs 2 Runic Power) has the same name. `wow-docs/data/stats-moves.csv` line 33 names the move "Consumption". Only level-up user: `gen_9.h:22363` (`LEVEL_UP_MOVE(36, MOVE_CONSUMPTION)`). |
| Blood Boil is in no learnset | **Real** | `grep MOVE_BLOOD_BOIL` hits only `constants/moves.h` and `moves_info.h`. Its effect `MOVE_EFFECT_BLOOD_BOIL` (`battle_set_effect.c:1082`) is just Leech Seed with a custom message (fails on Grass types). Note the DK tracker lists it at 20 BP while CSV and code say 35. |
| Frost Nova 100% freeze/frostbite | **Real, plus a target mismatch** | `MOVE_EFFECT_FREEZE_OR_FROSTBITE` chance 100 plus 100% -1 Speed, accuracy 100, `B_USE_FROSTBITE TRUE` so it is always frostbite. The design CSV (`stats-moves.csv:72`) says target "both enemies and ally" (spread); the code has `TARGET_SELECTED` (single). It is also an `EFFECT_HIT` move with `DAMAGE_CATEGORY_STATUS` and power 0, which is unusual: in-game test needed that the additional effects fire for a status-category EFFECT_HIT. |

### 1c. New oddities the plan missed or got wrong

1. **Sunder Armor lowers Defense by 3 stages** (`.defense = 3` in `STAT_CHANGE_EFFECT_MINUS`), 100% accuracy, 20 PP, Normal. The plan calls it "sharply lowering" (that is 2). As a free TM this is stronger than Screech and Acid Armor reversed.
2. **Icebound Fortitude is +2 Def and -1 Speed**; the plan table says only "raising Defense".
3. **Challenge hard-fails in singles**: `EFFECT_FOLLOW_ME` fails when `B_UPDATED_MOVE_DATA >= GEN_8 && !BATTLE_TYPE_DOUBLE` (`battle_move_resolution.c:~1268`, config is `GEN_LATEST`). The plan notes only "doubles value". In singles the TM does nothing.
4. **Multi-hit counts are hidden by the Pow column**: Summon Gargoyle `strikeCount 3` (35 x 3 = 105 BP at 5 PP, 100% acc), Arcane Missiles `strikeCount 2` (50 total), Blackout Kick 2, Rampage 4, Army of the Dead 10. The plan flags only Army. Gargoyle is the outlier.
5. **Swiftmend needs Rejuvenation on the target** (`BS_TrySwiftmend`), and 5 of its 12 assigned species (Amoonguss, Arboliva, Bayleef, Bellossom, Sceptile) do **not** get Rejuvenation, so for them it is a dead move unless used on an ally with Rejuvenation.
6. **Paladin Judgement bonus looks off by one**: `battle_util.c:6559` doubles Judgement when `paladinSeal == 2` (Seal of Command) and the target is asleep. Sleep is Seal of Justice (3). Decided 2026-12-05: intended, stays on Command (each seal keeps its own Judgement payoff).
7. **Economy claim is wrong**: the plan says "about 10 slivers per playthrough: 8 gym leaders plus Aqua/Magma bosses". `src/data/gjt_possessed_trainers.h` has **57** possessed trainers (grunts, Archie x3, gym leaders, team members, E4, Champion), and `gjt_birch_azerite.inc` prices Spec Stone 5, class 10, "TM tiers 2/5/8 to follow". Roughly 57 slivers means 15 to 25 TMs per run is affordable, so the economy supports a much larger TM catalogue than 14.

### 1d. Effect spot-checks (30 moves, name / type / category / power / effect vs source)

Scourge Strike (Ghost phys 40, 50% poison, +1 Runic Power via `stockpileCounter`): OK. Marrowrend (Ground phys 60, 70% +1 Def self): OK. Death Strike (Dark 70, costs 2 stockpile, 50% drain): OK. Icebound Fort. (see 1c.2). AMS (Ghost status, Safeguard + 1 SpD): OK. Blood Boil: OK (see 1b). Howling Blast (Ice spec 50/95, 50% freeze-or-frostbite, hits both): OK. Obliterate (Ice phys 90/85): OK. Remorseless Winter (Ice spec 45/85, 5 PP, 10% freeze + 10% flinch, hits all): OK. Consumption: OK (name clash). Ice Lance (Ice spec 40, double vs status arg, 50% freeze): OK. Blast Wave (Fire spec 55/95, 100% -1 Speed, both foes): OK. Pyroblast (`EFFECT_SOLAR_BEAM`, 120): OK, note rain/sand/hail halving. Phoenix Flames (Dragon spec 50, 50% self crit-up): OK. Frost Nova: see 1b. Arcane Blast (`EFFECT_FURY_CUTTER`, 20/95): OK. Polymorph (`EFFECT_SUBSTITUTE_AND_SLEEP`): OK. Arcane Orb (Psychic 95/100, both foes): OK. Sunder Armor: see 1c.1. Battle Shout (+1 Atk user and ally): OK. Challenge: see 1c.3. Lightning Bolt (55, 10% para): OK. Flame Shock (15 BP, 100% burn): OK. Stormstrike (65, 50% -1 SpD): OK. Healing Wave (40% heal, `BS_TryHealPulse`): OK. Earth Shock (60, 100% -1 SpA): OK. Moonfire: see 1b. Tiger Palm (Fairy phys 35, 30% para): OK. Keg Smash / Breath of Fire (liquor volatile, `MoveEndWarriorVictory`): OK, class-agnostic. Spell Reflect / Ring of Peace / Disengage (`EFFECT_PROTECT` with custom `protectMethod`): OK, priority 4, class-agnostic. Concussive Shot (-2 Speed, Bug status, 100% acc): OK.

---

## 2. EXCLUSIONS

### 2a. What counts as "class-only" in the code

I searched every class check in the battle code. **Only two species gates exist**: `IsDruidSpecies` / `NormalizeClassSpecies` (used by Druid forms, Celestial Alignment, rage for Bear Form) and `IsWarriorSpecies` (rage). Everything else is keyed on volatiles, side timers or abilities:

| Mechanic | State it uses | Class gate? |
|---|---|---|
| Runic Power | `volatiles.stockpileCounter` (shared with Stockpile/Spit Up/Swallow), set by `MOVE_EFFECT_RUNICPOWER` with no species check (`battle_set_effect.c:1045`) | No |
| Rage | `volatiles.warriorRage`; `GainWarriorRage` returns early unless `BattlerUsesRage` (Warrior species, or Druid in Bear Form) (`battle_util.c:11480-11521`) | **Yes**: non-Warriors never have rage, so rage-cost moves hit `BattleScript_ButItFailed` in `CancelerMoveFailure` |
| Druid form gate | `GetMoveDruidFormRequirement` (Cat for Shred/Rake/Ferocious Bite, Bear for Maul/Mangle/Ironfur/Thrash/Frenzied Regen), compared with `volatiles.druidForm` (`battle_move_resolution.c:1196`) | Effectively yes (non-Druids always have form 0) |
| Druid shift | `BS_DruidShift` requires `IsDruidSpecies`; Tree needs Resto, Owlkin needs Boomy | Yes |
| Celestial Alignment | `NormalizeClassSpecies == SPECIES_DRUID_BOOMY` (`BS_CelestialAlignment`) | Yes |
| Totems | `gSideTimers[side].*Timer`, set by `BS_TryPlantTotem` | **No** |
| Paladin seals | `volatiles.paladinSeal`, set by `BS_PaladinSeal` | **No** |
| Stagger (Purifying/Celestial Brew) | `staggerLevel` is only built when the *defender's ability* is `ABILITY_STAGGER` (`MoveEndWarriorVictory`); Brews fail at level 0 | Yes (ability-gated) |
| Mongoose Bite | `volatiles.hunterMissed`, set after any non-status attack | No |
| Whirling Dragon Punch | `monkRskUsed` and `monkBkUsed` volatiles | No (but needs two other moves) |
| Kill Command | needs a living ally target (`BS_KillCommand`), no pet check | No (doubles only) |
| Tame Beast | global `VAR_HUNTER_PET_PID_*`, player side vs wild only | Not class-gated, but a one-pet story gimmick |

### 2b. The 40 exclusions, re-sorted

**Truly class-only (9): keep excluded.** Bear Form, Cat Form, Tree Form, Owlkin Form, Celestial Alignment, Purifying Brew, Celestial Brew, Tame Beast. Plus Unshift (it is plain `PROTECT_NORMAL` priority 4 for a non-Druid, i.e. a 5 PP Protect clone, so redundant with TM17 Protect).

**Promote now, no code change (18):**

| Move | Why it works for any mon |
|---|---|
| Scourge Strike | 40 BP Ghost phys, 25 PP, 50% poison, +1 `stockpileCounter` (harmless). **Caution**: stacks the counter without Stockpile's Def boosts, so Spit Up (`100 x counter` BP, `battle_util.c:6296`) becomes 300 BP after three hits and Swallow heals fully. Do not give it to Spit Up/Swallow learners (Swalot, Gulpin, Seviper...) or accept the combo. |
| Death Strike (`MOVE_DEATH_STRIKE`), Frost Strike, Death Coil | Plain volatile cost on `stockpileCounter`. Usable by anyone who has Scourge Strike or Stockpile. Promote only as a bundle with Scourge Strike, and only to species that get Scourge Strike. |
| Stoneskin, Searing, Windfury, Healing Stream, Grounding, Earthbind, Magma Totem (7) | `BS_TryPlantTotem` has no species check; timers are per-side; end-turn code in `battle_end_turn.c:1323`. 5 PP status moves, ordinary side-condition behaviour. |
| Seal of Light, Seal of Command, Seal of Justice, Judgement (4) | `BS_PaladinSeal` only sets a volatile; Judgement works with no seal (plain 75 BP always-hit Fairy). Command Strike (1 PP) stays a hidden follow-up, never a TM. Fix the likely off-by-one in 1c.6 first. |
| Kill Command | Class-agnostic but ally-only; useful in doubles only. |
| Mongoose Bite | Armed by any non-status attack that missed. Niche, give to few species (suggest 10 to 15 low-accuracy users). |
| Whirling Dragon Punch | Works for anyone who has used Rising Sun Kick and Blackout Kick. Needs a 3-move kit; only add after Rising Sun Kick is a TM. |

**Promote with a small code change (12 moves; 9 recommended, Execute, Frenzied Regen and Rend not):** the failures are caused only by `GetMoveRageCost` / `GetMoveDruidFormRequirement` being applied to everybody. Change `CancelerMoveFailure` and the cost spend (`battle_move_resolution.c:1192`, `:4593`) to apply the rage cost only when `BattlerUsesRage(attacker)`, and apply the form requirement only when `IsDruidSpecies(attacker)`. After that:

- **Mortal Strike** (60 BP Fighting, 100% heal-block via `MOVE_EFFECT_PSYCHIC_NOISE`): strong, promote. 
- **Rampage** (4 x 20 Normal, +crit), **Mangle** (45 Rock), **Thrash** (50 Grass spread, 35% poison), **Shred** (40 Normal, first-turn crit), **Rake** (35 Grass, 100% poison): promote.
- **Rend** (20 BP, 100% poison): legal but weak; skip.
- **Ferocious Bite** (needs combo points from Shred/Rake): promote only as a bundle with Shred/Rake.
- **Maul, Ironfur, Frenzied Regen, Execute**: without rage they are a plain 70 BP Rock hit, a +2 Def move, a 60% heal and a 15-BP-per-rage move that does nothing. Maul and Ironfur are fine; Frenzied Regen (60% heal, 5 PP) is too strong as a free TM; Execute is meaningless. Keep Execute and Frenzied Regen out.

Count check: 9 + 18 + 12 + 1 hidden (Command Strike) = 40.

### 2c. The 18 reserve moves

None are class-gated. All are plain mechanics. The plan's reasons for holding several are mechanically wrong:

| Reserve move | Reality |
|---|---|
| Charge | Plan: "builds rage, low value". In code it is a first-turn-only priority +1, 40 BP, 100% -1 Speed on the foe; `GainWarriorRage` is a no-op for non-Warriors. It is a solid Fake-Out-like hit. **Promote.** |
| Sweeping Strikes | Plan: "needs engine review". Reviewed: `volatiles.sweepingStrikes` plus `GetBattlerMoveTargetType` (`battle_util.c:9654`) is generic. Works; only meaningful in doubles. **Promote as doubles-only.** |
| Dancing Rune Weapon | Plain +1 Atk +1 evasion, 2 PP. Promote if you want, low value. |
| Ice Block | Plain `EFFECT_ICE_BLOCK` (protect + heal). 1 PP. Second tier. |
| Dark Transformation, Arcane Intellect | `TARGET_ALLY`: fail in singles. Doubles-only tier or leave out. |
| Command Shout, Colossus, Bloodlust, Tranquility, Life Cocoon, Blessings x4, Avenging Wrath, Freezing Trap | All 1 PP plain moves. A balance call, not a mechanics problem. Reasonable second-tier Azerite rewards (price 8). |
| Rising Sun Kick (2 PP), Sniper Shot (160 BP two-turn) | Plain. Hold for balance only. |

### 2d. Which of the 62 "plausible" depend on class state?

**None depend on class-only mechanics.** Hard demotions: 0. Soft demotions / restrictions:

- **Challenge**: fails in singles. Move to a doubles-only tier or drop.
- **Swiftmend**: only assign to species that also get Rejuvenation (5 of 12 currently do not).
- **Blackout Kick**: the Rising Sun Kick PP refund only matters if the user has RSK; it is otherwise a plain 2 x 25 move. Fine.
- **Breath of Fire / Keg Smash**: the soak combo needs both; each is standalone-valid. Fine.
- **Sunder Armor (-3 Def) and Frost Nova (100% frostbite, single target)**: balance review before shipping.

---

## 3. SPECIES COVERAGE

Method: re-extracted every species from `wild_encounters.json` (`land`, `water`, `rock_smash`, `fishing`; Hoenn maps only, excluding Kanto/Sevii/FRLG/Battle Pyramid), plus `givemon`/`giveegg`/`setwildbattle`/`seteventmon`, `src/data/trade.h`, roamer setup, then closed over evolutions and pre-evolutions. My set: 574 species ids / ~559 teachable keys. The plan has 566 / 560. The two sets are nearly identical, so the wild-table extraction is **sound** (fishing, rock smash and surf tables are all included; Gen 3 has no headbutt or honey-tree mechanic in this repo).

### 3a. Omissions (real)

| Species | Source | Note |
|---|---|---|
| **Meganium** | Bayleef Lv 32 | Plan has Chikorita and Bayleef but not Meganium; a plain closure bug. Meganium gets nothing. |
| **Meowth, Persian** (+ Alolan/Galarian forms if enabled) | NPC trade (`src/data/trade.h`: Skitty for Meowth) | Not in any wild table. Same for Seedot/Plusle/Horsea (already covered by wild tables). |
| **Latias or Latios** (one, player's choice) | Roamer via `players_house.inc` TV scene (`InitRoamer`) | Post-game; plan excludes only Southern Island. |
| **Shedinja** | Nincada split evolution (`EVO_SPLIT_FROM_EVO`) | Needs a spare slot and a Poke Ball; available. |
| **Yanmega** | Yanma conditional level (knows Ancient Power) | Check whether Ancient Power is reachable for Yanma. |

### 3b. Wrongly included: unobtainable evolution items

The plan states "Evolution stones are assumed obtainable". I grepped each evolution item in `data/` (maps, scripts, shops, hidden items). **18 items appear nowhere**, which removes 21 species ids (19 teachable keys) that are not in any wild table:

- Missing items: Dusk Stone, Ice Stone, Black Augurite, Peat Block, Magmarizer, Protector, Reaper Cloth, Sachet, Auspicious Armor, Malicious Armor, Galarica Cuff, Galarica Wreath, Sweet/Syrupy/Tart Apple, Prism Scale, Razor Claw, Linking Cord.
- Species lost: Aegislash, Honchkrow, Mismagius, Chandelure, Cetitan, Ninetales Alola, Sandslash Alola, Darmanitan Galar, Armarouge, Ceruledge, Magmortar, Rhyperior, Dusknoir, Aromatisse, Ursaluna, Appletun/Flapple/Dipplin/Hydrapple, Slowbro Galar, Slowking Galar.

These keys appear in the plan's lists (for example Honchkrow in Polymorph/Summon Gargoyle/Raptor Strike, Magmortar in Blast Wave/Pyroblast/Lava Burst/Consecration, Armarouge in four lists, Ursaluna in Obliterate/Keg Smash). **Either add the items to a shop/Azerite menu or drop them.** Recommendation: keep them in the lists but mark them `(needs item X)` so the TM data does not change when items are added later.

### 3c. Other checks

- Wrongly included: none found among wild-table species. Pichu (egg gift, `gift_pichu.inc`) is a Mystery-Event script but Pikachu is wild, so breeding covers Pichu.
- Mew is in the plan's AMS list. `Mew` has `teachingType = ALL_TEACHABLES` (`gen_1_families.h:20999`), so `make_teachables.py` gives it **every** TM automatically; any Mew entries are wasted cap slots. Remove Mew from every list.
- 26 species are `TM_ILLITERATE`; with `P_TM_LITERACY = GEN_LATEST` the generator still uses `all_learnables.json` only, so they behave like everyone else.
- Kanto, Sevii, Navel Rock, Birth Island, Southern Island, Faraway Island: no warps and the tickets (`gift_*_ticket.inc`) are event-only. Exclusion confirmed. `ITEM_LINKING_CORD` placed nowhere: confirmed.

---

## 4. THEMATIC AUDIT

### 4a. Systemic problems

1. **Broken evolution lines.** 161 of 208 families have partial coverage. Examples: Charmander and Charizard get Phoenix Flames/Breath of Fire but Charmeleon gets nothing; Squirtle gets Icebound Fortitude and Avenger's Shield but Wartortle and Blastoise get nothing; Pikachu and Raichu get Lightning Bolt, Pichu and Raichu Alola do not; Quilava, Monferno, Infernape, Incineroar, Torracat, Crocalor, Chandelure, Oricorio get no Fire move at all. A player who evolves a mon loses or gains TM options in a way that feels like a bug.
2. **Starter lines starved.** Mudkip/Marshtomp/Swampert, Totodile/Croconaw/Feraligatr, Piplup/Prinplup/Empoleon, Treecko/Grovyle (Sceptile only), Chimchar/Monferno/Infernape, Quaxly, Sprigatito/Floragato/Meowscarada, Gible/Gabite/Garchomp have zero or one move. 28 multi-member families get nothing.
3. **Whole types starved.** After the plan, keys with zero new moves per type: Water 43 of 96 (44%), Normal 29 of 54, Ghost 15 of 34 (46%), Ground 23 of 52 (44%), Dragon 17 of 37, Rock 21 of 50, Grass 29 of 72 (40%), Bug 17 of 45. Fire has only 9 of 51 zero, Electric 2 of 30. Ice has 39 keys but each Ice move reaches only 12 to 15 of them; Water has 96 keys and only two Water moves in the whole catalogue (Healing Wave, Riptide).
4. **Truncation, not theme.** Pool 1,585 vs 898 chosen. Worst truncations (pool minus chosen): Blast Wave 54 to 12, Spell Reflect 52 to 14, Flame Shock 52 to 17, Arcane Missiles 59 to 15, Earth Shock 54 to 19, Ice Lance 39 to 15, Victory Rush 36 to 14. Which species survive the cut is effectively arbitrary: exactly 43 of the 62 moves sit at the 14-species cap.
5. **Name-matching.** "Shock" moves were handed to unrelated Electric mons: see 4c.

### 4b. Moves sampled (20)

Lightning Bolt, Flame Shock, Healing Wave, Earth Shock, Frost Shock, Moonfire, Wrath, Tiger Palm, Serpent Sting, Snake Trap, Arcane Missiles, Blast Wave, Ice Lance, Rejuvenation, Consumption, Polymorph, Steady Shot, Raptor Strike, Holy Strike, Challenge. For each species I also checked whether it already learns a thematically similar vanilla move in `all_learnables.json`.

### 4c. Clearly wrong or weak assignments

| Move | Species | Problem |
|---|---|---|
| Flame Shock | Pikachu, Vulpix Alola | No Fire move or type (Pikachu: "shock" name match; Alolan Vulpix is Ice) |
| Lightning Bolt | Tornadus (Incarnate: Flying only), Altaria | Tornadus knows no electric moves; Altaria none |
| Frost Shock | Jolteon, Raichu Alola, Geodude Alola | Electric "shock" match, none know any Ice move |
| Chain Lightning | Araquanid, Dewpider | Water bubble mons, not Electric |
| Healing Wave | Corsola Galar, Palafin, Politoed | Know no healing or Aqua Ring moves (only Rest) |
| Moonfire | Murkrow, Rowlet, Lycanroc Midnight, Rockruff | Weak moon link, no Fairy affinity |
| Tiger Palm | Luxio, Luxray, Shinx | Cat match only, no punch/palm moves |
| Raptor Strike | Cranidos, Rampardos | No bird/claw move; head-butters |
| Holy Strike | Ceruledge, Honedge, Doublade | Ghost swords for a holy move |
| Consumption | Pupitar | Bite link is thin |
| Polymorph | Croagunk, Tympole, Slowking, Slowking Galar, Gogoat | Frog/sheep jokes, fine, but they know no status-inflicting moves (acceptable, flavour) |
| Swiftmend | Amoonguss, Arboliva, Bayleef, Bellossom, Sceptile | Dead without Rejuvenation |
| Challenge | all 14 | Fails in singles |
| Spell Reflect, AMS, Marrowrend, Avenger's Shield | Corsola Galar | Fits Spell Reflect/AMS/Marrowrend; fine |

### 4d. Clear misses (species that obviously fit and were left out)

- **Fire moves** (Flame Shock, Breath of Fire, Blast Wave, Lava Burst, Immolation Trap, Pyroblast): Charmeleon, Quilava, Monferno, Infernape, Incineroar, Torracat, Crocalor, Fuecoco line, Flareon (Flame Shock), Slugma/Magcargo (Blast Wave), Magmar/Magby (Blast Wave), Combusken/Blaziken (Flame Shock), Ninetales, Talonflame, Chandelure, Salandit (Flame Shock).
- **Ice moves** (Ice Lance, Frost Shock, Frost Nova, Icebound Fortitude, Howling Blast): Snorunt line, Jynx, Lapras, Sealeo/Spheal, Piloswine/Swinub, Cubchoo/Beartic, Vanillite line, Cetoddle line, Weavile/Sneasel, Cloyster/Shellder; Frostbite-flavoured Howling Blast has no Mightyena (howling dog), Poochyena only.
- **Electric moves**: Pichu, Raichu Alola, Voltorb/Electrode (Lightning Bolt), Magnemite line, Chinchou/Lanturn, Jolteon, Joltik/Galvantula, Togedemaru, Luxio.
- **Grass moves** (Wrath, Rejuvenation, Wild Growth, Swiftmend, Starfire): Treecko/Grovyle, Bayleef/Meganium (missing entirely), Gloom/Vileplume, Oddish line (Rejuvenation), Lotad/Lombre, Seedot/Nuzleaf, Roselia, Cacnea/Cacturne, Shroomish, Sunflora.
- **Water healers** (Healing Wave, Riptide): the three Water starter lines, Squirtle line, Wailmer, Slowpoke, Tentacool, Goldeen/Seaking, Spheal.
- **Psychic casters** (Arcane Blast/Missiles/Polymorph): Abra (zero!), Meditite, Metagross, Mr. Mime Galar, Grumpig/Spoink, Girafarig, Jynx, Smoochum, Swoobat/Woobat, Inkay, Dottler/Orbeetle, Slowbro/Slowpoke.
- **Poison snakes/stingers** (Serpent Sting, Snake Trap, Blood Boil): **Seviper** (the snake) gets nothing; Nidoking/Nidoqueen/Nidorina/Nidorino/Nidoran M, Toxicroak, Koffing, Roselia/Roserade, Dustox, Venonat, Weepinbell, Zubat line.
- **Brawlers and bears** (Tiger Palm, Keg Smash, Victory Rush, Battle Shout): Meditite, Machop/Machoke, Scraggy, Throh (none for Tiger Palm), **Ursaring/Teddiursa/Ursaluna** (the bear; only Ursaluna has Keg Smash and Obliterate), Slakoth, Combusken/Blaziken/Infernape (Tiger Palm), Poliwhirl.
- **Birds** (Raptor Strike, Spinning Crane Kick): Staravia/Starly/Swellow, Doduo (Raptor Strike), Wingull/Pelipper, Fletchling, Talonflame, Rookidee line.
- **Fairies** (Moonfire, Holy Strike, Holy Shock): Clefable, Jigglypuff line, Azurill, Togepi/Togetic/Togekisser for Holy Strike, Mawile, Granbull, Mismagius, Aromatisse, Tinkatink.

### 4e. Consistency check against vanilla learnsets

For the 20 sampled moves most assigned species already learn several thematically similar vanilla moves (for example 15 of 17 Flame Shock and 12 of 14 Lightning Bolt species); the exceptions are the table in 4c. Conversely, the misses in 4d almost always know 2 to 8 analogs (e.g., Charmeleon knows Ember, Flamethrower, Fire Spin, Flame Burst, Fire Blast, Will-O-Wisp; Seviper knows Poison Fang, Toxic, Poison Jab, Sludge Bomb). The matching signal was good; the cap threw it away.

---

## 5. RECOMMENDATION

### 5a. Widened rule set

1. **Per move: 25 to 60 species** (hard cap 65; niche or 1 to 2 PP moves such as Mongoose Bite 10 to 15).
2. **Per species: 0 to 6 new moves** (hard cap 8; current plan has 4).
3. **Evolution-line closure**: if a move is on any stage of a line, give it to every stage that is catchable, unless the move is explicitly "fully-evolved only" (Pyroblast, Arcane Orb, Obliterate, Frost Nova keep that flag).
4. **Selection**: type affinity first, then 2 or more vanilla analog moves in `all_learnables.json`, then lore. Remove name-match-only species.
5. **Pair dependencies**: Swiftmend subset of Rejuvenation; Whirling Dragon Punch subset of (Rising Sun Kick and Blackout Kick); Death Strike/Frost Strike/Death Coil subset of Scourge Strike; Ferocious Bite subset of (Shred or Rake).
6. **Never list Mew** (auto-learns all TMs). Mark species that depend on unplaced evolution items.
7. **Coverage floor**: every catchable family should get at least one move unless it is a cocoon/baby/Ditto-type exception (67 keys remain empty after the 20-move addition below).
8. **ID budget**: the free item IDs hold only **50 new TMs** (TM51-TM100). Plan a first wave of 24 to 30 TMs and a second wave of up to 20; anything beyond 50 needs a renumbering or the tutor approach in 6d.

### 5b. Moves that should NOT be TMs

Bear Form, Cat Form, Tree Form, Owlkin Form, Celestial Alignment, Purifying Brew, Celestial Brew, Tame Beast, Command Strike (hidden follow-up), Unshift (redundant Protect), Execute (rage meter), Frenzied Regen (too strong free), Rend (weak), Dark Transformation and Arcane Intellect (ally-only dead in singles), Challenge (dead in singles unless the game is doubles-heavy; ship only if you tag it doubles-only), Kill Command and Sweeping Strikes (doubles only), Sniper Shot (keep as capstone). Fix or nerf before shipping: Moonfire (20 to 40 BP per design), Consumption (rename, e.g. "Consume"), Sunder Armor (-3 to -2), Frost Nova (target, 90% accuracy), Summon Gargoyle (3 hits at 5 PP is 105 BP; check).

### 5c. Concrete additions for the 20 moves that benefit most

All keys are teachable-learnset keys in `all_learnables.json` format and were validated against the catchable set; none duplicates an existing assignment. Totals fit the 25 to 60 range except Raptor Strike, Holy Strike, Keg Smash and Concussive Shot (26 to 31, which is fine for niche moves). Net effect: **+505 pairs (898 to 1,403), species with at least one move 361 to 493 of 560**. Water keys with no move drop from 42 to 13, Grass 29 to 5, Ground 23 to 0, Fire 9 to 0, Ice 10 to 1, Fairy 9 to 0, Poison 18 to 2, Psychic 12 to 2, Dark 15 to 3. Four species reach 7 moves (Armarouge, Camerupt, Exeggcute, Magcargo): drop one move each to stay at 6.

**Flame Shock** (`MOVE_FLAME_SHOCK`): 17 now, remove PIKACHU, VULPIX_ALOLA, add 36, total 51.
```
ARCANINE ARMAROUGE BLAZIKEN CAMERUPT CARKOL CERULEDGE CHANDELURE CHARIZARD CHARMELEON CHI_YU COALOSSAL COMBUSKEN CROCALOR FLAREON HOUNDOOM INCINEROAR INFERNAPE LITTEN MAGCARGO MAGMAR MAGMORTAR MAROWAK_ALOLA MONFERNO NINETALES ORICORIO QUILAVA SALANDIT SALAZZLE SKELEDIRGE SLUGMA TALONFLAME TORKOAL TORRACAT TYPHLOSION TYPHLOSION_HISUI VOLCARONA
```

**Lightning Bolt** (`MOVE_LIGHTNING_BOLT`): 14 now, remove TORNADUS, add 18, total 31.
```
BELLIBOLT CHINCHOU ELECTRODE GALVANTULA GEODUDE_ALOLA GRAVELER_ALOLA JOLTEON JOLTIK LANTURN LUXIO MAGNEMITE MAGNETON MAGNEZONE PICHU RAICHU_ALOLA TADBULB TOGEDEMARU VOLTORB
```

**Frost Shock** (`MOVE_FROST_SHOCK`): 14 now, remove JOLTEON, RAICHU_ALOLA, GEODUDE_ALOLA, add 28, total 39.
```
ARCTIBAX BAXCALIBUR CETITAN CETODDLE CLOYSTER CUBCHOO DARUMAKA_GALAR FRIGIBAX FROSMOTH GLALIE JYNX LAPRAS MAMOSWINE MR_MIME_GALAR MR_RIME NINETALES_ALOLA PILOSWINE SANDSLASH_ALOLA SEALEO SMOOCHUM SNEASEL SNORUNT SPHEAL SWINUB VANILLITE VULPIX_ALOLA WALREIN WEAVILE
```

**Ice Lance** (`MOVE_ICE_LANCE`): 15 now, remove none, add 19, total 34.
```
BEARTIC CETITAN CETODDLE CUBCHOO DARMANITAN_GALAR FRIGIBAX FROSLASS JYNX LAPRAS MR_MIME_GALAR MR_RIME REGICE SANDSHREW_ALOLA SEALEO SWINUB VANILLISH VANILLITE VULPIX_ALOLA WALREIN
```

**Wrath** (`MOVE_WRATH`): 12 now, remove none, add 48, total 60.
```
AMOONGUSS ARBOLIVA BAYLEEF BELLOSSOM BELLSPROUT BRELOOM CACNEA CACTURNE CHERRIM CHERUBI CHESPIN CHIKORITA COTTONEE CRADILY DARTRIX DECIDUEYE DOLLIV EXEGGCUTE EXEGGUTOR FLORAGATO FOONGUS GLOOM GOGOAT GROOKEY GROVYLE LEAFEON LILEEP LOMBRE LOTAD MEOWSCARADA NUZLEAF ODDISH QUILLADIN ROSELIA ROSERADE SEEDOT SHROOMISH SKIDDO SMOLIV SPRIGATITO SUNFLORA THWACKEY TOEDSCOOL TOEDSCRUEL TREECKO VILEPLUME WEEPINBELL WHIMSICOTT
```

**Moonfire** (`MOVE_MOONFIRE`): 18 now, remove none, add 25, total 43.
```
AROMATISSE AZURILL CLEFABLE COTTONEE EEVEE GARDEVOIR GRANBULL IGGLYBUFF JIGGLYPUFF KIRLIA KLEFKI MAWILE MIGHTYENA MISMAGIUS NIDORAN_F RALTS SPRITZEE TINKATINK TINKATON TINKATUFF TOGEKISS TOGEPI TOGETIC WIGGLYTUFF WHIMSICOTT
```

**Healing Wave** (`MOVE_HEALING_WAVE`): 22 now, remove none, add 26, total 48.
```
BLASTOISE WARTORTLE SQUIRTLE PIPLUP PRINPLUP EMPOLEON MUDKIP MARSHTOMP SWAMPERT TOTODILE CROCONAW FERALIGATR BRIONNE PRIMARINA SLOWPOKE SPHEAL WAILMER GOLDEEN SEAKING TENTACOOL TENTACRUEL QUAGSIRE WOOPER PELIPPER MANTYKE KYOGRE
```

**Earth Shock** (`MOVE_EARTH_SHOCK`): 19 now, remove none, add 35, total 54.
```
CAMERUPT CLODSIRE CUBONE DRILBUR EXCADRILL GABITE GARCHOMP GEODUDE GIBLE GRAVELER KROKOROK KROOKODILE LARVITAR MAMOSWINE MARSHTOMP MUDKIP MUDBRAY NIDOKING NIDOQUEEN NUMEL PHANPY PILOSWINE PUPITAR QUAGSIRE RHYHORN SANDILE SANDSHREW SANDSLASH SWAMPERT SWINUB TOEDSCOOL TOEDSCRUEL URSALUNA WOOPER WOOPER_PALDEA
```

**Serpent Sting** (`MOVE_SERPENT_STING`): 20 now, remove none, add 24, total 44.
```
SEVIPER NIDOKING NIDOQUEEN NIDORAN_M NIDORINA NIDORINO QWILFISH QWILFISH_HISUI OVERQWIL TOXICROAK ROSELIA ROSERADE VENOMOTH VENONAT WEEPINBELL DUSTOX BEEDRILL KAKUNA WEEDLE CLODSIRE ZUBAT GOLBAT CROBAT SWALOT
```

**Tiger Palm** (`MOVE_TIGER_PALM`): 16 now, remove none, add 20, total 36.
```
BLAZIKEN COMBUSKEN INFERNAPE MONFERNO MEDITITE MACHOP MACHOKE HARIYAMA MAKUHITA SCRAFTY SCRAGGY THROH TORRACAT INCINEROAR MEOWSCARADA SNEASLER SNEASEL_HISUI CROAGUNK TOXICROAK GALLADE
```

**Arcane Missiles** (`MOVE_ARCANE_MISSILES`): 15 now, remove none, add 30, total 45.
```
ABRA GRUMPIG SPOINK GIRAFARIG BALTOY CLAYDOL METAGROSS INKAY SWOOBAT WOOBAT EXEGGUTOR GALLADE GARDEVOIR KADABRA MEDITITE MIME_JR MR_MIME MR_MIME_GALAR JYNX SMOOCHUM SLOWPOKE SLOWBRO SLOWKING SOLROCK LUNATONE ORBEETLE DOTTLER ESPEON JIRACHI BRONZONG
```

**Arcane Blast** (`MOVE_ARCANE_BLAST`): 14 now, remove none, add 32, total 46.
```
ABRA MEDITITE MIME_JR MR_MIME_GALAR RALTS GRUMPIG SPOINK GIRAFARIG JYNX SMOOCHUM SLOWBRO SLOWPOKE BALTOY CLAYDOL METAGROSS SOLOSIS DUOSION INKAY WOOBAT SWOOBAT DOTTLER ORBEETLE EXEGGCUTE EXEGGUTOR MEW JIRACHI ARMAROUGE LUNATONE SOLROCK WYRDEER BRONZONG METANG
```

**Rejuvenation** (`MOVE_REJUVENATION`): 18 now, remove none, add 36, total 54.
```
AMOONGUSS ARBOLIVA BAYLEEF BELLOSSOM BELLSPROUT CHERRIM CHERUBI CRADILY DARTRIX DOLLIV EXEGGCUTE EXEGGUTOR FERROSEED FLORAGATO GLOOM GOGOAT GROVYLE LILEEP LOMBRE LOTAD LUDICOLO NUZLEAF ODDISH ROSELIA SCEPTILE SEEDOT SHIFTRY SKIDDO SMOLIV SPRIGATITO TOEDSCOOL TOEDSCRUEL TREECKO VICTREEBEL VILEPLUME WEEPINBELL
```

**Breath of Fire** (`MOVE_BREATH_OF_FIRE`): 18 now, remove none, add 39, total 57.
```
CHARMELEON CHIMCHAR MONFERNO INFERNAPE CYNDAQUIL QUILAVA LITTEN TORRACAT INCINEROAR COMBUSKEN BLAZIKEN CAMERUPT FLAREON NINETALES VULPIX TALONFLAME FLETCHINDER MAGCARGO COALOSSAL TORKOAL SALANDIT SALAZZLE CROCALOR FUECOCO BAGON SHELGON VIBRAVA GIBLE GABITE GARCHOMP DEINO ZWEILOUS HYDREIGON GOOMY SLIGGOO KINGDRA RAYQUAZA ALTARIA FLYGON
```

**Raptor Strike** (`MOVE_RAPTOR_STRIKE`): 14 now, remove none, add 12, total 26.
```
DODUO STARLY STARAVIA SWELLOW WINGULL PELIPPER FLETCHLING TALONFLAME ROOKIDEE CORVISQUIRE DARTRIX CHATOT
```

**Holy Strike** (`MOVE_HOLY_STRIKE`): 14 now, remove none, add 12, total 26.
```
TINKATINK TOGEPI TOGETIC TOGEKISS SYLVEON CLEFABLE AZUMARILL AEGISLASH ARMAROUGE CHESNAUGHT MARILL COMFEY
```

**Blast Wave** (`MOVE_BLAST_WAVE`): 12 now, remove none, add 18, total 30.
```
MAGMAR MAGBY SLUGMA MAGCARGO NUMEL CHARMANDER CHARMELEON QUILAVA CYNDAQUIL CARKOL KOFFING FORRETRESS PINECO GEODUDE GRAVELER ROLYCOLY EXEGGCUTE WEEZING_GALAR
```

**Sunder Armor** (`MOVE_SUNDER_ARMOR`): 14 now, remove none, add 22, total 36.
```
CORPHISH KRABBY KINGLER KLAWF CRUSTLE DWEBBLE SNEASEL SNEASEL_HISUI SEVIPER ZANGOOSE SANDSHREW SANDSLASH SANDSHREW_ALOLA GIBLE GABITE GARCHOMP LYCANROC_MIDDAY LYCANROC_MIDNIGHT TYRANITAR AGGRON NINCADA NINJASK
```

**Concussive Shot** (`MOVE_CONCUSSIVE_SHOT`): 18 now, remove none, add 13, total 31.
```
PINECO FORRETRESS SHELLDER CLOYSTER HORSEA SEADRA KINGDRA FROAKIE FROGADIER GRENINJA GOLDEEN SEAKING SURSKIT
```

**Keg Smash** (`MOVE_KEG_SMASH`): 14 now, remove none, add 12, total 26.
```
SLAKOTH TEDDIURSA URSARING MACHOP MACHOKE THROH SCRAGGY SCRAFTY POLIWHIRL GRUMPIG GULPIN SWALOT
```


Still empty after these 20 moves (67 keys, mostly cocoons, babies, Ditto, Smeargle, Unown, Castform and Ghost/Normal/Rock/Dragon stragglers): Aipom, Ambipom, Aron, Audino, Banette, Beautifly, Bibarel, Blipbug, Boldore, Bonsly, Bramble line, Carracosta, Cascoon, Castform, Caterpie, Combee, Cyclizar, Dipplin, Ditto, Dondozo, Dragapult line, Drifblim/Drifloon, Duskull, Falinks, Finizen, Gholdengo/Gimmighoul, Goodra Hisui, Haunter, Hydrapple, Kecleon, Linoone, Magikarp, Maushold, Metapod, Nacli line, Nosepass/Probopass, Poliwag, Psyduck/Golduck, Quaxly line, Raticate/Rattata Alola, Registeel, Relicanth, Roggenrola, Sentret, Silcoon, Slowbro Galar, Smeargle, Snom, Stantler, Sudowoodo, Tandemaus, Tatsugiri, Unown, Wurmple, Zorua. These are the natural targets for the promoted moves in 2b: **Scourge Strike and Death Coil for the Ghost group (Haunter, Banette, Duskull, Drifloon/Drifblim, Dreepy line, Gimmighoul), Totems for Rock/Normal bruisers (Stoneskin: Boldore, Nosepass, Roggenrola, Aron; Searing/Magma for Fire fringes), Charge, Mortal Strike and Rampage for Normal brawlers (Aipom, Ambipom, Linoone, Stantler, Sentret, Maushold)**, and Seals for Fairy/Steel fringes.

---

## 6. IMPLEMENTATION NOTES

| Claim | Verdict | Evidence |
|---|---|---|
| `all_learnables.json` is the file to edit; keys are upper snake case; arrays sorted | **Correct** | `make_teachables.py:73-110` reads `all_learnables[species_upper]`; file is tracked (`git ls-files` confirms), 1,112 keys. |
| Missing keys for `DRUID`, `HUNTER`, `MONK`, `PALADIN`, `SHAMAN`, `WARRIOR` (only `DEATHKNIGHT`, `MAGE`) | **Correct, and it is already a build blocker, not a hypothetical** | Verified: only those two class keys exist. The generated header (`src/data/pokemon/teachable_learnsets.h`, Nov 21, gitignored) does contain `sWarriorTeachableLearnset`, `sShamanTeachableLearnset`, `sHunterTeachableLearnset`, `sPaladinTeachableLearnset`, `sMonkTeachableLearnset`, `sDruidTeachableLearnset` (lines 42429-42504), but the pipeline cannot have produced them, so they were **hand-edited into an ignored file**. Touching `all_learnables.json` makes the Makefile (`Makefile:553`) regenerate the header. Two failure modes: (a) with the stale `tools/learnset_helpers/build/all_teaching_types.json` (Nov 15, only `Deathknight` and `Mage`, 1,102 entries) the class sets vanish and `species_info.h` fails to compile with undeclared `sDruidTeachableLearnset` etc.; (b) after `make_teaching_types.py` refreshes (it reads `species_info.h`), `make_teachables.py` throws `KeyError: 'DRUID'`. A fresh clone hits (b) today. **Fix**: add the six keys to `all_learnables.json` (copy the arrays out of the current header) in the same commit, delete the stale `build/all_teaching_types.json` so it regenerates, and test in a scratch copy. |
| Generation pipeline (`P_LEARNSET_HELPER_TEACHABLE` TRUE, `make_teachables.py`, `P_TM_LITERACY GEN_LATEST`) | **Correct** | `include/config/pokemon.h:56`, `Makefile:539-554`. |
| `FOREACH_TM` lives in `include/constants/tms_hms.h`, 50 entries ending `F(OVERHEAT)`, last entry without backslash | **Correct** | Counted 50; `F(OVERHEAT)` is last with no backslash. |
| Items TM01-TM100 reserved (582-681), `ITEM_TM_<MOVE>` aliases generated from `FOREACH_TM` | **Correct** | `items.h:715-814`, `RECURSIVELY(R_ZIP(ENUM_TM, ...))`. `ITEM_HM01 = 682` follows immediately, so there is **no room past TM100** without renumbering every later item (save-breaking). |
| `[ITEM_TM51]`..`[ITEM_TM100]` placeholders with name "TMnn" and description "?????" | **Correct, with a trap** | `items.h:13087-13626`. TM01-TM50 are defined as `[ITEM_TM_FOCUS_PUNCH]` etc., not `[ITEM_TM01]`. When TM51 becomes `F(ICE_LANCE)` the alias `ITEM_TM_ICE_LANCE == ITEM_TM51`; **edit or rename the existing `[ITEM_TM51]` block in place, never add a second `[ITEM_TM_ICE_LANCE]` block** (duplicate designated initializer). Also `GetItemTMHMIndex` only recognises items present in `FOREACH_TM`; TM51-TM100 not in the list currently map to index 0. |
| `BAG_TMHM_COUNT` is 64; 50 TMs + 8 HMs use 58 slots | **Correct** | `include/constants/global.h:116`; 8 HMs in `FOREACH_HM`. A player who owns everything and gets 6 more fills the pocket. With 14 new TMs it needs 72 slots, with 50 new TMs it needs 108 slots. User says bag space is not a concern: raise to 112 (=108 rounded up, +48 slots = +192 B in SaveBlock1, which had **300 B free** as of 2026-11-19 per `memory-budget.md`). `MAX_POCKET_ITEMS` in `item_menu.c:61` follows automatically (EWRAM, roughly +1.5 KB estimated for the name and list buffers). Breaks old saves. Verify SaveBlock1 free space with a fresh measurement first; a newer build may have used the 300 B. |
| "Test NPC SUPPLIES (`gjt_test_warp.inc`) already hands out TM01-TM100, so new TMs show up there automatically" | **Wrong** | `GjtGiveAllTMs` (`src/gjt_spec_stone.c:199`) runs `AddBagItem` for ITEM_TM01..TM100 into a 64-slot pocket. Today it already hands out 50 working TMs plus 50 dead placeholder TMs and fills the pocket; the 8 HMs are not given. After the bag is enlarged it works; before, only the first 64 fit. |
| TM icon and palette follow the move type | **Correct** | `item_icon.c:165-180` (`gTypesInfo[GetMoveType(...)].paletteTMHM`). |
| "Azerite economy about 10 slivers" | **Wrong** | 57 possessed trainers (see 1c.7). |
| Birch turn-in via `dynmultipush` menu | **Correct** | `data/scripts/gjt_birch_azerite.inc` (untracked, uncommitted WIP) already has the menu with Spec Stone 5 and class 10 and a "TM tiers 2/5/8 to follow" note. Do not duplicate it; extend it. |

### 6d. Blockers and options

1. **Blocker A (already live)**: class keys missing from `all_learnables.json`; see above. Any edit to that file regenerates the header and breaks the build unless fixed in the same change.
2. **Blocker B**: the widened plan needs more than the 50 free TM IDs. Options: (i) cap at 50 (first wave 28 plus second wave 22); (ii) renumber items after TM100 (save-breaking, touches `items.h`, `items.h` enums, any map data using raw item ids); (iii) skip TM items and use the existing tutor system (`special_movesets.json` `extraTutors` and tutor scripts) so Azerite buys a permanent teach right per move, no bag slot and no item ids; the same `all_learnables.json` rows apply because tutor moves are filtered through the same list.
3. **Blocker C**: bag size, see table; resolve before shipping more than 6 TMs.
4. **Engine items** for 2b: rage and druid-form gating changes; Judgement off-by-one; Challenge singles decision.
5. **Unplaced evolution items** (3b): decide whether to sell them.

### 6e. Suggested first wave (28 TMs, replaces the plan's 14)

Ice Lance, Frost Shock, Blast Wave, Flame Shock, Lightning Bolt, Wrath, Earth Shock, Healing Wave, Rejuvenation, Serpent Sting, Moonfire (after power fix), Tiger Palm, Keg Smash, Holy Shock, Holy Strike, Arcane Blast, Arcane Missiles, Polymorph, Howling Blast, Marrowrend, Consumption (renamed), Breath of Fire, Raptor Strike, Chimaera Shot, Mortal Strike (after code change), Scourge Strike, Charge, Searing Totem. This keeps at least one move per class family and TM60-TM100 (22 IDs) for the second wave (totems, seals, Death Strike bundle, 1 PP capstones).
