# Azerite TM plan (final): TM51 to TM100

Status: final plan, generated 2026-12-02 on branch `gjt` from `azerite-tm-compat.md` and `azerite-tm-audit.md`. Nothing in `src/`, `include/` or `data/` was edited. Machine-readable species lists (expanded to every key, validated against `src/data/pokemon/all_learnables.json`) are in `/tmp/tm_plan.json`; regenerate with the scripts used for this plan if needed.

## Summary

- 50 TMs: 15 weak (2 slivers), 20 medium (5 slivers), 15 strong (8 slivers). Total cost to buy everything: 250 slivers.
- 544 of 545 obtainable teachable keys get at least one new TM (only Ditto gets none, on purpose). Max 6 new TMs on any key; distribution (moves: keys) 1: 22, 2: 92, 3: 166, 4: 138, 5: 113, 6: 13.
- Species per TM: min 28, max 59, 1899 key-move pairs in total.
- Prices fit the economy found by the audit (57 possessed trainers, about 57 slivers per run), so a full run buys roughly a third of the catalogue.

## Tier table

Display names come from `src/data/moves_info.h` (several are abbreviated for the 12-character limit). Type, power and PP read from the same file.

| TM | Move | Display name | Type | Pow | Tier | Price | Species | Reason |
|---|---|---|---|---|---|---|---|---|
| TM51 | `MOVE_CHIMAERA_SHOT` | Chimaera Shot | Bug | 40 | weak | 2 | 41 | 40 BP Bug special, may poison/para/sleep; versatile status chance. |
| TM52 | `MOVE_CONCUSSIVE_SHOT` | Concussive Shot | Bug | - | weak | 2 | 43 | 100% acc -2 Speed Bug status; cheap Speed control. |
| TM53 | `MOVE_PHOENIX_FLAMES` | Phoenix Flames | Dragon | 50 | weak | 2 | 40 | 50 BP Dragon special with crit-up chance; gives Dragon/Fire/Flying a flavour move. |
| TM54 | `MOVE_MOONFIRE` | Moonfire | Fairy | 20 | weak | 2 | 44 | Always burns but coded at 20 BP (design says 40); weak tier until fixed. |
| TM55 | `MOVE_TIGER_PALM` | Tiger Palm | Fairy | 35 | weak | 2 | 45 | 35 BP / 25 PP Fairy physical, 30% para; cheap martial move. |
| TM56 | `MOVE_BATTLE_SHOUT` | Battle Shout | Fighting | - | weak | 2 | 41 | +1 Atk to user and ally; cheap Fighting setup. |
| TM57 | `MOVE_BLACKOUT_KICK` | Blackout Kick | Fighting | 25 | weak | 2 | 40 | 2 hits x 25 Fighting; Substitute breaker, cheap. |
| TM58 | `MOVE_FLAME_SHOCK` | Flame Shock | Fire | 15 | weak | 2 | 51 | 15 BP Fire special that always burns; status-by-attack utility. |
| TM59 | `MOVE_AMS` | AMS | Ghost | - | weak | 2 | 41 | Safeguard plus +1 SpD; cheap anti-status utility for Ghost/Psychic/Fairy. |
| TM60 | `MOVE_WRATH` | Wrath | Grass | 45 | weak | 2 | 59 | 45 BP / 25 PP Grass special; the cheap Grass spam move. |
| TM61 | `MOVE_ICEBOUND_FORTITUDE` | Icebound Fort. | Ice | - | weak | 2 | 40 | Cheap +2 Def / -1 Spe tank utility for Ice and Steel bodies. |
| TM62 | `MOVE_ICE_LANCE` | Ice Lance | Ice | 40 | weak | 2 | 40 | 40 BP Ice special, 50% freeze, double vs frozen; cheap Ice filler. |
| TM63 | `MOVE_WAR_WHIRLWIND` | W. Whirlwind | Normal | 40 | weak | 2 | 41 | 40 BP Normal spread physical blade spin; cheap sweeper filler. |
| TM64 | `MOVE_SERPENT_STING` | Serpent Sting | Poison | - | weak | 2 | 49 | Never-miss poison status; cheap Poison utility for snakes and stingers. |
| TM65 | `MOVE_ARCANE_MISSILES` | Arcane Missiles | Psychic | 25 | weak | 2 | 57 | 2 hits, 25 PP, cheap reliable Psychic chip; broadest Psychic reach. |
| TM66 | `MOVE_DISENGAGE` | Disengage | Bug | - | medium | 5 | 36 | Protect against physical plus +1 Speed; Bug/Normal scout tool. |
| TM67 | `MOVE_STEADY_SHOT` | Steady Shot | Bug | 90 | medium | 5 | 34 | 90 BP two-turn Bug physical; Bug ranged option. |
| TM68 | `MOVE_CONSUMPTION` | Death Strike | Dark | 75 | medium | 5 | 35 | 75 BP spread Dark drain. Display name clashes with Death Strike (rename advised). |
| TM69 | `MOVE_LIGHTNING_BOLT` | Lightning Bolt | Electric | 55 | medium | 5 | 34 | 55 BP / 100% Electric with para chance; reliable Electric STAB. |
| TM70 | `MOVE_STORMSTRIKE` | Stormstrike | Electric | 65 | medium | 5 | 34 | 65 BP Electric physical, 50% -1 SpD; physical Electric option. |
| TM71 | `MOVE_HOLY_SHOCK` | Holy Shock | Fairy | 65 | medium | 5 | 34 | 65 BP Fairy special, high crit; heals ally in doubles. |
| TM72 | `MOVE_RING_OF_PEACE` | Ring of Peace | Fairy | - | medium | 5 | 36 | Protect variant with -1 Spe on physical attackers; Fairy stall tool. |
| TM73 | `MOVE_STARSURGE` | Starsurge | Fairy | 70 | medium | 5 | 36 | 70 BP Fairy special with +1 SpA chance on user; Fairy/Psychic special STAB. |
| TM74 | `MOVE_RAPTOR_STRIKE` | Raptor Strike | Fighting | 60 | medium | 5 | 35 | 60 BP Fighting physical, 20 PP; birds and melee mons. |
| TM75 | `MOVE_BLAST_WAVE` | Blast Wave | Fire | 55 | medium | 5 | 34 | 55 BP spread Fire, 100% -1 Spe on both foes; good Speed control. |
| TM76 | `MOVE_KEG_SMASH` | Keg Smash | Fire | 60 | medium | 5 | 35 | 60 BP Fire physical, -acc and soak; brawler flavour. |
| TM77 | `MOVE_REJUVENATION` | Rejuvenation | Grass | - | medium | 5 | 59 | 1/8 HoT for 3 turns, 10 PP; Grass sustain. |
| TM78 | `MOVE_STARFIRE` | Starfire | Grass | 80 | medium | 5 | 36 | 80 BP Grass special with -SpD chance; strong Grass nuke. |
| TM79 | `MOVE_WILD_GROWTH` | Wild Growth | Grass | - | medium | 5 | 37 | 25% heal to user and ally, 5 PP; Grass support. |
| TM80 | `MOVE_EARTH_SHOCK` | Earth Shock | Ground | 60 | medium | 5 | 59 | 60 BP Ground special with 100% -1 SpA; strong Ground STAB with a drop. |
| TM81 | `MOVE_MARROWREND` | Marrowrend | Ground | 60 | medium | 5 | 35 | 60 BP Ground hit with 70% self +1 Def; bone-themed fossil and Ground/Rock mons. |
| TM82 | `MOVE_FROST_SHOCK` | Frost Shock | Ice | 65 | medium | 5 | 39 | 65 BP Ice special with -1 Spe; second Ice special at medium power. |
| TM83 | `MOVE_SNAKE_TRAP` | Snake Trap | Poison | - | medium | 5 | 35 | Poison hazard on next switch-in, 5 PP; good for hazard setters. |
| TM84 | `MOVE_AVENGERS_SHIELD` | Avenger's Shield | Steel | 60 | medium | 5 | 36 | 60 BP spread Steel physical with -SpA on foes; tank offense. |
| TM85 | `MOVE_RIPTIDE` | Riptide | Water | - | medium | 5 | 34 | Heal now plus regen on ally/self, 10 PP; Water support without 40% burst. |
| TM86 | `MOVE_REPENTANCE` | Repentance | Fairy | - | strong | 8 | 29 | 80% accurate sleep status; fight-shaping. |
| TM87 | `MOVE_PYROBLAST` | Pyroblast | Fire | 120 | strong | 8 | 29 | 120 BP two-turn Fire special; Mage capstone, fully evolved only. |
| TM88 | `MOVE_SEARING_TOTEM` | Searing Totem | Fire | - | strong | 8 | 29 | 1/8 residual damage on foes for 4 turns; Fire pressure. |
| TM89 | `MOVE_WINDFURY_TOTEM` | Windfury Totem | Flying | - | strong | 8 | 28 | Allies' physical hits may repeat for 4 turns; Flying support. |
| TM90 | `MOVE_ARMY_OF_THE_DEAD` | Army of Dead | Ghost | 25 | strong | 8 | 28 | 10 hits x 25 BP at 90%, 5 PP; Ghost swarm signature that can wreck Substitutes. |
| TM91 | `MOVE_HOWLING_BLAST` | Howl Blst | Ice | 50 | strong | 8 | 30 | 50 BP spread with 50% frostbite; fight-shaping status chance, Ice and howling Dark mons. |
| TM92 | `MOVE_OBLITERATE` | Obliterate | Ice | 90 | strong | 8 | 28 | 90 BP / 85% Ice physical, high crit; "Unga Bunga" brute; fully evolved only. |
| TM93 | `MOVE_SUNDER_ARMOR` | Sunder Armor | Normal | - | strong | 8 | 43 | 100% accuracy -3 Defense; huge physical-team enabler (balance check: -2 suggested). |
| TM94 | `MOVE_SUMMON_GARGOYLE` | Summon Gargoyle | Poison | 35 | strong | 8 | 29 | 3 hits x 35 (105 BP) Poison special, 5 PP; Gargoyle signature nuke. |
| TM95 | `MOVE_ARCANE_ORB` | Arcane Orb | Psychic | 95 | strong | 8 | 28 | 95 BP / 100% spread Psychic, 10 PP; fully evolved only. |
| TM96 | `MOVE_POLYMORPH` | Polymorph | Psychic | - | strong | 8 | 28 | Substitute-and-sleep style status; fight-shaping, hence strong tier. |
| TM97 | `MOVE_STONESKIN_TOTEM` | Stoneskin Totem | Rock | - | strong | 8 | 28 | Team -25% physical damage for 4 turns; strong screen, Rock/Steel. |
| TM98 | `MOVE_SPELL_REFLECT` | Spell Reflect | Steel | - | strong | 8 | 29 | Priority +4 protect that reflects special hits, 3 PP; fight-shaping. |
| TM99 | `MOVE_HEALING_STREAM_TOTEM` | Heal Stream Totem | Water | - | strong | 8 | 30 | Team regains 1/16 HP per turn for 4 turns; Water support. |
| TM100 | `MOVE_HEALING_WAVE` | Healing Wave | Water | - | strong | 8 | 58 | 40% heal on user/ally via heal pulse, 10 PP; recovery for Water types, strong utility. |

## Per-tier notes

**Weak (2 slivers, 15 moves).** Utility, status and 25 to 55 BP filler: Icebound Fort., AMS, Ice Lance, Phoenix Flames, Arcane Missiles, Battle Shout, W. Whirlwind, Flame Shock, Moonfire, Wrath, Tiger Palm, Blackout Kick, Concussive Shot, Serpent Sting, Chimaera Shot. These get the widest species lists (about 40 to 59 keys) because they are cheap and rarely fight-defining. Moonfire is coded at 20 BP with an always-burn; it is weak until its power is raised to the design value of 40.

**Medium (5 slivers, 20 moves).** 55 to 90 BP attacks and good support: Marrowrend, Death Strike (Consumption), Blast Wave, Lightning Bolt, Stormstrike, Earth Shock, Frost Shock, Riptide, Starfire, Starsurge, Rejuvenation, Wild Growth, Keg Smash, Ring of Peace, Avenger's Shield, Holy Shock, Raptor Strike, Steady Shot, Snake Trap, Disengage. About 34 to 59 keys each.

**Strong (8 slivers, 15 moves).** 90+ BP or fight-shaping effects: Howl Blst, Obliterate, Army of Dead, Summon Gargoyle, Pyroblast, Polymorph, Arcane Orb, Sunder Armor, Spell Reflect, Healing Wave, Repentance, Stoneskin Totem, Windfury Totem, Searing Totem, Heal Stream Totem. Lists are 28 to 58 keys; Pyroblast, Obliterate and Arcane Orb are fully evolved only.

### Balance flags to resolve in code or data before shipping

- **Sunder Armor** lowers Defense by 3 stages at 100% accuracy (`.defense = 3`). Kept strong at 8 slivers; recommend -2.
- **Consumption** has the in-game name "Death Strike" (same as `MOVE_DEATH_STRIKE`, which is not a TM here). The TM item will read "Death Strike"; recommend renaming to "Consume" or similar.
- **Moonfire** is 20 BP in code, 40 in `classes.md`.
- **Summon Gargoyle** is 3 hits x 35 (105 BP) at 5 PP; kept strong.
- **Army of Dead** is 10 hits x 25 at 90% accuracy; check against Substitute and Focus Sash tests.
- **Stoneskin/Windfury/Searing/Heal Stream Totem** have no species gate (`BS_TryPlantTotem`); only the type-affinity lists limit them.
- Frost Nova (100% freeze/frostbite) is intentionally not shipped.

## Rules applied

- Pool = the 62 plausible moves plus the audit's 18 ship-now moves, minus anything gated by class state or form (see drops). Class species keys (DEATHKNIGHT, MAGE, WARRIOR, SHAMAN, DRUID, MONK, PALADIN, HUNTER) and Mew are never listed.
- Species per TM between 25 and 60 (actual 28 to 59). Per species 0 to 6 new TMs (actual maximum 6; 13 keys sit at 6, which is the cap).
- Evolution lines move together. Units are connected evolution families at teachable-key level, parsed from `src/data/pokemon/species_info/*.h`; every stage of a unit gets a move assigned to it. Exceptions: Pyroblast, Obliterate and Arcane Orb are fully evolved only (as the audit allows), and the Eevee, Wurmple and Tyrogue roots are split so that Eevee, each Eeveelution and each Wurmple branch are separate units (a flavour move for Flareon should not spill onto Vaporeon).
- Seeds: the first-pass per-species lists (compat section 4) plus the audit's concrete additions and removals (Pikachu and Vulpix Alola off Flame Shock, Tornadus off Lightning Bolt, Jolteon/Raichu Alola/Geodude Alola off Frost Shock). Remaining slots were filled by type affinity, then vanilla analog moves found in `all_learnables.json`, with a load of at most 5 moves per line during growth and 6 as a hard cap. Every line gets at least one move through a coverage-floor pass.
- Obtainability: the 560 catchable keys of Appendix A minus the 21 keys that depend on the 18 evolution items placed nowhere in `data/` (Aegislash, Honchkrow, Mismagius, Chandelure, Cetitan, Ninetales Alola, Sandslash Alola, Darmanitan Galar, Armarouge, Ceruledge, Magmortar, Rhyperior, Dusknoir, Aromatisse, Ursaluna, Appletun, Flapple, Dipplin, Hydrapple, Slowbro Galar, Slowking Galar), plus the audit's seven additions (Meganium, Meowth, Persian, Shedinja, Yanmega, Latias, Latios), minus Mew: 545 keys. Both Latias and Latios are listed because the roamer is the player's choice. Ditto is excluded from TM lists (it transforms).
- Tier targets: weak = utility/status/about 40 to 60 BP, medium = about 70 to 90 BP or good support, strong = 100+ BP or fight-shaping effect. Price 2/5/8 slivers.
- Display names come from `moves_info.h`; keys are validated against `all_learnables.json` upper-snake keys (for example `MR_MIME_GALAR`).

## Dropped candidates

| Candidate | Reason |
|---|---|
| Blood Boil | Data bug: in no learnset, and only Leech Seed with a custom message (fails on Grass); not chosen. |
| Frost Nova | 100% freeze/frostbite plus 100% -1 Speed at 100% accuracy; needs a nerf (target and accuracy mismatch with design too). Skipped. |
| Challenge | Hard-fails in singles (`EFFECT_FOLLOW_ME` gate). |
| Swiftmend | Fails unless the target has Rejuvenation; depends on another move's state. |
| Remorseless Wtr | 5 PP 45 BP spread; dropped to make room for variety (Ice already has five TMs). |
| Arcane Blast | Escalating 20 BP move; dropped for variety (Psychic has three TMs). |
| Arcane Shot, Jade Lightning, Chain Lightning, Lava Burst, Breath of Fire, Immolation Trap | Redundant with a chosen move of the same type and role; candidates for a second wave. |
| Victory Rush | Heal needs a KO trigger check outside class; dropped for budget. |
| Spinning Crane Kick, Holy Strike, Consecration | Fairy and Fire already crowded (Fairy has six TMs); held for second wave. |
| Scourge Strike, Death Strike, Frost Strike, Death Coil | Runic Power bundle uses the shared stockpile counter (Spit Up/Swallow exploit, each needs Scourge Strike); state-dependent. |
| Stoneskin kin: Grounding, Earthbind, Magma Totem | Ship-now but redundant with the four chosen totems; second wave. |
| Seal of Light, Seal of Command, Seal of Justice, Judgement | Seal state is a class-style volatile and Judgement has a likely off-by-one on the sleep bonus; fix first. |
| Kill Command | Ally-only; dead in singles. |
| Mongoose Bite | Needs a prior missed attack; conditional. |
| Whirling Dragon Punch | Needs Rising Sun Kick and Blackout Kick used first. |
| Bear/Cat/Tree/Owlkin Form, Celestial Alignment, Purifying/Celestial Brew, Tame Beast, Unshift | Depend on Druid/Brewmaster/pet class state; Unshift is a redundant Protect. |
| Shred, Rake, Ferocious Bite, Maul, Mangle, Ironfur, Thrash, Frenzied Regen, Rend, Execute, Mortal Strike, Rampage | Need rage or form gating code changes. |
| Reserve capstones (Ice Block, Bloodlust, Tranquility, Life Cocoon, Blessings, Avenging Wrath, Freezing Trap, Colossus, Command Shout, Sniper Shot, Sweeping Strikes, Charge, Dancing Rune Weapon, Dark Transformation, Arcane Intellect, Rising Sun Kick) | Outside the pool of 62 plus 18; 1 PP capstones or ally-only. Charge is the best second-wave candidate. |

Species keys dropped from seeds because they are not obtainable (counted per move): Icebound Fortitude (1), Ams (3), Obliterate (4), Summon Gargoyle (1), Ice Lance (4), Blast Wave (1), Pyroblast (2), Polymorph (2), Arcane Orb (2), Sunder Armor (1), War Whirlwind (3), Spell Reflect (1), Flame Shock (4), Healing Wave (1), Earth Shock (2), Frost Shock (4), Moonfire (3), Starsurge (1), Rejuvenation (2), Keg Smash (1), Avengers Shield (1), Holy Shock (1), Raptor Strike (1).

## Blockers and notes for implementation

- `all_learnables.json` has no DRUID/HUNTER/MONK/PALADIN/WARRIOR/SHAMAN class keys besides DEATHKNIGHT and MAGE; adding TMs regenerates the header and needs the class keys added in the same change (audit section 6).
- TM51-TM100 are exactly the 50 free item ids; `BAG_TMHM_COUNT` (64) must be raised to about 112 before a player can hold everything, and the test supply NPC will overflow the pocket until then.
- Edit the existing `[ITEM_TM51]` ... `[ITEM_TM100]` blocks in place, never add a second `[ITEM_TM_<MOVE>]` block.
