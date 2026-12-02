# Azerite sliver TM compatibility plan

Status: research draft for review (generated from the repo state on branch `gjt`, 2026-12-02). Nothing in `src/`, `include/` or `data/` was edited. Companion to [azerite-and-relearner.md](azerite-and-relearner.md).

## Summary

- Custom moves written for the WoW classes: **120** (ids 848-967, `include/constants/moves.h`).
- **62** are plausible as general TMs and have species assigned below. **18** are plausible but held in reserve (1 PP capstones, ally-only, or needing a balance look). **40** are excluded because they depend on class-only mechanics.
- Catchable species set: **566** species ids (560 distinct teachable-learnset keys, because forms share a set). 286 come from wild tables and gifts/statics, the rest from obtainable evolutions and pre-evolutions.
- Assignment result: **361** keys get at least one new move (max 4), 898 species-move pairs in total, every TM between 12 and 22 species. 199 keys get none on purpose.
- The 62 TMs do not fit the current TM space as-is: TM51-TM100 are free (50 slots) and the TM/HM bag pocket is 64 slots with 58 in use. See Implementation notes. A first wave of roughly 12 to 16 TMs is the realistic scope; the Azerite economy (about 10 slivers per playthrough: 8 gym leaders plus Aqua/Magma bosses) will only ever buy about that many anyway.

### Things worth fixing before shipping any of this

- **Moonfire** is coded at 20 power (`src/data/moves_info.h`); the design doc says 40 (`classes.md`, Druid decisions). Always-burns at 20 BP is weak as a TM.
- **Consumption** (Blood DK) has its in-game name set to "Death Strike", the same as the real Death Strike (`MOVE_DEATH_STRIKE`). A TM item would show the wrong name.
- **Blood Boil** is in no learnset block at all (the design says it is a Blood DK move). As a TM it would be its only source, which is fine, but the DK learnsets are missing it.
- **Frost Nova** is a 100% freeze-or-frostbite status move at 100% accuracy with a free -1 Speed; as a TM on 12 Ice mons that is strong. Consider 90% accuracy or 5 PP.
- **Arcane Orb** is 95 BP, 100% accuracy, spread, 10 PP (stronger than Surf/Muddy Water). It is restricted here to 12 fully evolved Psychic mons.
- **Pyroblast** (120 BP, charge turn) and **Obliterate** (90 BP) are likewise restricted to a dozen fully evolved bruisers.
- The tracker is out of date for Arcane Blast: it uses `EFFECT_FURY_CUTTER` (escalating) at 20 BP.

## 1. All custom WoW moves

Type/Cat/Pow/Acc/PP are read from `src/data/moves_info.h` (0 acc = never misses / n.a.). "Owner" comes from the `gen_9.h` level-up class blocks; "(all)" means the base class block, i.e. every spec. TM column: **A** = assigned a species list, **R** = reserve, **X** = excluded (class mechanic).

| Id | Move | In-game name | Type | Cat | Pow/Acc/PP | Short effect | Owner | TM |
|---|---|---|---|---|---|---|---|---|
| 848 | `SCOURGE_STRIKE` | Scourge Strike | Ghost | Phys | 40/100/25 | Swings a deathly blade, generating runic power. | DK (all) | X |
| 849 | `MARROWREND` | Marrowrend | Ground | Phys | 60/100/10 | Rips bones from the target ... repurposing them. | DK Blood | A |
| 850 | `DEATH_STRIKE` | Death Strike | Dark | Phys | 70/100/15 | Cleaves into the target, draining their life force. | DK (all) | X |
| 851 | `ICEBOUND_FORTITUDE` | Icebound Fort. | Ice | Status | 0/0/15 | Hardens the body's surface to ice, raising Defense. | DK (all) | A |
| 852 | `AMS` | AMS | Ghost | Status | 0/0/15 | Raises Sp. Def and shields the party from status. | DK (all) | A |
| 853 | `BLOOD_BOIL` | Blood Boil | Dark | Spec | 35/100/15 | Boils the foe's blood, leaving it plagued. | DK Blood (designed, in no learnset yet) | A |
| 854 | `HOWLING_BLAST` | Howl Blst | Ice | Spec | 50/95/15 | A chilling attack that leaves enemies frostbitten | DK (all) | A |
| 855 | `OBLITERATE` | Obliterate | Ice | Phys | 90/85/15 | Unga Bunga go BRRR | DK Frost | A |
| 856 | `REMORSELESS_WINTER` | Remorseless Wtr | Ice | Spec | 45/85/5 | Engulfs everything in an intense icy storm. | DK Frost | A |
| 857 | `CONSUMPTION` | Death Strike | Dark | Phys | 75/100/15 | Cleaves through the targets, draining their life force. | DK Blood | A |
| 858 | `DANCING_RUNE_WEAPON` | Dncing Rne Wep | Dark | Status | 0/0/2 | Summons a rune weapon, raising attack and evasion. | DK Blood | R |
| 859 | `ARMY_OF_THE_DEAD` | Army of Dead | Ghost | Phys | 25/90/5 | Summons an army of undead to swarm the foe. | DK Unholy | A |
| 860 | `DARK_TRANSFORMATION` | Dark Transform | Dark | Status | -/0/40 | Enhances the ally to a monstrous form of themselves. | DK Unholy | R |
| 861 | `SUMMON_GARGOYLE` | Summon Gargoyle | Poison | Spec | 35/100/5 | Summons a Gargoyle to drop 3 poisonous bombs on the foe | DK Unholy | A |
| 862 | `FROST_STRIKE` | Frost Strike | Ice | Phys | 55/100/15 | Converts runic power to an Icy Strike | DK Frost | X |
| 863 | `ICE_LANCE` | Ice Lance | Ice | Spec | 40/100/10 | Can freeze the foe. Double damage if foe is frozen. | Mage Frost | A |
| 864 | `BLAST_WAVE` | Blast Wave | Fire | Spec | 55/95/15 | A powerful explosion that reduces the foe's speed. | Mage Fire | A |
| 865 | `PYROBLAST` | Pyroblast | Fire | Spec | 120/100/10 | A devastating fire attack that takes time to charge. | Mage Fire | A |
| 866 | `PHOENIX_FLAMES` | Phoenix Flames | Dragon | Spec | 50/100/15 | Sacred flames that may increase critical hits. | Mage Fire | A |
| 867 | `ARCANE_MISSILES` | Arcane Missiles | Psychic | Spec | 25/90/25 | Fires multiple magical missiles at the target. | Mage (all) | A |
| 868 | `ARCANE_INTELLECT` | Arcane Intellect | Psychic | Status | 0/0/1 | Enhances the mind to boost special attack. | Mage (all) | R |
| 869 | `FROST_NOVA` | Frost Nova | Ice | Status | 0/100/10 | A burst of freezing energy that affects all targets. | Mage Frost | A |
| 870 | `ICE_BLOCK` | Ice Block | Ice | Status | 0/0/1 | Creates a protective barrier and restores health. | Mage Frost | R |
| 871 | `ARCANE_BLAST` | Arcane Blast | Psychic | Spec | 20/95/15 | A powerful arcane attack that grows stronger. | Mage Arcane | A |
| 872 | `POLYMORPH` | Polymorph | Psychic | Status | 0/100/10 | Transforms the target into a harmless creature. | Mage Arcane | A |
| 873 | `ARCANE_ORB` | Arcane Orb | Psychic | Spec | 95/100/10 | A powerful orb of pure arcane energy. | Mage Arcane | A |
| 874 | `DEATH_COIL` | Death Coil | Ghost | Spec | 60/100/15 | Spends runic power to hurt a foe or heal a Ghost ally. | DK (all) | X |
| 875 | `SUNDER_ARMOR` | Sunder Armor | Normal | Status | 0/100/20 | Tears at the foe's armor, sharply lowering Defense. | Warrior (all) | A |
| 876 | `BATTLE_SHOUT` | Battle Shout | Fighting | Status | 0/0/20 | A rallying cry that raises the Attack of user and ally. | Warrior (all) | A |
| 877 | `COMMANDING_SHOUT` | Command Shout | Fighting | Status | 0/0/1 | A bellowing order that heals the user and ally by 40%. | Warrior Arms/Fury/Prot | R |
| 878 | `COLOSSUS` | Colossus | Steel | Status | 0/0/1 | Swells to enormous size, raising Def, Atk and Sp. Def. | Warrior Arms/Prot | R |
| 879 | `CHALLENGE` | Challenge | Fighting | Status | 0/0/20 | Draws attention to make foes attack only the user. | Warrior (all) | A |
| 880 | `WAR_WHIRLWIND` | W. Whirlwind | Normal | Phys | 40/100/15 | Spins with the blade out, hitting everything nearby. | Warrior (all) | A |
| 881 | `REND` | Rend | Normal | Phys | 20/100/20 | Rips a wound open that poisons the target. | Warrior (all) | X |
| 882 | `MORTAL_STRIKE` | Mortal Strike | Fighting | Phys | 60/100/10 | Costs 4 rage. A brutal blow that blocks the foe's healing. | Warrior Arms | X |
| 883 | `EXECUTE` | Execute | Fighting | Phys | 15/100/10 | Spends all rage. 15 power per point of rage spent. | Warrior Arms/Fury | X |
| 884 | `WARRIOR_CHARGE` | Charge | Fighting | Phys | 40/100/10 | First turn only. Priority, slows foe, builds 5 rage. | Warrior (all) | R |
| 885 | `VICTORY_RUSH` | Victory Rush | Fighting | Phys | 40/100/15 | Heals a quarter of max HP if it knocks the foe out. | Warrior (all) | A |
| 886 | `WARRIOR_RAMPAGE` | Rampage | Normal | Phys | 20/100/10 | Costs 5 rage. Four swift hits. Raises own crit rate. | Warrior Fury | X |
| 887 | `SPELL_REFLECT` | Spell Reflect | Steel | Status | 0/0/3 | Blocks special attacks and throws the damage back. | Warrior Prot | A |
| 888 | `SWEEPING_STRIKES` | Sweep. Strikes | Fighting | Status | 0/0/5 | For 4 turns, attacks hit every foe. | Warrior Arms/Fury | R |
| 889 | `LIGHTNING_BOLT` | Lightning Bolt | Electric | Spec | 55/100/15 | A bolt of lightning. May paralyze the target. | Shaman (all) | A |
| 890 | `FLAME_SHOCK` | Flame Shock | Fire | Spec | 15/100/20 | A searing shock that always burns the target. | Shaman (all) | A |
| 891 | `STORMSTRIKE` | Stormstrike | Electric | Phys | 65/100/15 | A charged blow. May lower the target's Sp. Def. | Shaman Enh | A |
| 892 | `HEALING_WAVE` | Healing Wave | Water | Status | 0/0/10 | Heals the user or an ally for 40% of max HP. | Shaman Resto | A |
| 893 | `EARTH_SHOCK` | Earth Shock | Ground | Spec | 60/100/15 | A jolt from the ground that lowers the target's Sp. Atk. | Shaman Ele/Enh/Resto | A |
| 894 | `FROST_SHOCK` | Frost Shock | Ice | Spec | 65/100/15 | A freezing jolt that lowers the target's Speed. | Shaman Ele/Enh/Resto | A |
| 895 | `BLOODLUST` | Bloodlust | Electric | Status | 0/0/1 | Sharply raises Atk and Sp. Atk of the user and allies. | Shaman Ele/Enh/Resto | R |
| 896 | `LAVA_BURST` | Lava Burst | Fire | Spec | 55/85/10 | Always a critical hit on a burned target. | Shaman Ele | A |
| 897 | `RIPTIDE` | Riptide | Water | Status | 0/0/10 | Heals a friendly target now, then a bit each turn. | Shaman Resto | A |
| 898 | `CHAIN_LIGHTNING` | Chain Lightning | Electric | Spec | 60/100/5 | Hits the target; the other foe takes half as much damage. | Shaman Ele | A |
| 899 | `STONESKIN_TOTEM` | Stoneskin Totem | Rock | Status | 0/0/5 | Cuts physical damage to the team by 25% (4 turns). | Shaman (all) | X |
| 900 | `SEARING_TOTEM` | Searing Totem | Fire | Status | 0/0/5 | Foes lose 1/8 HP each turn for 4 turns. | Shaman (all) | X |
| 901 | `WINDFURY_TOTEM` | Windfury Totem | Flying | Status | 0/0/5 | Allies' physical hits may repeat (4 turns). | Shaman Enh | X |
| 902 | `HEALING_STREAM_TOTEM` | Heal Stream Totem | Water | Status | 0/0/5 | Team heals 1/16 HP each turn for 4 turns. | Shaman Resto | X |
| 903 | `GROUNDING_TOTEM` | Grounding Totem | Ground | Status | 0/0/5 | Sets Light Screen and Mud Sport. | Shaman Ele/Enh/Resto | X |
| 904 | `EARTHBIND_TOTEM` | Earthbind Totem | Ground | Status | 0/0/5 | Slows all foes by one stage for 4 turns. | Shaman Ele/Enh/Resto | X |
| 905 | `MAGMA_TOTEM` | Magma Totem | Fire | Status | 0/0/5 | Lava Plume on foes each turn for 2 turns, from next turn. | Shaman Ele | X |
| 906 | `BEAR_FORM` | Bear Form | Grass | Status | 0/0/5 | Shift into a bear: raises Def and Sp. Def by one. | Druid (all) | X |
| 907 | `CAT_FORM` | Cat Form | Grass | Status | 0/0/5 | Shift into a cat: raises Atk and Speed by one. | Druid (all) | X |
| 908 | `TREE_FORM` | Tree Form | Grass | Status | 0/0/5 | Shift into a tree: Sp. Def up, heals are 25% stronger. | Druid Resto | X |
| 909 | `OWLKIN_FORM` | Owlkin Form | Grass | Status | 0/0/5 | Shift into an owlkin: raises Sp. Atk by one. | Druid Boomy | X |
| 910 | `UNSHIFT` | Unshift | Grass | Status | 0/0/5 | Evades attack and returns the user to its base form. | Druid (all, level 8 per design) | X |
| 911 | `SHRED` | Shred | Normal | Phys | 40/100/20 | Cat Form only. Crits on the first turn. +1 combo point. | Druid Feral | X |
| 912 | `RAKE` | Rake | Grass | Phys | 35/100/20 | Cat Form only. Always poisons. +1 combo point. | Druid Feral | X |
| 913 | `FEROCIOUS_BITE` | Ferocious Bite | Normal | Phys | 20/100/10 | Cat Form only. Spends all combo points: 20 power +20 each. | Druid Feral | X |
| 914 | `MAUL` | Maul | Rock | Phys | 70/100/15 | Bear Form only. Costs 3 rage. A crushing swipe. | Druid Guard | X |
| 915 | `MANGLE` | Mangle | Rock | Phys | 45/100/15 | Bear Form only. +2 rage. | Druid Guard | X |
| 916 | `IRONFUR` | Ironfur | Grass | Status | 0/0/15 | Bear Form only. Costs 4 rage. Sharply raises Defense. | Druid Guard | X |
| 917 | `THRASH_DRUID` | Thrash | Grass | Phys | 50/100/15 | Bear Form only. Hits all foes, +2 rage, may poison. | Druid Guard | X |
| 918 | `FRENZIED_REGEN` | Frenzied Regen | Grass | Status | 0/0/5 | Bear Form only. Costs 5 rage. Heals 60% of max HP. | Druid Guard | X |
| 919 | `MOONFIRE` | Moonfire | Fairy | Spec | 20/100/15 | Scorches with moonlight. Always burns. | Druid (all) | A |
| 920 | `WRATH` | Wrath | Grass | Spec | 45/100/25 | A bolt of nature's anger. | Druid (all) | A |
| 921 | `STARFIRE` | Starfire | Grass | Spec | 80/100/10 | A burning star. May lower Sp. Def. | Druid Boomy | A |
| 922 | `STARSURGE` | Starsurge | Fairy | Spec | 70/100/15 | A surge of starlight. May raise the user's Sp. Atk. | Druid Boomy | A |
| 923 | `CELESTIAL_ALIGNMENT` | Celest. Align | Fairy | Status | 0/0/1 | Boomy only. +2 Sp. Atk and +1 crit for 2 turns. | Druid Boomy | X |
| 924 | `REJUVENATION` | Rejuvenation | Grass | Status | 0/0/10 | Heals the user or an ally 1/8 HP for 3 turns. | Druid Resto | A |
| 925 | `SWIFTMEND` | Swiftmend | Grass | Status | 0/0/5 | Consumes Rejuvenation to heal 50% of max HP. | Druid Resto | A |
| 926 | `WILD_GROWTH` | Wild Growth | Grass | Status | 0/0/5 | Heals the user and its ally for 25% of max HP. | Druid Resto | A |
| 927 | `TRANQUILITY` | Tranquility | Grass | Status | 0/0/1 | Heals the whole team 35%. Raises user's Sp. Def. | Druid Resto | R |
| 928 | `TIGER_PALM` | Tiger Palm | Fairy | Phys | 35/100/25 | A quick palm strike. May paralyze. | Monk (all) | A |
| 929 | `RISING_SUN_KICK` | Rising Sun Kick | Fairy | Phys | 90/100/2 | A soaring heavy kick. Few uses; Blackout Kick helps. | Monk (all) | R |
| 930 | `BLACKOUT_KICK` | Blackout Kick | Fighting | Phys | 25/100/15 | Kicks twice. Each hit may refill Rising Sun Kick PP. | Monk (all) | A |
| 931 | `SPINNING_CRANE_KICK` | Spin. Crane Kick | Fairy | Phys | 60/100/10 | A whirling kick that hits everyone else on the field. | Monk (all) | A |
| 932 | `JADE_LIGHTNING` | Jade Lightning | Electric | Spec | 80/100/10 | Lightning laced with jade. May paralyze. | Monk MW | A |
| 933 | `WHIRLING_DRAGON_PUNCH` | Whirling Dragon | Fighting | Phys | 110/100/5 | Needs Rising Sun Kick and Blackout Kick used first. | Monk WW | X |
| 934 | `KEG_SMASH` | Keg Smash | Fire | Phys | 60/100/15 | Smashes a keg over the foe. Lowers accuracy; soaks it. | Monk BM | A |
| 935 | `BREATH_OF_FIRE` | Breath of Fire | Fire | Spec | 40/100/15 | Exhales flame. May burn, always if soaked in liquor. | Monk BM | A |
| 936 | `PURIFYING_BREW` | Purifying Brew | Fairy | Status | 0/0/10 | Clears all stagger and banks it for Celestial Brew. | Monk BM | X |
| 937 | `CELESTIAL_BREW` | Celestial Brew | Fairy | Status | 0/0/10 | Shields the user based on stagger purged. Lasts a fight. | Monk BM | X |
| 938 | `LIFE_COCOON` | Life Cocoon | Fairy | Status | 0/0/1 | Wraps a Pokémon in a cocoon: Substitute and Aqua Ring. | Monk MW | R |
| 939 | `RING_OF_PEACE` | Ring of Peace | Fairy | Status | 0/0/10 | Protects. Physical attackers lose 1 Speed. | Monk (all) | A |
| 940 | `AVENGERS_SHIELD` | Avenger's Shield | Steel | Phys | 60/100/10 | Hurls a shield at all foes. Lowers their Sp. Atk. | Paladin Prot | A |
| 941 | `BLESSING_OF_KINGS` | Bless. of Kings | Fairy | Status | 0/0/1 | Raises every stat of the target by one stage. | Paladin Prot | R |
| 942 | `HOLY_SHOCK` | Holy Shock | Fairy | Spec | 65/100/15 | Hurts a foe or heals an ally. High critical-hit rate. | Paladin Holy | A |
| 943 | `BLESSING_OF_WISDOM` | Bless. of Wisdom | Fairy | Status | 0/0/1 | Fully restores the target's moves' PP. | Paladin Holy | R |
| 944 | `BLESSING_OF_MIGHT` | Bless. of Might | Fairy | Status | 0/0/1 | Raises the target's Attack by two stages. | Paladin Ret | R |
| 945 | `AVENGING_WRATH` | Avenging Wrath | Fairy | Status | 0/0/1 | Wings of holy light: Atk, Sp. Atk and crit rate rise. | Paladin Ret | R |
| 946 | `CONSECRATION` | Consecration | Fire | Status | 0/0/10 | Scorches the foes’ ground for five turns. | Paladin (all) | A |
| 947 | `REPENTANCE` | Repentance | Fairy | Status | 0/80/10 | Forces the target to repent and fall asleep. | Paladin (all) | A |
| 948 | `HOLY_STRIKE` | Holy Strike | Fairy | Phys | 45/100/25 | A blow imbued with holy light. | Paladin (all) | A |
| 949 | `SEAL_OF_LIGHT` | Seal of Light | Fairy | Status | 0/0/10 | Attacks heal the user for 25% of the damage dealt. | Paladin (all) | X |
| 950 | `SEAL_OF_COMMAND` | Seal of Command | Fairy | Status | 0/0/10 | Physical hits may add a 25 power Fairy strike. | Paladin (all) | X |
| 951 | `SEAL_OF_JUSTICE` | Seal of Justice | Fairy | Status | 0/0/10 | Physical hits may put the target to sleep. | Paladin (all) | X |
| 952 | `JUDGEMENT_PALADIN` | Judgement | Fairy | Spec | 75/0/10 | Unleashes the active seal. Always hits for 75 Fairy. | Paladin (all) | X |
| 953 | `SEAL_COMMAND_STRIKE` | Command Strike | Fairy | Phys | 25/100/1 | A bonus strike from the Seal of Command. | Paladin (hidden follow-up of Seal of Command) | X |
| 954 | `CONCUSSIVE_SHOT` | Concussive Shot | Bug | Status | 0/100/15 | A stunning shot that harshly lowers the target's Speed. | Hunter (all) | A |
| 955 | `ARCANE_SHOT` | Arcane Shot | Psychic | Phys | 50/100/20 | A shot of arcane energy. Does not make contact. | Hunter (all) | A |
| 956 | `SERPENT_STING` | Serpent Sting | Poison | Status | 0/0/15 | A venomous sting that never misses. | Hunter (all) | A |
| 957 | `RAPTOR_STRIKE` | Raptor Strike | Fighting | Phys | 60/100/20 | A swift melee strike. | Hunter (all) | A |
| 958 | `STEADY_SHOT` | Steady Shot | Bug | Phys | 90/100/10 | Takes aim on turn one, then fires a heavy shot. | Hunter (all) | A |
| 959 | `IMMOLATION_TRAP` | Immolation Trap | Fire | Status | 0/0/10 | Lays a trap that burns the next foe to switch in. | Hunter (all) | A |
| 960 | `SNAKE_TRAP` | Snake Trap | Poison | Status | 0/0/5 | Lays a trap that bites and poisons the next foe in. | Hunter (all) | A |
| 961 | `FREEZING_TRAP` | Freezing Trap | Ice | Status | 0/0/1 | Lays a trap that freezes the next foe to switch in. | Hunter (all) | R |
| 962 | `DISENGAGE` | Disengage | Bug | Status | 0/0/10 | Evades physical attacks this turn and raises Speed. | Hunter (all) | A |
| 963 | `KILL_COMMAND` | Kill Command | Normal | Status | 0/0/10 | Sics the ally: +1 Attack and a Helping Hand boost. | Hunter BM | X |
| 964 | `SNIPER_SHOT` | Sniper Shot | Bug | Phys | 160/100/5 | Takes aim on turn one, then fires a huge shot. | Hunter MM | R |
| 965 | `MONGOOSE_BITE` | Mongoose Bite | Fighting | Phys | 110/0/10 | Only after your last attack missed. A sure, fierce bite. | Hunter Surv | X |
| 966 | `CHIMAERA_SHOT` | Chimaera Shot | Bug | Spec | 40/100/15 | A triple-headed shot. May poison, paralyze or sleep. | Hunter Surv | A |
| 967 | `TAME_BEAST` | Tame Beast | Normal | Status | 0/0/5 | Tames a wild Pokémon as the user's one and only pet. | Hunter BM | X |

### Excluded: class-only mechanics

| Move | Why excluded |
|---|---|
| Scourge Strike (`SCOURGE_STRIKE`) | Runic Power (DK resource): generates or spends it |
| Death Strike (`DEATH_STRIKE`) | Runic Power (DK resource): generates or spends it |
| Frost Strike (`FROST_STRIKE`) | Runic Power (DK resource): generates or spends it |
| Death Coil (`DEATH_COIL`) | Runic Power (DK resource): generates or spends it |
| Rend (`REND`) | Rage (Warrior / Bear Form resource) |
| Mortal Strike (`MORTAL_STRIKE`) | Rage (Warrior / Bear Form resource) |
| Execute (`EXECUTE`) | Rage (Warrior / Bear Form resource) |
| Rampage (`WARRIOR_RAMPAGE`) | Rage (Warrior / Bear Form resource) |
| Stoneskin Totem (`STONESKIN_TOTEM`) | Totem (SideTimer totem system) |
| Searing Totem (`SEARING_TOTEM`) | Totem (SideTimer totem system) |
| Windfury Totem (`WINDFURY_TOTEM`) | Totem (SideTimer totem system) |
| Heal Stream Totem (`HEALING_STREAM_TOTEM`) | Totem (SideTimer totem system) |
| Grounding Totem (`GROUNDING_TOTEM`) | Totem (SideTimer totem system) |
| Earthbind Totem (`EARTHBIND_TOTEM`) | Totem (SideTimer totem system) |
| Magma Totem (`MAGMA_TOTEM`) | Totem (SideTimer totem system) |
| Bear Form (`BEAR_FORM`) | Druid form loadout / shapeshift / Unshift |
| Cat Form (`CAT_FORM`) | Druid form loadout / shapeshift / Unshift |
| Tree Form (`TREE_FORM`) | Druid form loadout / shapeshift / Unshift |
| Owlkin Form (`OWLKIN_FORM`) | Druid form loadout / shapeshift / Unshift |
| Unshift (`UNSHIFT`) | Druid form loadout / shapeshift / Unshift |
| Shred (`SHRED`) | Combo points + Cat Form only |
| Rake (`RAKE`) | Combo points + Cat Form only |
| Ferocious Bite (`FEROCIOUS_BITE`) | Combo points + Cat Form only |
| Maul (`MAUL`) | Rage (Warrior / Bear Form resource) |
| Mangle (`MANGLE`) | Rage (Warrior / Bear Form resource) |
| Ironfur (`IRONFUR`) | Rage (Warrior / Bear Form resource) |
| Thrash (`THRASH_DRUID`) | Rage (Warrior / Bear Form resource) |
| Frenzied Regen (`FRENZIED_REGEN`) | Rage (Warrior / Bear Form resource) |
| Celest. Align (`CELESTIAL_ALIGNMENT`) | Boomy species check (Celestial Alignment) |
| Whirling Dragon (`WHIRLING_DRAGON_PUNCH`) | Needs Rising Sun Kick + Blackout Kick used first, then resets them |
| Purifying Brew (`PURIFYING_BREW`) | Stagger system (Brewmaster ability) |
| Celestial Brew (`CELESTIAL_BREW`) | Stagger system (Brewmaster ability) |
| Seal of Light (`SEAL_OF_LIGHT`) | Seal system (active-seal state) |
| Seal of Command (`SEAL_OF_COMMAND`) | Seal system (active-seal state) |
| Seal of Justice (`SEAL_OF_JUSTICE`) | Seal system (active-seal state) |
| Judgement (`JUDGEMENT_PALADIN`) | Seal system (active-seal state) |
| Command Strike (`SEAL_COMMAND_STRIKE`) | Seal system (active-seal state) |
| Kill Command (`KILL_COMMAND`) | Pet mechanic |
| Mongoose Bite (`MONGOOSE_BITE`) | Needs a missed attack first (Survival-only conditional) |
| Tame Beast (`TAME_BEAST`) | Pet mechanic |

### Reserve: plausible, but not assigned species

| Move | Why held back |
|---|---|
| Dncing Rne Wep (`DANCING_RUNE_WEAPON`) | rune-weapon flavor only; plain +1 Atk/+1 evasion, low appeal |
| Dark Transform (`DARK_TRANSFORMATION`) | ally-only (doubles); no use in singles |
| Arcane Intellect (`ARCANE_INTELLECT`) | ally-only, 1 PP: dead in singles |
| Ice Block (`ICE_BLOCK`) | priority +4 full-protect plus heal, 1 PP: too abusable on a free TM |
| Command Shout (`COMMANDING_SHOUT`) | 1 PP 40% heal for user and ally, capstone |
| Colossus (`COLOSSUS`) | 1 PP +2 Def +1 Atk +1 SpD, capstone |
| Charge (`WARRIOR_CHARGE`) | builds rage (class meter) and is first-turn-only; low value without rage |
| Sweep. Strikes (`SWEEPING_STRIKES`) | changes targeting for 4 turns; needs engine review for non-class users |
| Bloodlust (`BLOODLUST`) | 1 PP +2 Atk/SpA for user and ally, capstone (very strong) |
| Tranquility (`TRANQUILITY`) | 1 PP team heal 35%, capstone |
| Rising Sun Kick (`RISING_SUN_KICK`) | only 2 PP (designed around Blackout Kick refunds) |
| Life Cocoon (`LIFE_COCOON`) | 1 PP Substitute + Aqua Ring, capstone |
| Bless. of Kings (`BLESSING_OF_KINGS`) | 1 PP omniboost, keep as a Paladin capstone |
| Bless. of Wisdom (`BLESSING_OF_WISDOM`) | 1 PP full PP restore, keep as a Paladin capstone |
| Bless. of Might (`BLESSING_OF_MIGHT`) | 1 PP +2 Atk to ally/self, capstone |
| Avenging Wrath (`AVENGING_WRATH`) | 1 PP +1/+1/+crit, capstone |
| Freezing Trap (`FREEZING_TRAP`) | 1 PP guaranteed freeze hazard; strong, keep as Hunter capstone |
| Sniper Shot (`SNIPER_SHOT`) | 160 BP two-turn move, 5 PP: Marksmanship signature |

These could become TMs later by adding a rules entry and a species list; the 1 PP capstones fit better as a second-tier Azerite reward.

## 2. Plausible TMs (A)

| # | Move | Type | Cat | Pow/Acc/PP | Class origin | Species | Pool | Notes |
|---|---|---|---|---|---|---|---|---|
| 1 | Marrowrend (`MARROWREND`) | Ground | Phys | 60/100/10 | DK Blood | 14 | 22 |  |
| 2 | Icebound Fort. (`ICEBOUND_FORTITUDE`) | Ice | Status | 0/0/15 | DK (all) | 14 | 25 |  |
| 3 | AMS (`AMS`) | Ghost | Status | 0/0/15 | DK (all) | 14 | 21 |  |
| 4 | Blood Boil (`BLOOD_BOIL`) | Dark | Spec | 35/100/15 | DK Blood (designed, in no learnset yet) | 14 | 22 | in no learnset yet |
| 5 | Howl Blst (`HOWLING_BLAST`) | Ice | Spec | 50/95/15 | DK (all) | 14 | 15 |  |
| 6 | Obliterate (`OBLITERATE`) | Ice | Phys | 90/85/15 | DK Frost | 12 | 15 | 90 BP, +1 crit |
| 7 | Remorseless Wtr (`REMORSELESS_WINTER`) | Ice | Spec | 45/85/5 | DK Frost | 14 | 19 |  |
| 8 | Death Strike (`CONSUMPTION`) | Dark | Phys | 75/100/15 | DK Blood | 14 | 21 | in-game name clashes with Death Strike |
| 9 | Army of Dead (`ARMY_OF_THE_DEAD`) | Ghost | Phys | 25/90/5 | DK Unholy | 14 | 24 | 10 hits x 25, 90% acc, 5 PP |
| 10 | Summon Gargoyle (`SUMMON_GARGOYLE`) | Poison | Spec | 35/100/5 | DK Unholy | 14 | 20 |  |
| 11 | Ice Lance (`ICE_LANCE`) | Ice | Spec | 40/100/10 | Mage Frost | 15 | 39 | 50% freeze, double vs frozen |
| 12 | Blast Wave (`BLAST_WAVE`) | Fire | Spec | 55/95/15 | Mage Fire | 12 | 54 |  |
| 13 | Pyroblast (`PYROBLAST`) | Fire | Spec | 120/100/10 | Mage Fire | 12 | 21 | 120 BP charge; fully evolved only |
| 14 | Phoenix Flames (`PHOENIX_FLAMES`) | Dragon | Spec | 50/100/15 | Mage Fire | 14 | 19 |  |
| 15 | Arcane Missiles (`ARCANE_MISSILES`) | Psychic | Spec | 25/90/25 | Mage (all) | 15 | 59 |  |
| 16 | Frost Nova (`FROST_NOVA`) | Ice | Status | 0/100/10 | Mage Frost | 12 | 40 | 100% freeze/frostbite + -1 Spe; consider nerf |
| 17 | Arcane Blast (`ARCANE_BLAST`) | Psychic | Spec | 20/95/15 | Mage Arcane | 14 | 18 |  |
| 18 | Polymorph (`POLYMORPH`) | Psychic | Status | 0/100/10 | Mage Arcane | 14 | 42 | Substitute + sleep; check vs. bosses |
| 19 | Arcane Orb (`ARCANE_ORB`) | Psychic | Spec | 95/100/10 | Mage Arcane | 12 | 19 | 95 BP spread; fully evolved only |
| 20 | Sunder Armor (`SUNDER_ARMOR`) | Normal | Status | 0/100/20 | Warrior (all) | 14 | 23 |  |
| 21 | Battle Shout (`BATTLE_SHOUT`) | Fighting | Status | 0/0/20 | Warrior (all) | 14 | 18 |  |
| 22 | Challenge (`CHALLENGE`) | Fighting | Status | 0/0/20 | Warrior (all) | 14 | 22 | Follow Me style; doubles value |
| 23 | W. Whirlwind (`WAR_WHIRLWIND`) | Normal | Phys | 40/100/15 | Warrior (all) | 14 | 19 |  |
| 24 | Victory Rush (`VICTORY_RUSH`) | Fighting | Phys | 40/100/15 | Warrior (all) | 14 | 36 | heal trigger needs KO check outside class |
| 25 | Spell Reflect (`SPELL_REFLECT`) | Steel | Status | 0/0/3 | Warrior Prot | 14 | 52 | Protect variant, reflects special damage |
| 26 | Lightning Bolt (`LIGHTNING_BOLT`) | Electric | Spec | 55/100/15 | Shaman (all) | 14 | 32 |  |
| 27 | Flame Shock (`FLAME_SHOCK`) | Fire | Spec | 15/100/20 | Shaman (all) | 17 | 52 |  |
| 28 | Stormstrike (`STORMSTRIKE`) | Electric | Phys | 65/100/15 | Shaman Enh | 14 | 19 |  |
| 29 | Healing Wave (`HEALING_WAVE`) | Water | Status | 0/0/10 | Shaman Resto | 22 | 27 |  |
| 30 | Earth Shock (`EARTH_SHOCK`) | Ground | Spec | 60/100/15 | Shaman Ele/Enh/Resto | 19 | 54 |  |
| 31 | Frost Shock (`FROST_SHOCK`) | Ice | Spec | 65/100/15 | Shaman Ele/Enh/Resto | 14 | 16 |  |
| 32 | Lava Burst (`LAVA_BURST`) | Fire | Spec | 55/85/10 | Shaman Ele | 14 | 18 |  |
| 33 | Riptide (`RIPTIDE`) | Water | Status | 0/0/10 | Shaman Resto | 14 | 28 |  |
| 34 | Chain Lightning (`CHAIN_LIGHTNING`) | Electric | Spec | 60/100/5 | Shaman Ele | 14 | 19 |  |
| 35 | Moonfire (`MOONFIRE`) | Fairy | Spec | 20/100/15 | Druid (all) | 18 | 23 | coded 20 BP, design says 40 |
| 36 | Wrath (`WRATH`) | Grass | Spec | 45/100/25 | Druid (all) | 12 | 20 |  |
| 37 | Starfire (`STARFIRE`) | Grass | Spec | 80/100/10 | Druid Boomy | 14 | 19 |  |
| 38 | Starsurge (`STARSURGE`) | Fairy | Spec | 70/100/15 | Druid Boomy | 14 | 22 |  |
| 39 | Rejuvenation (`REJUVENATION`) | Grass | Status | 0/0/10 | Druid Resto | 18 | 26 |  |
| 40 | Swiftmend (`SWIFTMEND`) | Grass | Status | 0/0/5 | Druid Resto | 12 | 13 | fails unless target has Rejuvenation |
| 41 | Wild Growth (`WILD_GROWTH`) | Grass | Status | 0/0/5 | Druid Resto | 14 | 21 |  |
| 42 | Tiger Palm (`TIGER_PALM`) | Fairy | Phys | 35/100/25 | Monk (all) | 16 | 25 |  |
| 43 | Blackout Kick (`BLACKOUT_KICK`) | Fighting | Phys | 25/100/15 | Monk (all) | 14 | 22 | 2 hits; refunds Rising Sun Kick PP if the user has it |
| 44 | Spin. Crane Kick (`SPINNING_CRANE_KICK`) | Fairy | Phys | 60/100/10 | Monk (all) | 14 | 19 |  |
| 45 | Jade Lightning (`JADE_LIGHTNING`) | Electric | Spec | 80/100/10 | Monk MW | 14 | 16 |  |
| 46 | Keg Smash (`KEG_SMASH`) | Fire | Phys | 60/100/15 | Monk BM | 14 | 24 | -1 accuracy and soaks the foe |
| 47 | Breath of Fire (`BREATH_OF_FIRE`) | Fire | Spec | 40/100/15 | Monk BM | 18 | 26 | always burns a Keg-Smashed ("soaked") target |
| 48 | Ring of Peace (`RING_OF_PEACE`) | Fairy | Status | 0/0/10 | Monk (all) | 14 | 27 | Protect variant, -1 Spe on physical contact |
| 49 | Avenger's Shield (`AVENGERS_SHIELD`) | Steel | Phys | 60/100/10 | Paladin Prot | 14 | 23 |  |
| 50 | Holy Shock (`HOLY_SHOCK`) | Fairy | Spec | 65/100/15 | Paladin Holy | 14 | 19 | heals ally or hits foe (doubles) |
| 51 | Consecration (`CONSECRATION`) | Fire | Status | 0/0/10 | Paladin (all) | 14 | 21 |  |
| 52 | Repentance (`REPENTANCE`) | Fairy | Status | 0/80/10 | Paladin (all) | 14 | 31 | 80% sleep |
| 53 | Holy Strike (`HOLY_STRIKE`) | Fairy | Phys | 45/100/25 | Paladin (all) | 14 | 19 |  |
| 54 | Concussive Shot (`CONCUSSIVE_SHOT`) | Bug | Status | 0/100/15 | Hunter (all) | 18 | 21 |  |
| 55 | Arcane Shot (`ARCANE_SHOT`) | Psychic | Phys | 50/100/20 | Hunter (all) | 14 | 25 |  |
| 56 | Serpent Sting (`SERPENT_STING`) | Poison | Status | 0/0/15 | Hunter (all) | 20 | 24 | status poison that never misses |
| 57 | Raptor Strike (`RAPTOR_STRIKE`) | Fighting | Phys | 60/100/20 | Hunter (all) | 14 | 26 |  |
| 58 | Steady Shot (`STEADY_SHOT`) | Bug | Phys | 90/100/10 | Hunter (all) | 14 | 20 |  |
| 59 | Immolation Trap (`IMMOLATION_TRAP`) | Fire | Status | 0/0/10 | Hunter (all) | 14 | 23 |  |
| 60 | Snake Trap (`SNAKE_TRAP`) | Poison | Status | 0/0/5 | Hunter (all) | 16 | 25 |  |
| 61 | Disengage (`DISENGAGE`) | Bug | Status | 0/0/10 | Hunter (all) | 14 | 28 | Protect-like, +1 Spe |
| 62 | Chimaera Shot (`CHIMAERA_SHOT`) | Bug | Spec | 40/100/15 | Hunter Surv | 14 | 27 |  |

"Pool" is how many species matched the move's theme (weight 2 or 3) before the per-move and per-species caps were applied.

## 3. Per-move species lists

Format: reason, then the species chosen. Species names are the teachable-learnset keys (forms share a key, e.g. Oricorio). Each species holds at most 4 new moves.

### Marrowrend (`MARROWREND`): Ground Phys, 14 species
_Rips bones from the target ... repurposing them._

- Bone-wielders and fossil mons (rips bones): Amaura, Anorith, Armaldo, Bastiodon, Corsola Galar, Cradily, Cranidos, Cubone, Cursola, Dusclops, Marowak Alola, Rampardos, Sableye, Skeledirge.

### Icebound Fort. (`ICEBOUND_FORTITUDE`): Ice Status, 14 species
_Hardens the body's surface to ice, raising Defense._

- Shells, armor and bulky Ice (hardens the body): Aggron, Bastiodon, Beartic, Cetitan, Clamperl, Cloyster, Glalie, Mamoswine, Regice, Regirock, Shuckle, Squirtle, Torkoal, Walrein.

### AMS (`AMS`): Ghost Status, 14 species
_Raises Sp. Def and shields the party from status._

- Magic-resistant and spell-warding mons: Aegislash, Bronzor, Claydol, Cursola, Dusknoir, Kirlia, Klefki, Mew, Mime Jr., Ralts, Reuniclus, Sableye, Wobbuffet, Wynaut.

### Blood Boil (`BLOOD_BOIL`): Dark Spec, 14 species
_Boils the foe's blood, leaving it plagued._

- Plague carriers, toxic gas and poison mons (leech-seed style DoT): Amoonguss, Foongus, Gastly, Gulpin, Oddish, Overqwil, Qwilfish, Skorupi, Swalot, Tentacool, Tentacruel, Venomoth, Weezing, Weezing Galar.

### Howl Blst (`HOWLING_BLAST`): Ice Spec, 14 species
_A chilling attack that leaves enemies frostbitten_

- Howlers and sound mons: Arcanine, Exploud, Froslass, Glalie, Growlithe, Houndoom, Houndour, Loudred, Lycanroc Midday, Lycanroc Midnight, Poochyena, Rockruff, Snorunt, Whismur.

### Obliterate (`OBLITERATE`): Ice Phys, 12 species
_Unga Bunga go BRRR_

- Heavy bruisers (and Slaking: the move description is "Unga Bunga"): Aurorus, Cetitan, Darmanitan Galar, Mamoswine, Piloswine, Regirock, Rhyperior, Slaking, Sneasler, Snorlax, Ursaluna, Weavile.

### Remorseless Wtr (`REMORSELESS_WINTER`): Ice Spec, 14 species
_Engulfs everything in an intense icy storm._

- Blizzard and storm mons: Arctibax, Aurorus, Beartic, Cetitan, Froslass, Glaceon, Mamoswine, Mr Rime, Ninetales Alola, Regice, Snorunt, Vanillish, Vanilluxe, Walrein.

### Death Strike (`CONSUMPTION`): Dark Phys, 14 species
_Cleaves through the targets, draining their life force._

- Drainers, devourers and big eaters: Carvanha, Crobat, Deino, Drapion, Golbat, Gulpin, Gyarados, Hydreigon, Munchlax, Pupitar, Sandile, Sharpedo, Swalot, Zubat.

### Army of Dead (`ARMY_OF_THE_DEAD`): Ghost Phys, 14 species
_Summons an army of undead to swarm the foe._

- Swarms, undead hordes and ghost packs: Ariados, Beedrill, Cubone, Dusclops, Exeggcute, Gastly, Kakuna, Marowak Alola, Poltchageist, Shuppet, Skeledirge, Spinarak, Vespiquen, Weedle.

### Summon Gargoyle (`SUMMON_GARGOYLE`): Poison Spec, 14 species
_Summons a Gargoyle to drop 3 poisonous bombs on the foe_

- Winged stone/bat bomber (drops bombs from above): Bagon, Corviknight, Corvisquire, Crobat, Dodrio, Dragalge, Flygon, Garganacl, Golbat, Honchkrow, Murkrow, Salamence, Skarmory, Swoobat.

### Ice Lance (`ICE_LANCE`): Ice Spec, 15 species
_Can freeze the foe. Double damage if foe is frozen._

- Sharp ice-shard anatomy (spikes, tusks, crystals): Arctibax, Aurorus, Baxcalibur, Cloyster, Frosmoth, Glaceon, Glalie, Mamoswine, Ninetales Alola, Piloswine, Sandslash Alola, Sneasel, Snorunt, Vanilluxe, Weavile.

### Blast Wave (`BLAST_WAVE`): Fire Spec, 12 species
_A powerful explosion that reduces the foe's speed._

- Explosive or volcanic blast mon: Camerupt, Charizard, Coalossal, Electrode, Groudon, Magmortar, Salazzle, Torkoal, Voltorb, Weezing.
- Any Fire type: Houndour, Typhlosion.

### Pyroblast (`PYROBLAST`): Fire Spec, 12 species
_A devastating fire attack that takes time to charge._

- Fully evolved Fire heavy hitter (120 BP, charge turn): Armarouge, Blaziken, Camerupt, Ceruledge, Charizard, Chi Yu, Coalossal, Houndoom, Magcargo, Ninetales, Skeledirge, Typhlosion.

### Phoenix Flames (`PHOENIX_FLAMES`): Dragon Spec, 14 species
_Sacred flames that may increase critical hits._

- Fire birds and winged dragons (phoenix): Altaria, Blaziken, Charizard, Chi Yu, Combusken, Dragonite, Fletchinder, Fletchling, Larvesta, Rayquaza, Salamence, Swablu, Torchic, Volcarona.

### Arcane Missiles (`ARCANE_MISSILES`): Psychic Spec, 15 species
_Fires multiple magical missiles at the target._

- Many small projectiles (eggs, spikes, magnets, bolts): Beldum, Bronzor, Duosion, Exeggcute, Forretress, Magnemite, Magneton, Magnezone, Metang, Octillery, Qwilfish, Qwilfish Hisui, Remoraid, Skarmory, Solosis.

### Frost Nova (`FROST_NOVA`): Ice Status, 12 species
_A burst of freezing energy that affects all targets._

- Frost-caster or arctic sea mon: Cetitan, Cloyster, Froslass, Glalie, Jynx, Kyogre, Lapras, Mr Rime, Regice, Smoochum, Vanilluxe, Walrein.

### Arcane Blast (`ARCANE_BLAST`): Psychic Spec, 14 species
_A powerful arcane attack that grows stronger._

- Stacking-caster Psychic mons: Espeon, Farigiraf, Gallade, Gardevoir, Kadabra, Kirlia, Malamar, Medicham, Mr. Mime, Mr Rime, Reuniclus, Slowking, Slowking Galar, Wobbuffet.

### Polymorph (`POLYMORPH`): Psychic Status, 14 species
_Transforms the target into a harmless creature._

- Illusionists, shapeshifters, frogs and sheep (classic polymorph targets): Croagunk, Flaaffy, Gogoat, Honchkrow, Mr. Mime, Mr Rime, Murkrow, Politoed, Poliwrath, Shuppet, Slowking, Slowking Galar, Tympole, Zoroark.

### Arcane Orb (`ARCANE_ORB`): Psychic Spec, 12 species
_A powerful orb of pure arcane energy._

- Fully evolved Psychic heavy hitter (95 BP spread): Armarouge, Bronzong, Espeon, Gardevoir, Jirachi, Malamar, Medicham, Mr. Mime, Slowking, Slowking Galar, Solrock, Wobbuffet.

### Sunder Armor (`SUNDER_ARMOR`): Normal Status, 14 species
_Tears at the foe's armor, sharply lowering Defense._

- Claws, drills and shears that break armor: Anorith, Armaldo, Clauncher, Clawitzer, Crawdaunt, Darmanitan Galar, Drapion, Drilbur, Excadrill, Heracross, Scizor, Scyther, Sneasler, Weavile.

### Battle Shout (`BATTLE_SHOUT`): Fighting Status, 14 species
_A rallying cry that raises the Attack of user and ally._

- Shouters, drummers and pack leaders: Chatot, Exploud, Grookey, Gyarados, Hariyama, Kangaskhan, Loudred, Makuhita, Poochyena, Rillaboom, Salamence, Thwackey, Wailord, Whismur.

### Challenge (`CHALLENGE`): Fighting Status, 14 species
_Draws attention to make foes attack only the user._

- Attention-seekers and taunters (Follow-Me style): Bidoof, Chatot, Clefairy, Cleffa, Gogoat, Hariyama, Kangaskhan, Makuhita, Pikachu, Plusle, Skiddo, Spinda, Throh, Wyrdeer.

### W. Whirlwind (`WAR_WHIRLWIND`): Normal Phys, 14 species
_Spins with the blade out, hitting everything nearby._

- Bladed or spinning attackers: Aegislash, Ceruledge, Crawdaunt, Dodrio, Drilbur, Excadrill, Flygon, Hitmontop, Honedge, Sandslash Alola, Scizor, Scyther, Spinda, Trapinch.

### Victory Rush (`VICTORY_RUSH`): Fighting Phys, 14 species
_Heals a quarter of max HP if it knocks the foe out._

- Fighters that finish a foe: Carvanha, Hariyama, Heracross, Hitmonchan, Hitmonlee, Hitmontop, Lucario, Machop, Makuhita, Riolu, Scrafty, Throh, Tyrogue, Zangoose.

### Spell Reflect (`SPELL_REFLECT`): Steel Status, 14 species
_Blocks special attacks and throws the damage back._

- Mirror, barrier and shield mons: Aegislash, Bastiodon, Bronzong, Bronzor, Corsola Galar, Cursola, Espeon, Klefki, Mr. Mime, Shieldon, Sylveon, Umbreon, Wobbuffet, Wynaut.

### Lightning Bolt (`LIGHTNING_BOLT`): Electric Spec, 14 species
_A bolt of lightning. May paralyze the target._

- Classic Electric attackers: Altaria, Ampharos, Electrike, Flaaffy, Luxray, Manectric, Mareep, Pachirisu, Pikachu, Plusle, Raichu, Shinx, Thundurus, Tornadus.

### Flame Shock (`FLAME_SHOCK`): Fire Spec, 17 species
_A searing shock that always burns the target._

- Small-flame Fire mons (always burns, cheap 15 BP): Charcadet, Charmander, Chimchar, Cyndaquil, Fletchinder, Fuecoco, Growlithe, Houndour, Lampent, Larvesta, Litwick, Magby, Numel, Pikachu, Torchic, Vulpix, Vulpix Alola.

### Stormstrike (`STORMSTRIKE`): Electric Phys, 14 species
_A charged blow. May lower the target's Sp. Def._

- Physical Electric attackers and Thunder Punch style brawlers: Electrike, Galvantula, Heracross, Hitmonchan, Luxio, Luxray, Machop, Raichu, Raichu Alola, Scizor, Seaking, Shinx, Togedemaru, Zangoose.

### Healing Wave (`HEALING_WAVE`): Water Status, 22 species
_Heals the user or an ally for 40% of max HP._

- Soothing Water mons and natural healers: Azumarill, Clamperl, Comfey, Corsola Galar, Gorebyss, Huntail, Lanturn, Lapras, Ludicolo, Mantine, Marill, Milotic, Palafin, Politoed, Popplio, Sealeo, Slowbro, Slowking, Slowking Galar, Vaporeon, Wailord, Walrein.

### Earth Shock (`EARTH_SHOCK`): Ground Spec, 19 species
_A jolt from the ground that lowers the target's Sp. Atk._

- Quake and tremor mons: Baltoy, Barboach, Claydol, Donphan, Flygon, Geodude Alola, Graveler Alola, Groudon, Landorus, Marowak, Mudsdale, Palpitoad, Rhydon, Rhyperior, Seismitoad, Stunfisk Galar, Trapinch, Vibrava, Whiscash.

### Frost Shock (`FROST_SHOCK`): Ice Spec, 14 species
_A freezing jolt that lowers the target's Speed._

- Cold-lightning crossover (aurora, static + ice): Amaura, Aurorus, Beartic, Chinchou, Darmanitan Galar, Froslass, Geodude Alola, Glaceon, Jolteon, Lanturn, Raichu Alola, Regice, Vanillish, Vanilluxe.

### Lava Burst (`LAVA_BURST`): Fire Spec, 14 species
_Always a critical hit on a burned target._

- Volcano and magma mons: Carkol, Chi Yu, Coalossal, Flareon, Larvesta, Magby, Magcargo, Magmar, Magmortar, Numel, Salazzle, Slugma, Typhlosion, Volcarona.

### Riptide (`RIPTIDE`): Water Status, 14 species
_Heals a friendly target now, then a bit each turn._

- Current-riding sea mons (heal over time): Feebas, Gyarados, Kingdra, Lapras, Ludicolo, Mantine, Octillery, Palafin, Popplio, Remoraid, Seadra, Seaking, Shellos, Wailmer.

### Chain Lightning (`CHAIN_LIGHTNING`): Electric Spec, 14 species
_Hits the target; the other foe takes half as much damage._

- Arcing electric mons (hits the second foe at half): Ampharos, Araquanid, Bellibolt, Chinchou, Dewpider, Electrike, Joltik, Lanturn, Magnezone, Manectric, Plusle, Thundurus, Togedemaru, Voltorb.

### Moonfire (`MOONFIRE`): Fairy Spec, 18 species
_Scorches with moonlight. Always burns._

- Moon-linked mons and fairy/fire foxes: Azumarill, Clefairy, Cleffa, Comfey, Lunatone, Lycanroc Midnight, Marill, Misdreavus, Murkrow, Ninetales, Ninetales Alola, Rockruff, Rowlet, Snubbull, Sylveon, Umbreon, Vulpix, Vulpix Alola.

### Wrath (`WRATH`): Grass Spec, 12 species
_A bolt of nature's anger._

- Nature-angry Grass mons: Bulbasaur, Chesnaught, Decidueye Hisui, Ivysaur, Ludicolo, Rillaboom, Rowlet, Sceptile, Shiftry, Sunkern, Venusaur, Victreebel.

### Starfire (`STARFIRE`): Grass Spec, 14 species
_A burning star. May lower Sp. Def._

- Sun, moon and star mons (Starfire / Starlight): Bellossom, Charcadet, Cherubi, Comfey, Espeon, Jirachi, Larvesta, Roserade, Solrock, Staraptor, Staravia, Sunflora, Sunkern, Volcarona.

### Starsurge (`STARSURGE`): Fairy Spec, 14 species
_A surge of starlight. May raise the user's Sp. Atk._

- Starfall and wishing-star mons: Clefairy, Cleffa, Jirachi, Kirlia, Mew, Ralts, Solrock, Staraptor, Staravia, Sylveon, Togekiss, Togepi, Togetic, Umbreon.

### Rejuvenation (`REJUVENATION`): Grass Status, 18 species
_Heals the user or an ally 1/8 HP for 3 turns._

- Regrowing Grass mons (natural healers): Appletun, Applin, Breloom, Budew, Bulbasaur, Chikorita, Comfey, Cottonee, Flapple, Foongus, Ivysaur, Leafeon, Roserade, Shroomish, Sunflora, Sunkern, Venusaur, Whimsicott.

### Swiftmend (`SWIFTMEND`): Grass Status, 12 species
_Consumes Rejuvenation to heal 50% of max HP._

- High-end Grass healers (needs Rejuvenation on target): Amoonguss, Arboliva, Bayleef, Bellossom, Breloom, Chikorita, Leafeon, Roserade, Sceptile, Sunflora, Venusaur, Whimsicott.

### Wild Growth (`WILD_GROWTH`): Grass Status, 14 species
_Heals the user and its ally for 25% of max HP._

- Overgrowing Grass mons (heals the field): Amoonguss, Bellossom, Cradily, Exeggutor, Ferrothorn, Ludicolo, Rillaboom, Sceptile, Shiftry, Sunflora, Toedscruel, Venusaur, Victreebel, Whimsicott.

### Tiger Palm (`TIGER_PALM`): Fairy Phys, 16 species
_A quick palm strike. May paralyze._

- Big cats (tiger!) and martial artists: Hitmonchan, Hitmonlee, Hitmontop, Kangaskhan, Litten, Lucario, Luxio, Luxray, Medicham, Pikachu, Raichu, Raichu Alola, Riolu, Shinx, Sneasel, Tyrogue.

### Blackout Kick (`BLACKOUT_KICK`): Fighting Phys, 14 species
_Kicks twice. Each hit may refill Rising Sun Kick PP._

- Kickers (legs, hooves, hoofed beasts): Blaziken, Combusken, Doduo, Gallade, Gogoat, Hitmonlee, Hitmontop, Kangaskhan, Lucario, Mudsdale, Scrafty, Skiddo, Tyrogue, Zangoose.

### Spin. Crane Kick (`SPINNING_CRANE_KICK`): Fairy Phys, 14 species
_A whirling kick that hits everyone else on the field._

- Cranes, dancers and whirling birds: Chatot, Dodrio, Doduo, Fletchinder, Fletchling, Masquerain, Pelipper, Rookidee, Spinda, Staraptor, Staravia, Swablu, Taillow, Talonflame.

### Jade Lightning (`JADE_LIGHTNING`): Electric Spec, 14 species
_Lightning laced with jade. May paralyze._

- Green-scaled lightning mons (jade): Altaria, Ampharos, Bellibolt, Dragonair, Electrike, Flygon, Luxray, Magnezone, Manectric, Raichu, Raichu Alola, Rayquaza, Sceptile, Thundurus.

### Keg Smash (`KEG_SMASH`): Fire Phys, 14 species
_Smashes a keg over the foe. Lowers accuracy; soaks it._

- Brawlers, bears and lovable drunks: Beartic, Camerupt, Croagunk, Hariyama, Makuhita, Mudsdale, Munchlax, Poliwrath, Slaking, Snorlax, Spinda, Torkoal, Ursaluna, Vigoroth.

### Breath of Fire (`BREATH_OF_FIRE`): Fire Spec, 18 species
_Exhales flame. May burn, always if soaked in liquor._

- Fire-breathers and dragons: Arcanine, Charizard, Charmander, Dragonair, Dragonite, Dratini, Goodra, Houndoom, Houndour, Magby, Magmar, Magmortar, Numel, Salamence, Skeledirge, Slugma, Typhlosion, Typhlosion Hisui.

### Ring of Peace (`RING_OF_PEACE`): Fairy Status, 14 species
_Protects. Physical attackers lose 1 Speed._

- Calm, serene mons (a protective ring of peace): Bronzong, Goodra, Medicham, Munchlax, Shuckle, Slaking, Sliggoo Hisui, Slowbro, Slowpoke, Slowpoke Galar, Snorlax, Togekiss, Togepi, Togetic.

### Avenger's Shield (`AVENGERS_SHIELD`): Steel Phys, 14 species
_Hurls a shield at all foes. Lowers their Sp. Atk._

- Shield-bearers and armored shells (hurled shield): Aegislash, Aggron, Bastiodon, Bronzong, Cloyster, Corviknight, Doublade, Forretress, Honedge, Lairon, Mawile, Shieldon, Squirtle, Tirtouga.

### Holy Shock (`HOLY_SHOCK`): Fairy Spec, 14 species
_Hurts a foe or heals an ally. High critical-hit rate._

- Angelic and radiant mons (Holy Shock): Azumarill, Bellossom, Cherrim, Cherubi, Gardevoir, Jirachi, Mew, Milotic, Solrock, Swablu, Sylveon, Togekiss, Togepi, Togetic.

### Consecration (`CONSECRATION`): Fire Status, 14 species
_Scorches the foes’ ground for five turns._

- Sacred flame, lantern and hallowed-ground mons: Arcanine, Armarouge, Carkol, Coalossal, Flareon, Lampent, Litwick, Magcargo, Magmortar, Marowak Alola, Ninetales, Slugma, Torkoal, Volcarona.

### Repentance (`REPENTANCE`): Fairy Status, 14 species
_Forces the target to repent and fall asleep._

- Lullaby, spore and sleep-powder mons (80% sleep): Altaria, Amoonguss, Butterfree, Clefairy, Cottonee, Foongus, Kadabra, Oddish, Popplio, Shroomish, Snorlax, Spoink, Venomoth, Whimsicott.

### Holy Strike (`HOLY_STRIKE`): Fairy Phys, 14 species
_A blow imbued with holy light._

- Knightly or blessed melee mons: Ceruledge, Corviknight, Doublade, Gallade, Granbull, Honedge, Klefki, Lucario, Mawile, Riolu, Scizor, Snubbull, Tinkaton, Tinkatuff.

### Concussive Shot (`CONCUSSIVE_SHOT`): Bug Status, 18 species
_A stunning shot that harshly lowers the target's Speed._

- Web-slingers, spitters and ranged slowing mons: Araquanid, Ariados, Beedrill, Clauncher, Clawitzer, Dewpider, Galvantula, Joltik, Kakuna, Nincada, Octillery, Qwilfish, Qwilfish Hisui, Remoraid, Skorupi, Spinarak, Weedle, Yanma.

### Arcane Shot (`ARCANE_SHOT`): Psychic Phys, 14 species
_A shot of arcane energy. Does not make contact._

- Archers and ranged Psychic mons (non-contact physical shot): Clauncher, Clawitzer, Decidueye Hisui, Duosion, Gardevoir, Honchkrow, Kadabra, Kirlia, Octillery, Qwilfish, Rowlet, Skarmory, Solosis, Togedemaru.

### Serpent Sting (`SERPENT_STING`): Poison Status, 20 species
_A venomous sting that never misses._

- Snakes, serpents and stingers (never misses, poisons): Ariados, Bellsprout, Croagunk, Dragalge, Dragonair, Drapion, Dratini, Feebas, Gulpin, Gyarados, Milotic, Nidoran F, Salandit, Salazzle, Skorupi, Skrelp, Spinarak, Tentacool, Tentacruel, Victreebel.

### Raptor Strike (`RAPTOR_STRIKE`): Fighting Phys, 14 species
_A swift melee strike._

- Birds of prey and dino raptors: Corviknight, Cranidos, Decidueye Hisui, Dodrio, Fletchinder, Honchkrow, Murkrow, Rampardos, Rowlet, Scyther, Skarmory, Staraptor, Swablu, Taillow.

### Steady Shot (`STEADY_SHOT`): Bug Phys, 14 species
_Takes aim on turn one, then fires a heavy shot._

- Snipers, stingers and horned Bug mons (aim then fire): Beedrill, Clauncher, Clawitzer, Crawdaunt, Decidueye Hisui, Forretress, Galvantula, Heracross, Kingler, Kleavor, Ninjask, Remoraid, Scyther, Vespiquen.

### Immolation Trap (`IMMOLATION_TRAP`): Fire Status, 14 species
_Lays a trap that burns the next foe to switch in._

- Lava, coal and will-o-wisp mons (fire hazard): Armarouge, Camerupt, Carkol, Flareon, Lampent, Litwick, Magby, Magcargo, Magmar, Ninetales, Ninetales Alola, Numel, Slugma, Vulpix.

### Snake Trap (`SNAKE_TRAP`): Poison Status, 16 species
_Lays a trap that bites and poisons the next foe in._

- Snakes, vines and tentacles (hazard of serpents): Ariados, Bellsprout, Croagunk, Dragalge, Drapion, Gulpin, Oddish, Skorupi, Skrelp, Spinarak, Swalot, Tentacool, Tentacruel, Victreebel, Weezing, Weezing Galar.

### Disengage (`DISENGAGE`): Bug Status, 14 species
_Evades physical attacks this turn and raises Speed._

- Nimble escape artists (evade physical, +Speed): Froakie, Furret, Nincada, Ninjask, Sableye, Scrafty, Sneasel, Sneasel Hisui, Sneasler, Taillow, Weavile, Zangoose, Zigzagoon, Zoroark.

### Chimaera Shot (`CHIMAERA_SHOT`): Bug Spec, 14 species
_A triple-headed shot. May poison, paralyze or sleep._

- Multi-headed or multi-element mons (triple-headed shot): Arcanine, Duosion, Exeggcute, Exeggutor, Galvantula, Goodra, Magnezone, Plusle, Reuniclus, Sliggoo Hisui, Sneasler, Togedemaru, Weezing, Weezing Galar.

## 4. Per-species compact list

One line per teachable key that gets new moves (key matches `all_learnables.json`). 0-move keys are omitted.

```
AEGISLASH: MOVE_AMS, MOVE_AVENGERS_SHIELD, MOVE_SPELL_REFLECT, MOVE_WAR_WHIRLWIND
AGGRON: MOVE_AVENGERS_SHIELD, MOVE_ICEBOUND_FORTITUDE
ALTARIA: MOVE_JADE_LIGHTNING, MOVE_LIGHTNING_BOLT, MOVE_PHOENIX_FLAMES, MOVE_REPENTANCE
AMAURA: MOVE_FROST_SHOCK, MOVE_MARROWREND
AMOONGUSS: MOVE_BLOOD_BOIL, MOVE_REPENTANCE, MOVE_SWIFTMEND, MOVE_WILD_GROWTH
AMPHAROS: MOVE_CHAIN_LIGHTNING, MOVE_JADE_LIGHTNING, MOVE_LIGHTNING_BOLT
ANORITH: MOVE_MARROWREND, MOVE_SUNDER_ARMOR
APPLETUN: MOVE_REJUVENATION
APPLIN: MOVE_REJUVENATION
ARAQUANID: MOVE_CHAIN_LIGHTNING, MOVE_CONCUSSIVE_SHOT
ARBOLIVA: MOVE_SWIFTMEND
ARCANINE: MOVE_BREATH_OF_FIRE, MOVE_CHIMAERA_SHOT, MOVE_CONSECRATION, MOVE_HOWLING_BLAST
ARCTIBAX: MOVE_ICE_LANCE, MOVE_REMORSELESS_WINTER
ARIADOS: MOVE_ARMY_OF_THE_DEAD, MOVE_CONCUSSIVE_SHOT, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
ARMALDO: MOVE_MARROWREND, MOVE_SUNDER_ARMOR
ARMAROUGE: MOVE_ARCANE_ORB, MOVE_CONSECRATION, MOVE_IMMOLATION_TRAP, MOVE_PYROBLAST
AURORUS: MOVE_FROST_SHOCK, MOVE_ICE_LANCE, MOVE_OBLITERATE, MOVE_REMORSELESS_WINTER
AZUMARILL: MOVE_HEALING_WAVE, MOVE_HOLY_SHOCK, MOVE_MOONFIRE
BAGON: MOVE_SUMMON_GARGOYLE
BALTOY: MOVE_EARTH_SHOCK
BARBOACH: MOVE_EARTH_SHOCK
BASTIODON: MOVE_AVENGERS_SHIELD, MOVE_ICEBOUND_FORTITUDE, MOVE_MARROWREND, MOVE_SPELL_REFLECT
BAXCALIBUR: MOVE_ICE_LANCE
BAYLEEF: MOVE_SWIFTMEND
BEARTIC: MOVE_FROST_SHOCK, MOVE_ICEBOUND_FORTITUDE, MOVE_KEG_SMASH, MOVE_REMORSELESS_WINTER
BEEDRILL: MOVE_ARMY_OF_THE_DEAD, MOVE_CONCUSSIVE_SHOT, MOVE_STEADY_SHOT
BELDUM: MOVE_ARCANE_MISSILES
BELLIBOLT: MOVE_CHAIN_LIGHTNING, MOVE_JADE_LIGHTNING
BELLOSSOM: MOVE_HOLY_SHOCK, MOVE_STARFIRE, MOVE_SWIFTMEND, MOVE_WILD_GROWTH
BELLSPROUT: MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
BIDOOF: MOVE_CHALLENGE
BLAZIKEN: MOVE_BLACKOUT_KICK, MOVE_PHOENIX_FLAMES, MOVE_PYROBLAST
BRELOOM: MOVE_REJUVENATION, MOVE_SWIFTMEND
BRONZONG: MOVE_ARCANE_ORB, MOVE_AVENGERS_SHIELD, MOVE_RING_OF_PEACE, MOVE_SPELL_REFLECT
BRONZOR: MOVE_AMS, MOVE_ARCANE_MISSILES, MOVE_SPELL_REFLECT
BUDEW: MOVE_REJUVENATION
BULBASAUR: MOVE_REJUVENATION, MOVE_WRATH
BUTTERFREE: MOVE_REPENTANCE
CAMERUPT: MOVE_BLAST_WAVE, MOVE_IMMOLATION_TRAP, MOVE_KEG_SMASH, MOVE_PYROBLAST
CARKOL: MOVE_CONSECRATION, MOVE_IMMOLATION_TRAP, MOVE_LAVA_BURST
CARVANHA: MOVE_CONSUMPTION, MOVE_VICTORY_RUSH
CERULEDGE: MOVE_HOLY_STRIKE, MOVE_PYROBLAST, MOVE_WAR_WHIRLWIND
CETITAN: MOVE_FROST_NOVA, MOVE_ICEBOUND_FORTITUDE, MOVE_OBLITERATE, MOVE_REMORSELESS_WINTER
CHARCADET: MOVE_FLAME_SHOCK, MOVE_STARFIRE
CHARIZARD: MOVE_BLAST_WAVE, MOVE_BREATH_OF_FIRE, MOVE_PHOENIX_FLAMES, MOVE_PYROBLAST
CHARMANDER: MOVE_BREATH_OF_FIRE, MOVE_FLAME_SHOCK
CHATOT: MOVE_BATTLE_SHOUT, MOVE_CHALLENGE, MOVE_SPINNING_CRANE_KICK
CHERRIM: MOVE_HOLY_SHOCK
CHERUBI: MOVE_HOLY_SHOCK, MOVE_STARFIRE
CHESNAUGHT: MOVE_WRATH
CHIKORITA: MOVE_REJUVENATION, MOVE_SWIFTMEND
CHIMCHAR: MOVE_FLAME_SHOCK
CHINCHOU: MOVE_CHAIN_LIGHTNING, MOVE_FROST_SHOCK
CHI_YU: MOVE_LAVA_BURST, MOVE_PHOENIX_FLAMES, MOVE_PYROBLAST
CLAMPERL: MOVE_HEALING_WAVE, MOVE_ICEBOUND_FORTITUDE
CLAUNCHER: MOVE_ARCANE_SHOT, MOVE_CONCUSSIVE_SHOT, MOVE_STEADY_SHOT, MOVE_SUNDER_ARMOR
CLAWITZER: MOVE_ARCANE_SHOT, MOVE_CONCUSSIVE_SHOT, MOVE_STEADY_SHOT, MOVE_SUNDER_ARMOR
CLAYDOL: MOVE_AMS, MOVE_EARTH_SHOCK
CLEFAIRY: MOVE_CHALLENGE, MOVE_MOONFIRE, MOVE_REPENTANCE, MOVE_STARSURGE
CLEFFA: MOVE_CHALLENGE, MOVE_MOONFIRE, MOVE_STARSURGE
CLOYSTER: MOVE_AVENGERS_SHIELD, MOVE_FROST_NOVA, MOVE_ICEBOUND_FORTITUDE, MOVE_ICE_LANCE
COALOSSAL: MOVE_BLAST_WAVE, MOVE_CONSECRATION, MOVE_LAVA_BURST, MOVE_PYROBLAST
COMBUSKEN: MOVE_BLACKOUT_KICK, MOVE_PHOENIX_FLAMES
COMFEY: MOVE_HEALING_WAVE, MOVE_MOONFIRE, MOVE_REJUVENATION, MOVE_STARFIRE
CORSOLA_GALAR: MOVE_HEALING_WAVE, MOVE_MARROWREND, MOVE_SPELL_REFLECT
CORVIKNIGHT: MOVE_AVENGERS_SHIELD, MOVE_HOLY_STRIKE, MOVE_RAPTOR_STRIKE, MOVE_SUMMON_GARGOYLE
CORVISQUIRE: MOVE_SUMMON_GARGOYLE
COTTONEE: MOVE_REJUVENATION, MOVE_REPENTANCE
CRADILY: MOVE_MARROWREND, MOVE_WILD_GROWTH
CRANIDOS: MOVE_MARROWREND, MOVE_RAPTOR_STRIKE
CRAWDAUNT: MOVE_STEADY_SHOT, MOVE_SUNDER_ARMOR, MOVE_WAR_WHIRLWIND
CROAGUNK: MOVE_KEG_SMASH, MOVE_POLYMORPH, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
CROBAT: MOVE_CONSUMPTION, MOVE_SUMMON_GARGOYLE
CUBONE: MOVE_ARMY_OF_THE_DEAD, MOVE_MARROWREND
CURSOLA: MOVE_AMS, MOVE_MARROWREND, MOVE_SPELL_REFLECT
CYNDAQUIL: MOVE_FLAME_SHOCK
DARMANITAN_GALAR: MOVE_FROST_SHOCK, MOVE_OBLITERATE, MOVE_SUNDER_ARMOR
DECIDUEYE_HISUI: MOVE_ARCANE_SHOT, MOVE_RAPTOR_STRIKE, MOVE_STEADY_SHOT, MOVE_WRATH
DEINO: MOVE_CONSUMPTION
DEWPIDER: MOVE_CHAIN_LIGHTNING, MOVE_CONCUSSIVE_SHOT
DODRIO: MOVE_RAPTOR_STRIKE, MOVE_SPINNING_CRANE_KICK, MOVE_SUMMON_GARGOYLE, MOVE_WAR_WHIRLWIND
DODUO: MOVE_BLACKOUT_KICK, MOVE_SPINNING_CRANE_KICK
DONPHAN: MOVE_EARTH_SHOCK
DOUBLADE: MOVE_AVENGERS_SHIELD, MOVE_HOLY_STRIKE
DRAGALGE: MOVE_SERPENT_STING, MOVE_SNAKE_TRAP, MOVE_SUMMON_GARGOYLE
DRAGONAIR: MOVE_BREATH_OF_FIRE, MOVE_JADE_LIGHTNING, MOVE_SERPENT_STING
DRAGONITE: MOVE_BREATH_OF_FIRE, MOVE_PHOENIX_FLAMES
DRAPION: MOVE_CONSUMPTION, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP, MOVE_SUNDER_ARMOR
DRATINI: MOVE_BREATH_OF_FIRE, MOVE_SERPENT_STING
DRILBUR: MOVE_SUNDER_ARMOR, MOVE_WAR_WHIRLWIND
DUOSION: MOVE_ARCANE_MISSILES, MOVE_ARCANE_SHOT, MOVE_CHIMAERA_SHOT
DUSCLOPS: MOVE_ARMY_OF_THE_DEAD, MOVE_MARROWREND
DUSKNOIR: MOVE_AMS
ELECTRIKE: MOVE_CHAIN_LIGHTNING, MOVE_JADE_LIGHTNING, MOVE_LIGHTNING_BOLT, MOVE_STORMSTRIKE
ELECTRODE: MOVE_BLAST_WAVE
ESPEON: MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB, MOVE_SPELL_REFLECT, MOVE_STARFIRE
EXCADRILL: MOVE_SUNDER_ARMOR, MOVE_WAR_WHIRLWIND
EXEGGCUTE: MOVE_ARCANE_MISSILES, MOVE_ARMY_OF_THE_DEAD, MOVE_CHIMAERA_SHOT
EXEGGUTOR: MOVE_CHIMAERA_SHOT, MOVE_WILD_GROWTH
EXPLOUD: MOVE_BATTLE_SHOUT, MOVE_HOWLING_BLAST
FARIGIRAF: MOVE_ARCANE_BLAST
FEEBAS: MOVE_RIPTIDE, MOVE_SERPENT_STING
FERROTHORN: MOVE_WILD_GROWTH
FLAAFFY: MOVE_LIGHTNING_BOLT, MOVE_POLYMORPH
FLAPPLE: MOVE_REJUVENATION
FLAREON: MOVE_CONSECRATION, MOVE_IMMOLATION_TRAP, MOVE_LAVA_BURST
FLETCHINDER: MOVE_FLAME_SHOCK, MOVE_PHOENIX_FLAMES, MOVE_RAPTOR_STRIKE, MOVE_SPINNING_CRANE_KICK
FLETCHLING: MOVE_PHOENIX_FLAMES, MOVE_SPINNING_CRANE_KICK
FLYGON: MOVE_EARTH_SHOCK, MOVE_JADE_LIGHTNING, MOVE_SUMMON_GARGOYLE, MOVE_WAR_WHIRLWIND
FOONGUS: MOVE_BLOOD_BOIL, MOVE_REJUVENATION, MOVE_REPENTANCE
FORRETRESS: MOVE_ARCANE_MISSILES, MOVE_AVENGERS_SHIELD, MOVE_STEADY_SHOT
FROAKIE: MOVE_DISENGAGE
FROSLASS: MOVE_FROST_NOVA, MOVE_FROST_SHOCK, MOVE_HOWLING_BLAST, MOVE_REMORSELESS_WINTER
FROSMOTH: MOVE_ICE_LANCE
FUECOCO: MOVE_FLAME_SHOCK
FURRET: MOVE_DISENGAGE
GALLADE: MOVE_ARCANE_BLAST, MOVE_BLACKOUT_KICK, MOVE_HOLY_STRIKE
GALVANTULA: MOVE_CHIMAERA_SHOT, MOVE_CONCUSSIVE_SHOT, MOVE_STEADY_SHOT, MOVE_STORMSTRIKE
GARDEVOIR: MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB, MOVE_ARCANE_SHOT, MOVE_HOLY_SHOCK
GARGANACL: MOVE_SUMMON_GARGOYLE
GASTLY: MOVE_ARMY_OF_THE_DEAD, MOVE_BLOOD_BOIL
GEODUDE_ALOLA: MOVE_EARTH_SHOCK, MOVE_FROST_SHOCK
GLACEON: MOVE_FROST_SHOCK, MOVE_ICE_LANCE, MOVE_REMORSELESS_WINTER
GLALIE: MOVE_FROST_NOVA, MOVE_HOWLING_BLAST, MOVE_ICEBOUND_FORTITUDE, MOVE_ICE_LANCE
GOGOAT: MOVE_BLACKOUT_KICK, MOVE_CHALLENGE, MOVE_POLYMORPH
GOLBAT: MOVE_CONSUMPTION, MOVE_SUMMON_GARGOYLE
GOODRA: MOVE_BREATH_OF_FIRE, MOVE_CHIMAERA_SHOT, MOVE_RING_OF_PEACE
GOREBYSS: MOVE_HEALING_WAVE
GRANBULL: MOVE_HOLY_STRIKE
GRAVELER_ALOLA: MOVE_EARTH_SHOCK
GROOKEY: MOVE_BATTLE_SHOUT
GROUDON: MOVE_BLAST_WAVE, MOVE_EARTH_SHOCK
GROWLITHE: MOVE_FLAME_SHOCK, MOVE_HOWLING_BLAST
GULPIN: MOVE_BLOOD_BOIL, MOVE_CONSUMPTION, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
GYARADOS: MOVE_BATTLE_SHOUT, MOVE_CONSUMPTION, MOVE_RIPTIDE, MOVE_SERPENT_STING
HARIYAMA: MOVE_BATTLE_SHOUT, MOVE_CHALLENGE, MOVE_KEG_SMASH, MOVE_VICTORY_RUSH
HERACROSS: MOVE_STEADY_SHOT, MOVE_STORMSTRIKE, MOVE_SUNDER_ARMOR, MOVE_VICTORY_RUSH
HITMONCHAN: MOVE_STORMSTRIKE, MOVE_TIGER_PALM, MOVE_VICTORY_RUSH
HITMONLEE: MOVE_BLACKOUT_KICK, MOVE_TIGER_PALM, MOVE_VICTORY_RUSH
HITMONTOP: MOVE_BLACKOUT_KICK, MOVE_TIGER_PALM, MOVE_VICTORY_RUSH, MOVE_WAR_WHIRLWIND
HONCHKROW: MOVE_ARCANE_SHOT, MOVE_POLYMORPH, MOVE_RAPTOR_STRIKE, MOVE_SUMMON_GARGOYLE
HONEDGE: MOVE_AVENGERS_SHIELD, MOVE_HOLY_STRIKE, MOVE_WAR_WHIRLWIND
HOUNDOOM: MOVE_BREATH_OF_FIRE, MOVE_HOWLING_BLAST, MOVE_PYROBLAST
HOUNDOUR: MOVE_BLAST_WAVE, MOVE_BREATH_OF_FIRE, MOVE_FLAME_SHOCK, MOVE_HOWLING_BLAST
HUNTAIL: MOVE_HEALING_WAVE
HYDREIGON: MOVE_CONSUMPTION
IVYSAUR: MOVE_REJUVENATION, MOVE_WRATH
JIRACHI: MOVE_ARCANE_ORB, MOVE_HOLY_SHOCK, MOVE_STARFIRE, MOVE_STARSURGE
JOLTEON: MOVE_FROST_SHOCK
JOLTIK: MOVE_CHAIN_LIGHTNING, MOVE_CONCUSSIVE_SHOT
JYNX: MOVE_FROST_NOVA
KADABRA: MOVE_ARCANE_BLAST, MOVE_ARCANE_SHOT, MOVE_REPENTANCE
KAKUNA: MOVE_ARMY_OF_THE_DEAD, MOVE_CONCUSSIVE_SHOT
KANGASKHAN: MOVE_BATTLE_SHOUT, MOVE_BLACKOUT_KICK, MOVE_CHALLENGE, MOVE_TIGER_PALM
KINGDRA: MOVE_RIPTIDE
KINGLER: MOVE_STEADY_SHOT
KIRLIA: MOVE_AMS, MOVE_ARCANE_BLAST, MOVE_ARCANE_SHOT, MOVE_STARSURGE
KLEAVOR: MOVE_STEADY_SHOT
KLEFKI: MOVE_AMS, MOVE_HOLY_STRIKE, MOVE_SPELL_REFLECT
KYOGRE: MOVE_FROST_NOVA
LAIRON: MOVE_AVENGERS_SHIELD
LAMPENT: MOVE_CONSECRATION, MOVE_FLAME_SHOCK, MOVE_IMMOLATION_TRAP
LANDORUS: MOVE_EARTH_SHOCK
LANTURN: MOVE_CHAIN_LIGHTNING, MOVE_FROST_SHOCK, MOVE_HEALING_WAVE
LAPRAS: MOVE_FROST_NOVA, MOVE_HEALING_WAVE, MOVE_RIPTIDE
LARVESTA: MOVE_FLAME_SHOCK, MOVE_LAVA_BURST, MOVE_PHOENIX_FLAMES, MOVE_STARFIRE
LEAFEON: MOVE_REJUVENATION, MOVE_SWIFTMEND
LITTEN: MOVE_TIGER_PALM
LITWICK: MOVE_CONSECRATION, MOVE_FLAME_SHOCK, MOVE_IMMOLATION_TRAP
LOUDRED: MOVE_BATTLE_SHOUT, MOVE_HOWLING_BLAST
LUCARIO: MOVE_BLACKOUT_KICK, MOVE_HOLY_STRIKE, MOVE_TIGER_PALM, MOVE_VICTORY_RUSH
LUDICOLO: MOVE_HEALING_WAVE, MOVE_RIPTIDE, MOVE_WILD_GROWTH, MOVE_WRATH
LUNATONE: MOVE_MOONFIRE
LUXIO: MOVE_STORMSTRIKE, MOVE_TIGER_PALM
LUXRAY: MOVE_JADE_LIGHTNING, MOVE_LIGHTNING_BOLT, MOVE_STORMSTRIKE, MOVE_TIGER_PALM
LYCANROC_MIDDAY: MOVE_HOWLING_BLAST
LYCANROC_MIDNIGHT: MOVE_HOWLING_BLAST, MOVE_MOONFIRE
MACHOP: MOVE_STORMSTRIKE, MOVE_VICTORY_RUSH
MAGBY: MOVE_BREATH_OF_FIRE, MOVE_FLAME_SHOCK, MOVE_IMMOLATION_TRAP, MOVE_LAVA_BURST
MAGCARGO: MOVE_CONSECRATION, MOVE_IMMOLATION_TRAP, MOVE_LAVA_BURST, MOVE_PYROBLAST
MAGMAR: MOVE_BREATH_OF_FIRE, MOVE_IMMOLATION_TRAP, MOVE_LAVA_BURST
MAGMORTAR: MOVE_BLAST_WAVE, MOVE_BREATH_OF_FIRE, MOVE_CONSECRATION, MOVE_LAVA_BURST
MAGNEMITE: MOVE_ARCANE_MISSILES
MAGNETON: MOVE_ARCANE_MISSILES
MAGNEZONE: MOVE_ARCANE_MISSILES, MOVE_CHAIN_LIGHTNING, MOVE_CHIMAERA_SHOT, MOVE_JADE_LIGHTNING
MAKUHITA: MOVE_BATTLE_SHOUT, MOVE_CHALLENGE, MOVE_KEG_SMASH, MOVE_VICTORY_RUSH
MALAMAR: MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB
MAMOSWINE: MOVE_ICEBOUND_FORTITUDE, MOVE_ICE_LANCE, MOVE_OBLITERATE, MOVE_REMORSELESS_WINTER
MANECTRIC: MOVE_CHAIN_LIGHTNING, MOVE_JADE_LIGHTNING, MOVE_LIGHTNING_BOLT
MANTINE: MOVE_HEALING_WAVE, MOVE_RIPTIDE
MAREEP: MOVE_LIGHTNING_BOLT
MARILL: MOVE_HEALING_WAVE, MOVE_MOONFIRE
MAROWAK: MOVE_EARTH_SHOCK
MAROWAK_ALOLA: MOVE_ARMY_OF_THE_DEAD, MOVE_CONSECRATION, MOVE_MARROWREND
MASQUERAIN: MOVE_SPINNING_CRANE_KICK
MAWILE: MOVE_AVENGERS_SHIELD, MOVE_HOLY_STRIKE
MEDICHAM: MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB, MOVE_RING_OF_PEACE, MOVE_TIGER_PALM
METANG: MOVE_ARCANE_MISSILES
MEW: MOVE_AMS, MOVE_HOLY_SHOCK, MOVE_STARSURGE
MILOTIC: MOVE_HEALING_WAVE, MOVE_HOLY_SHOCK, MOVE_SERPENT_STING
MIME_JR: MOVE_AMS
MISDREAVUS: MOVE_MOONFIRE
MR_MIME: MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB, MOVE_POLYMORPH, MOVE_SPELL_REFLECT
MR_RIME: MOVE_ARCANE_BLAST, MOVE_FROST_NOVA, MOVE_POLYMORPH, MOVE_REMORSELESS_WINTER
MUDSDALE: MOVE_BLACKOUT_KICK, MOVE_EARTH_SHOCK, MOVE_KEG_SMASH
MUNCHLAX: MOVE_CONSUMPTION, MOVE_KEG_SMASH, MOVE_RING_OF_PEACE
MURKROW: MOVE_MOONFIRE, MOVE_POLYMORPH, MOVE_RAPTOR_STRIKE, MOVE_SUMMON_GARGOYLE
NIDORAN_F: MOVE_SERPENT_STING
NINCADA: MOVE_CONCUSSIVE_SHOT, MOVE_DISENGAGE
NINETALES: MOVE_CONSECRATION, MOVE_IMMOLATION_TRAP, MOVE_MOONFIRE, MOVE_PYROBLAST
NINETALES_ALOLA: MOVE_ICE_LANCE, MOVE_IMMOLATION_TRAP, MOVE_MOONFIRE, MOVE_REMORSELESS_WINTER
NINJASK: MOVE_DISENGAGE, MOVE_STEADY_SHOT
NUMEL: MOVE_BREATH_OF_FIRE, MOVE_FLAME_SHOCK, MOVE_IMMOLATION_TRAP, MOVE_LAVA_BURST
OCTILLERY: MOVE_ARCANE_MISSILES, MOVE_ARCANE_SHOT, MOVE_CONCUSSIVE_SHOT, MOVE_RIPTIDE
ODDISH: MOVE_BLOOD_BOIL, MOVE_REPENTANCE, MOVE_SNAKE_TRAP
OVERQWIL: MOVE_BLOOD_BOIL
PACHIRISU: MOVE_LIGHTNING_BOLT
PALAFIN: MOVE_HEALING_WAVE, MOVE_RIPTIDE
PALPITOAD: MOVE_EARTH_SHOCK
PELIPPER: MOVE_SPINNING_CRANE_KICK
PIKACHU: MOVE_CHALLENGE, MOVE_FLAME_SHOCK, MOVE_LIGHTNING_BOLT, MOVE_TIGER_PALM
PILOSWINE: MOVE_ICE_LANCE, MOVE_OBLITERATE
PLUSLE: MOVE_CHAIN_LIGHTNING, MOVE_CHALLENGE, MOVE_CHIMAERA_SHOT, MOVE_LIGHTNING_BOLT
POLITOED: MOVE_HEALING_WAVE, MOVE_POLYMORPH
POLIWRATH: MOVE_KEG_SMASH, MOVE_POLYMORPH
POLTCHAGEIST: MOVE_ARMY_OF_THE_DEAD
POOCHYENA: MOVE_BATTLE_SHOUT, MOVE_HOWLING_BLAST
POPPLIO: MOVE_HEALING_WAVE, MOVE_REPENTANCE, MOVE_RIPTIDE
PUPITAR: MOVE_CONSUMPTION
QWILFISH: MOVE_ARCANE_MISSILES, MOVE_ARCANE_SHOT, MOVE_BLOOD_BOIL, MOVE_CONCUSSIVE_SHOT
QWILFISH_HISUI: MOVE_ARCANE_MISSILES, MOVE_CONCUSSIVE_SHOT
RAICHU: MOVE_JADE_LIGHTNING, MOVE_LIGHTNING_BOLT, MOVE_STORMSTRIKE, MOVE_TIGER_PALM
RAICHU_ALOLA: MOVE_FROST_SHOCK, MOVE_JADE_LIGHTNING, MOVE_STORMSTRIKE, MOVE_TIGER_PALM
RALTS: MOVE_AMS, MOVE_STARSURGE
RAMPARDOS: MOVE_MARROWREND, MOVE_RAPTOR_STRIKE
RAYQUAZA: MOVE_JADE_LIGHTNING, MOVE_PHOENIX_FLAMES
REGICE: MOVE_FROST_NOVA, MOVE_FROST_SHOCK, MOVE_ICEBOUND_FORTITUDE, MOVE_REMORSELESS_WINTER
REGIROCK: MOVE_ICEBOUND_FORTITUDE, MOVE_OBLITERATE
REMORAID: MOVE_ARCANE_MISSILES, MOVE_CONCUSSIVE_SHOT, MOVE_RIPTIDE, MOVE_STEADY_SHOT
REUNICLUS: MOVE_AMS, MOVE_ARCANE_BLAST, MOVE_CHIMAERA_SHOT
RHYDON: MOVE_EARTH_SHOCK
RHYPERIOR: MOVE_EARTH_SHOCK, MOVE_OBLITERATE
RILLABOOM: MOVE_BATTLE_SHOUT, MOVE_WILD_GROWTH, MOVE_WRATH
RIOLU: MOVE_HOLY_STRIKE, MOVE_TIGER_PALM, MOVE_VICTORY_RUSH
ROCKRUFF: MOVE_HOWLING_BLAST, MOVE_MOONFIRE
ROOKIDEE: MOVE_SPINNING_CRANE_KICK
ROSERADE: MOVE_REJUVENATION, MOVE_STARFIRE, MOVE_SWIFTMEND
ROWLET: MOVE_ARCANE_SHOT, MOVE_MOONFIRE, MOVE_RAPTOR_STRIKE, MOVE_WRATH
SABLEYE: MOVE_AMS, MOVE_DISENGAGE, MOVE_MARROWREND
SALAMENCE: MOVE_BATTLE_SHOUT, MOVE_BREATH_OF_FIRE, MOVE_PHOENIX_FLAMES, MOVE_SUMMON_GARGOYLE
SALANDIT: MOVE_SERPENT_STING
SALAZZLE: MOVE_BLAST_WAVE, MOVE_LAVA_BURST, MOVE_SERPENT_STING
SANDILE: MOVE_CONSUMPTION
SANDSLASH_ALOLA: MOVE_ICE_LANCE, MOVE_WAR_WHIRLWIND
SCEPTILE: MOVE_JADE_LIGHTNING, MOVE_SWIFTMEND, MOVE_WILD_GROWTH, MOVE_WRATH
SCIZOR: MOVE_HOLY_STRIKE, MOVE_STORMSTRIKE, MOVE_SUNDER_ARMOR, MOVE_WAR_WHIRLWIND
SCRAFTY: MOVE_BLACKOUT_KICK, MOVE_DISENGAGE, MOVE_VICTORY_RUSH
SCYTHER: MOVE_RAPTOR_STRIKE, MOVE_STEADY_SHOT, MOVE_SUNDER_ARMOR, MOVE_WAR_WHIRLWIND
SEADRA: MOVE_RIPTIDE
SEAKING: MOVE_RIPTIDE, MOVE_STORMSTRIKE
SEALEO: MOVE_HEALING_WAVE
SEISMITOAD: MOVE_EARTH_SHOCK
SHARPEDO: MOVE_CONSUMPTION
SHELLOS: MOVE_RIPTIDE
SHIELDON: MOVE_AVENGERS_SHIELD, MOVE_SPELL_REFLECT
SHIFTRY: MOVE_WILD_GROWTH, MOVE_WRATH
SHINX: MOVE_LIGHTNING_BOLT, MOVE_STORMSTRIKE, MOVE_TIGER_PALM
SHROOMISH: MOVE_REJUVENATION, MOVE_REPENTANCE
SHUCKLE: MOVE_ICEBOUND_FORTITUDE, MOVE_RING_OF_PEACE
SHUPPET: MOVE_ARMY_OF_THE_DEAD, MOVE_POLYMORPH
SKARMORY: MOVE_ARCANE_MISSILES, MOVE_ARCANE_SHOT, MOVE_RAPTOR_STRIKE, MOVE_SUMMON_GARGOYLE
SKELEDIRGE: MOVE_ARMY_OF_THE_DEAD, MOVE_BREATH_OF_FIRE, MOVE_MARROWREND, MOVE_PYROBLAST
SKIDDO: MOVE_BLACKOUT_KICK, MOVE_CHALLENGE
SKORUPI: MOVE_BLOOD_BOIL, MOVE_CONCUSSIVE_SHOT, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
SKRELP: MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
SLAKING: MOVE_KEG_SMASH, MOVE_OBLITERATE, MOVE_RING_OF_PEACE
SLIGGOO_HISUI: MOVE_CHIMAERA_SHOT, MOVE_RING_OF_PEACE
SLOWBRO: MOVE_HEALING_WAVE, MOVE_RING_OF_PEACE
SLOWKING: MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB, MOVE_HEALING_WAVE, MOVE_POLYMORPH
SLOWKING_GALAR: MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB, MOVE_HEALING_WAVE, MOVE_POLYMORPH
SLOWPOKE: MOVE_RING_OF_PEACE
SLOWPOKE_GALAR: MOVE_RING_OF_PEACE
SLUGMA: MOVE_BREATH_OF_FIRE, MOVE_CONSECRATION, MOVE_IMMOLATION_TRAP, MOVE_LAVA_BURST
SMOOCHUM: MOVE_FROST_NOVA
SNEASEL: MOVE_DISENGAGE, MOVE_ICE_LANCE, MOVE_TIGER_PALM
SNEASEL_HISUI: MOVE_DISENGAGE
SNEASLER: MOVE_CHIMAERA_SHOT, MOVE_DISENGAGE, MOVE_OBLITERATE, MOVE_SUNDER_ARMOR
SNORLAX: MOVE_KEG_SMASH, MOVE_OBLITERATE, MOVE_REPENTANCE, MOVE_RING_OF_PEACE
SNORUNT: MOVE_HOWLING_BLAST, MOVE_ICE_LANCE, MOVE_REMORSELESS_WINTER
SNUBBULL: MOVE_HOLY_STRIKE, MOVE_MOONFIRE
SOLOSIS: MOVE_ARCANE_MISSILES, MOVE_ARCANE_SHOT
SOLROCK: MOVE_ARCANE_ORB, MOVE_HOLY_SHOCK, MOVE_STARFIRE, MOVE_STARSURGE
SPINARAK: MOVE_ARMY_OF_THE_DEAD, MOVE_CONCUSSIVE_SHOT, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
SPINDA: MOVE_CHALLENGE, MOVE_KEG_SMASH, MOVE_SPINNING_CRANE_KICK, MOVE_WAR_WHIRLWIND
SPOINK: MOVE_REPENTANCE
SQUIRTLE: MOVE_AVENGERS_SHIELD, MOVE_ICEBOUND_FORTITUDE
STARAPTOR: MOVE_RAPTOR_STRIKE, MOVE_SPINNING_CRANE_KICK, MOVE_STARFIRE, MOVE_STARSURGE
STARAVIA: MOVE_SPINNING_CRANE_KICK, MOVE_STARFIRE, MOVE_STARSURGE
STUNFISK_GALAR: MOVE_EARTH_SHOCK
SUNFLORA: MOVE_REJUVENATION, MOVE_STARFIRE, MOVE_SWIFTMEND, MOVE_WILD_GROWTH
SUNKERN: MOVE_REJUVENATION, MOVE_STARFIRE, MOVE_WRATH
SWABLU: MOVE_HOLY_SHOCK, MOVE_PHOENIX_FLAMES, MOVE_RAPTOR_STRIKE, MOVE_SPINNING_CRANE_KICK
SWALOT: MOVE_BLOOD_BOIL, MOVE_CONSUMPTION, MOVE_SNAKE_TRAP
SWOOBAT: MOVE_SUMMON_GARGOYLE
SYLVEON: MOVE_HOLY_SHOCK, MOVE_MOONFIRE, MOVE_SPELL_REFLECT, MOVE_STARSURGE
TAILLOW: MOVE_DISENGAGE, MOVE_RAPTOR_STRIKE, MOVE_SPINNING_CRANE_KICK
TALONFLAME: MOVE_SPINNING_CRANE_KICK
TENTACOOL: MOVE_BLOOD_BOIL, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
TENTACRUEL: MOVE_BLOOD_BOIL, MOVE_SERPENT_STING, MOVE_SNAKE_TRAP
THROH: MOVE_CHALLENGE, MOVE_VICTORY_RUSH
THUNDURUS: MOVE_CHAIN_LIGHTNING, MOVE_JADE_LIGHTNING, MOVE_LIGHTNING_BOLT
THWACKEY: MOVE_BATTLE_SHOUT
TINKATON: MOVE_HOLY_STRIKE
TINKATUFF: MOVE_HOLY_STRIKE
TIRTOUGA: MOVE_AVENGERS_SHIELD
TOEDSCRUEL: MOVE_WILD_GROWTH
TOGEDEMARU: MOVE_ARCANE_SHOT, MOVE_CHAIN_LIGHTNING, MOVE_CHIMAERA_SHOT, MOVE_STORMSTRIKE
TOGEKISS: MOVE_HOLY_SHOCK, MOVE_RING_OF_PEACE, MOVE_STARSURGE
TOGEPI: MOVE_HOLY_SHOCK, MOVE_RING_OF_PEACE, MOVE_STARSURGE
TOGETIC: MOVE_HOLY_SHOCK, MOVE_RING_OF_PEACE, MOVE_STARSURGE
TORCHIC: MOVE_FLAME_SHOCK, MOVE_PHOENIX_FLAMES
TORKOAL: MOVE_BLAST_WAVE, MOVE_CONSECRATION, MOVE_ICEBOUND_FORTITUDE, MOVE_KEG_SMASH
TORNADUS: MOVE_LIGHTNING_BOLT
TRAPINCH: MOVE_EARTH_SHOCK, MOVE_WAR_WHIRLWIND
TYMPOLE: MOVE_POLYMORPH
TYPHLOSION: MOVE_BLAST_WAVE, MOVE_BREATH_OF_FIRE, MOVE_LAVA_BURST, MOVE_PYROBLAST
TYPHLOSION_HISUI: MOVE_BREATH_OF_FIRE
TYROGUE: MOVE_BLACKOUT_KICK, MOVE_TIGER_PALM, MOVE_VICTORY_RUSH
UMBREON: MOVE_MOONFIRE, MOVE_SPELL_REFLECT, MOVE_STARSURGE
URSALUNA: MOVE_KEG_SMASH, MOVE_OBLITERATE
VANILLISH: MOVE_FROST_SHOCK, MOVE_REMORSELESS_WINTER
VANILLUXE: MOVE_FROST_NOVA, MOVE_FROST_SHOCK, MOVE_ICE_LANCE, MOVE_REMORSELESS_WINTER
VAPOREON: MOVE_HEALING_WAVE
VENOMOTH: MOVE_BLOOD_BOIL, MOVE_REPENTANCE
VENUSAUR: MOVE_REJUVENATION, MOVE_SWIFTMEND, MOVE_WILD_GROWTH, MOVE_WRATH
VESPIQUEN: MOVE_ARMY_OF_THE_DEAD, MOVE_STEADY_SHOT
VIBRAVA: MOVE_EARTH_SHOCK
VICTREEBEL: MOVE_SERPENT_STING, MOVE_SNAKE_TRAP, MOVE_WILD_GROWTH, MOVE_WRATH
VIGOROTH: MOVE_KEG_SMASH
VOLCARONA: MOVE_CONSECRATION, MOVE_LAVA_BURST, MOVE_PHOENIX_FLAMES, MOVE_STARFIRE
VOLTORB: MOVE_BLAST_WAVE, MOVE_CHAIN_LIGHTNING
VULPIX: MOVE_FLAME_SHOCK, MOVE_IMMOLATION_TRAP, MOVE_MOONFIRE
VULPIX_ALOLA: MOVE_FLAME_SHOCK, MOVE_MOONFIRE
WAILMER: MOVE_RIPTIDE
WAILORD: MOVE_BATTLE_SHOUT, MOVE_HEALING_WAVE
WALREIN: MOVE_FROST_NOVA, MOVE_HEALING_WAVE, MOVE_ICEBOUND_FORTITUDE, MOVE_REMORSELESS_WINTER
WEAVILE: MOVE_DISENGAGE, MOVE_ICE_LANCE, MOVE_OBLITERATE, MOVE_SUNDER_ARMOR
WEEDLE: MOVE_ARMY_OF_THE_DEAD, MOVE_CONCUSSIVE_SHOT
WEEZING: MOVE_BLAST_WAVE, MOVE_BLOOD_BOIL, MOVE_CHIMAERA_SHOT, MOVE_SNAKE_TRAP
WEEZING_GALAR: MOVE_BLOOD_BOIL, MOVE_CHIMAERA_SHOT, MOVE_SNAKE_TRAP
WHIMSICOTT: MOVE_REJUVENATION, MOVE_REPENTANCE, MOVE_SWIFTMEND, MOVE_WILD_GROWTH
WHISCASH: MOVE_EARTH_SHOCK
WHISMUR: MOVE_BATTLE_SHOUT, MOVE_HOWLING_BLAST
WOBBUFFET: MOVE_AMS, MOVE_ARCANE_BLAST, MOVE_ARCANE_ORB, MOVE_SPELL_REFLECT
WYNAUT: MOVE_AMS, MOVE_SPELL_REFLECT
WYRDEER: MOVE_CHALLENGE
YANMA: MOVE_CONCUSSIVE_SHOT
ZANGOOSE: MOVE_BLACKOUT_KICK, MOVE_DISENGAGE, MOVE_STORMSTRIKE, MOVE_VICTORY_RUSH
ZIGZAGOON: MOVE_DISENGAGE
ZOROARK: MOVE_DISENGAGE, MOVE_POLYMORPH
ZUBAT: MOVE_CONSUMPTION
```

### Fun pairings that made the cut

- Slaking + Obliterate: "Unga Bunga go BRRR" is literally the move description.
- Spinda + Keg Smash: the stumbling drunk panda-bear.
- Gyarados + Serpent Sting: sea serpent.
- Mr Rime + Polymorph: illusionist.
- Poliwrath + Polymorph: frog-themed, fits the polymorph-into-a-frog joke.
- Gulpin + Death Strike: eats everything.
- Munchlax + Death Strike: eats everything.
- Staravia + Starsurge: Star-named bird, starfall.
- Clefairy + Moonfire: moon Pokemon.
- Weezing + Blast Wave: boom gas.
- Electrode + Blast Wave: it explodes.
- Qwilfish + Arcane Missiles: spike barrage.
- Exeggcute + Army of Dead: egg swarm.
- Kangaskhan + Tiger Palm: martial mama.
- Snorlax + Repentance: sleeps, therefore sleeps others.
- Cradily + Marrowrend: fossil bones.
- Litten + Tiger Palm: actual tiger.

## Appendix A. Catchable species

Source: `src/data/wild_encounters.json` (Hoenn tables on maps reachable from Littleroot by warps/connections), gift/static scripts (`givemon`, `giveegg`, `setwildbattle` in `data/maps/*/scripts.inc` and `data/scripts`), then evolution/pre-evolution closure over level, stone, friendship and conditional-level methods.

Excluded on purpose:

- All Kanto and Sevii (FRLG) maps: no warp path from Hoenn exists except the Trade Center link map, so their wild tables and statics (Zapdos, Moltres, Articuno, Mewtwo, Snorlax, Lapras, fossils, Eevee, Hitmons, Game Corner prizes, Mt Ember, etc.) are not obtainable.
- Battle Pyramid and Battle Pike wild tables (Frontier facilities).
- Ticket/event islands with no normal warp (Navel Rock: Lugia, Ho-Oh; Birth Island: Deoxys; Southern Island: Latios, Latias; Faraway Island Mew is already a Petalburg Woods night encounter).
- Trade evolutions and Linking-Cord evolutions: `ITEM_LINKING_CORD` is not placed in any map, shop or script. Trade-only forms therefore appear only if they are in a wild table (e.g. Haunter yes, Gengar no; Machoke yes, Machamp no). Revisit if you add a Linking Cord.
- The eight class species (Death Knight, Mage, Warrior, Shaman, Druid, Monk, Paladin, Hunter lines): they come from Birch's lab but already own their custom moves, so they are left out of this plan (they have no `all_learnables.json` data for most classes anyway).
- Evolution stones are assumed obtainable (stone evolutions are counted). Moon/Sun/Shiny are the class spec stones.

560 entries; "where" shows the two busiest areas or the gift/static source, otherwise the evolution link.

- Abra (`ABRA`): Mirage Tower 1F, Route 116
- Aegislash (`AEGISLASH`): evolves from Doublade (Dusk Stone)
- Aggron (`AGGRON`): evolves from Lairon (Lv 42)
- Aipom (`AIPOM`): Altering Cave, Safari Zone Northeast
- Altaria (`ALTARIA`): Meteor Falls 1F 2R, Meteor Falls B1F 1R
- Amaura (`AMAURA`): Rusturf Tunnel, Shoal Cave Low Tide Inner Room
- Ambipom (`AMBIPOM`): evolves from Aipom (level-up (friendship/condition))
- Amoonguss (`AMOONGUSS`): evolves from Foongus (Lv 39)
- Ampharos (`AMPHAROS`): evolves from Flaaffy (Lv 30)
- Anorith (`ANORITH`): Fossil, Devon Corp
- Appletun (`APPLETUN`): evolves from Applin (Sweet Apple)
- Applin (`APPLIN`): Meteor Falls 1F 2R, Route 102
- Araquanid (`ARAQUANID`): evolves from Dewpider (Lv 22)
- Arboliva (`ARBOLIVA`): evolves from Dolliv (Lv 35)
- Arcanine (`ARCANINE`): evolves from Growlithe (Fire Stone)
- Arctibax (`ARCTIBAX`): evolves from Frigibax (Lv 35)
- Ariados (`ARIADOS`): evolves from Spinarak (Lv 22)
- Armaldo (`ARMALDO`): evolves from Anorith (Lv 40)
- Armarouge (`ARMAROUGE`): evolves from Charcadet (Auspicious Armor)
- Aromatisse (`AROMATISSE`): evolves from Spritzee (Sachet)
- Aron (`ARON`): Granite Cave B1F, Granite Cave B2F
- Audino (`AUDINO`): Route 116
- Aurorus (`AURORUS`): evolves from Amaura (Lv 39)
- Azumarill (`AZUMARILL`): evolves from Marill (Lv 18)
- Azurill (`AZURILL`): pre-evolution of Marill
- Bagon (`BAGON`): Meteor Falls B1F 2R, Meteor Falls 1F 1R
- Baltoy (`BALTOY`): Cave Of Origin Entrance, Route 111
- Banette (`BANETTE`): evolves from Shuppet (Lv 37)
- Barboach (`BARBOACH`): Route 111 (fish), Route 114 (fish)
- Bastiodon (`BASTIODON`): evolves from Shieldon (Lv 30)
- Baxcalibur (`BAXCALIBUR`): evolves from Arctibax (Lv 54)
- Bayleef (`BAYLEEF`): evolves from Chikorita (Lv 16)
- Beartic (`BEARTIC`): evolves from Cubchoo (Lv 37)
- Beautifly (`BEAUTIFLY`): evolves from Silcoon (Lv 10)
- Beedrill (`BEEDRILL`): evolves from Kakuna (Lv 10)
- Beldum (`BELDUM`): Granite Cave Stevens Room, Granite Cave B2F; Gift, Steven's house
- Bellibolt (`BELLIBOLT`): evolves from Tadbulb (Thunder Stone)
- Bellossom (`BELLOSSOM`): evolves from Gloom (Sun Stone)
- Bellsprout (`BELLSPROUT`): Petalburg Woods
- Bibarel (`BIBAREL`): evolves from Bidoof (Lv 15)
- Bidoof (`BIDOOF`): Route 103
- Blastoise (`BLASTOISE`): evolves from Wartortle (Lv 36)
- Blaziken (`BLAZIKEN`): evolves from Combusken (Lv 36)
- Blipbug (`BLIPBUG`): Route 101, Petalburg Woods
- Boldore (`BOLDORE`): evolves from Roggenrola (Lv 25)
- Bonsly (`BONSLY`): pre-evolution of Sudowoodo
- Brambleghast (`BRAMBLEGHAST`): Mt Pyre Summit, Meteor Falls B1F 2R
- Bramblin (`BRAMBLIN`): pre-evolution of Brambleghast
- Breloom (`BRELOOM`): evolves from Shroomish (Lv 23)
- Brionne (`BRIONNE`): evolves from Popplio (Lv 17)
- Bronzong (`BRONZONG`): evolves from Bronzor (Lv 33)
- Bronzor (`BRONZOR`): Granite Cave Stevens Room
- Budew (`BUDEW`): Route 117, Petalburg Woods
- Bulbasaur (`BULBASAUR`): Route 123, Safari Zone Northeast
- Butterfree (`BUTTERFREE`): evolves from Metapod (Lv 10)
- Cacnea (`CACNEA`): Route 102
- Cacturne (`CACTURNE`): evolves from Cacnea (Lv 32)
- Camerupt (`CAMERUPT`): evolves from Numel (Lv 33)
- Carkol (`CARKOL`): Route 111, Fiery Path
- Carracosta (`CARRACOSTA`): evolves from Tirtouga (Lv 37)
- Carvanha (`CARVANHA`): Route 119 (fish), Route 118 (fish)
- Cascoon (`CASCOON`): evolves from Wurmple (Lv 7)
- Castform (`CASTFORM`): Gift, Weather Institute
- Caterpie (`CATERPIE`): Route 101, Safari Zone Northwest
- Ceruledge (`CERULEDGE`): evolves from Charcadet (Malicious Armor)
- Cetitan (`CETITAN`): evolves from Cetoddle (Ice Stone)
- Cetoddle (`CETODDLE`): Route 112, Shoal Cave Low Tide Inner Room
- Chandelure (`CHANDELURE`): evolves from Lampent (Dusk Stone)
- Charcadet (`CHARCADET`): Magma Hideout 1F, Magma Hideout 2F 1R
- Charizard (`CHARIZARD`): evolves from Charmeleon (Lv 36)
- Charmander (`CHARMANDER`): pre-evolution of Charmeleon
- Charmeleon (`CHARMELEON`): Magma Hideout 4F
- Chatot (`CHATOT`): Mt Pyre 5F, Mt Pyre 6F
- Cherrim (`CHERRIM`): evolves from Cherubi (Lv 25)
- Cherubi (`CHERUBI`): Route 114, Route 117
- Chesnaught (`CHESNAUGHT`): evolves from Quilladin (Lv 36)
- Chespin (`CHESPIN`): Route 102
- Chikorita (`CHIKORITA`): Route 117, Route 120; Johto starter (Birch lab)
- Chimchar (`CHIMCHAR`): Magma Hideout 1F, Fiery Path
- Chinchou (`CHINCHOU`): Underwater Route126 (surf), Route 109 (fish)
- Chi Yu (`CHI_YU`): Fiery Path
- Clamperl (`CLAMPERL`): Underwater Route126 (surf), Underwater Route124 (surf)
- Clauncher (`CLAUNCHER`): Route 108 (surf), Route 127 (fish)
- Clawitzer (`CLAWITZER`): evolves from Clauncher (Lv 37)
- Claydol (`CLAYDOL`): evolves from Baltoy (Lv 36)
- Clefable (`CLEFABLE`): evolves from Clefairy (Moon Stone)
- Clefairy (`CLEFAIRY`): Route 116
- Cleffa (`CLEFFA`): pre-evolution of Clefairy
- Clodsire (`CLODSIRE`): Route 111, Route 120
- Cloyster (`CLOYSTER`): evolves from Shellder (Water Stone)
- Coalossal (`COALOSSAL`): evolves from Carkol (Lv 34)
- Combee (`COMBEE`): Route 104, Mt Pyre 2F
- Combusken (`COMBUSKEN`): evolves from Torchic (Lv 16)
- Comfey (`COMFEY`): Route 117, Verdanturf Town
- Corphish (`CORPHISH`): Route 102 (fish), Route 117 (fish)
- Corsola Galar (`CORSOLA_GALAR`): pre-evolution of Cursola
- Corviknight (`CORVIKNIGHT`): Meteor Falls B1F 2R, Victory Road B2F
- Corvisquire (`CORVISQUIRE`): evolves from Rookidee (Lv 18)
- Cottonee (`COTTONEE`): Route 116, Route 118
- Cradily (`CRADILY`): evolves from Lileep (Lv 40)
- Cranidos (`CRANIDOS`): Granite Cave 1F
- Crawdaunt (`CRAWDAUNT`): evolves from Corphish (Lv 30)
- Croagunk (`CROAGUNK`): Seafloor Cavern Room8, Route 112
- Crobat (`CROBAT`): evolves from Golbat (level-up (friendship/condition))
- Crocalor (`CROCALOR`): evolves from Fuecoco (Lv 16)
- Croconaw (`CROCONAW`): evolves from Totodile (Lv 18)
- Crustle (`CRUSTLE`): evolves from Dwebble (Lv 34)
- Cubchoo (`CUBCHOO`): Shoal Cave Low Tide Stairs Room, Route 113
- Cubone (`CUBONE`): Slateport City
- Cursola (`CURSOLA`): Seafloor Cavern Room1, Seafloor Cavern Room3
- Cyclizar (`CYCLIZAR`): Meteor Falls 1F 2R, Meteor Falls B1F 1R
- Cyndaquil (`CYNDAQUIL`): Johto starter (Birch lab)
- Darmanitan Galar (`DARMANITAN_GALAR`): evolves from Darumaka Galar (Ice Stone)
- Dartrix (`DARTRIX`): evolves from Rowlet (Lv 17)
- Darumaka Galar (`DARUMAKA_GALAR`): Rusturf Tunnel
- Decidueye (`DECIDUEYE`): evolves from Dartrix (Lv 34)
- Decidueye Hisui (`DECIDUEYE_HISUI`): evolves from Dartrix (Lv 36)
- Deino (`DEINO`): Granite Cave B2F, Route 101
- Dewpider (`DEWPIDER`): Route 105 (surf), Route 105 (fish)
- Dipplin (`DIPPLIN`): evolves from Applin (Syrupy Apple)
- Ditto (`DITTO`): Desert Underpass, Safari Zone Southeast
- Dodrio (`DODRIO`): evolves from Doduo (Lv 31)
- Doduo (`DODUO`): Route 117
- Dolliv (`DOLLIV`): evolves from Smoliv (Lv 25)
- Dondozo (`DONDOZO`): Route 125 (surf), Route 128 (surf)
- Donphan (`DONPHAN`): evolves from Phanpy (Lv 25)
- Dottler (`DOTTLER`): evolves from Blipbug (Lv 10)
- Doublade (`DOUBLADE`): Victory Road 1F, Victory Road B1F
- Dragalge (`DRAGALGE`): evolves from Skrelp (Lv 48)
- Dragapult (`DRAGAPULT`): evolves from Drakloak (Lv 60)
- Dragonair (`DRAGONAIR`): evolves from Dratini (Lv 30)
- Dragonite (`DRAGONITE`): evolves from Dragonair (Lv 55)
- Drakloak (`DRAKLOAK`): evolves from Dreepy (Lv 50)
- Drapion (`DRAPION`): evolves from Skorupi (Lv 40)
- Dratini (`DRATINI`): Meteor Falls 1F 1R
- Dreepy (`DREEPY`): Mirage Tower 4F, Route 103
- Drifblim (`DRIFBLIM`): Mt Pyre Summit, Seafloor Cavern Room5
- Drifloon (`DRIFLOON`): pre-evolution of Drifblim
- Drilbur (`DRILBUR`): pre-evolution of Excadrill
- Duosion (`DUOSION`): evolves from Solosis (Lv 32)
- Dusclops (`DUSCLOPS`): Route 113, Mt Pyre 1F
- Dusknoir (`DUSKNOIR`): evolves from Dusclops (Reaper Cloth)
- Duskull (`DUSKULL`): Mt Pyre 4F, Mt Pyre 5F
- Dustox (`DUSTOX`): evolves from Cascoon (Lv 10)
- Dwebble (`DWEBBLE`): Route 119, Seafloor Cavern Room2
- Eevee (`EEVEE`): Desert Underpass, Route 118
- Electrike (`ELECTRIKE`): Route 118, New Mauville Inside
- Electrode (`ELECTRODE`): Static, Aqua Hideout B1F
- Empoleon (`EMPOLEON`): Route 126 (fish), Route 128 (fish)
- Espeon (`ESPEON`): evolves from Eevee (level-up (friendship/condition))
- Excadrill (`EXCADRILL`): Meteor Falls Stevens Cave, Victory Road 1F
- Exeggcute (`EXEGGCUTE`): Route 102, Route 116
- Exeggutor (`EXEGGUTOR`): evolves from Exeggcute (Leaf Stone)
- Exeggutor Alola (`EXEGGUTOR_ALOLA`): evolves from Exeggcute (Leaf Stone)
- Exploud (`EXPLOUD`): evolves from Loudred (Lv 40)
- Falinks (`FALINKS`): Route 112, Victory Road B1F
- Farigiraf (`FARIGIRAF`): evolves from Girafarig (level-up (friendship/condition))
- Feebas (`FEEBAS`): Route 125 (fish), Route 127 (fish)
- Feraligatr (`FERALIGATR`): evolves from Croconaw (Lv 30)
- Ferroseed (`FERROSEED`): New Mauville Inside, New Mauville Entrance
- Ferrothorn (`FERROTHORN`): evolves from Ferroseed (Lv 40)
- Finizen (`FINIZEN`): Route 125 (fish), Route 126 (surf)
- Flaaffy (`FLAAFFY`): evolves from Mareep (Lv 15)
- Flapple (`FLAPPLE`): evolves from Applin (Tart Apple)
- Flareon (`FLAREON`): evolves from Eevee (Fire Stone)
- Fletchinder (`FLETCHINDER`): Route 112, Jagged Pass
- Fletchling (`FLETCHLING`): pre-evolution of Fletchinder
- Floragato (`FLORAGATO`): evolves from Sprigatito (Lv 16)
- Flygon (`FLYGON`): evolves from Vibrava (Lv 45)
- Foongus (`FOONGUS`): Route 104, Route 101
- Forretress (`FORRETRESS`): evolves from Pineco (Lv 31)
- Frigibax (`FRIGIBAX`): Jagged Pass, Shoal Cave Low Tide Lower Room
- Froakie (`FROAKIE`): Route 105 (fish), Route 106 (fish)
- Frogadier (`FROGADIER`): evolves from Froakie (Lv 16)
- Froslass (`FROSLASS`): evolves from Snorunt (Dawn Stone)
- Frosmoth (`FROSMOTH`): evolves from Snom (level-up (friendship/condition))
- Fuecoco (`FUECOCO`): pre-evolution of Crocalor
- Furret (`FURRET`): Route 102, Route 103
- Gabite (`GABITE`): evolves from Gible (Lv 24)
- Gallade (`GALLADE`): Meteor Falls B1F 2R, Mt Pyre Summit
- Galvantula (`GALVANTULA`): evolves from Joltik (Lv 36)
- Garchomp (`GARCHOMP`): evolves from Gabite (Lv 48)
- Gardevoir (`GARDEVOIR`): evolves from Kirlia (Lv 30)
- Garganacl (`GARGANACL`): evolves from Naclstack (Lv 38)
- Gastly (`GASTLY`): Petalburg Woods
- Geodude (`GEODUDE`): Route 111 (smash), Route 114 (smash)
- Geodude Alola (`GEODUDE_ALOLA`): Mauville City (smash)
- Gholdengo (`GHOLDENGO`): Seafloor Cavern Room1, Seafloor Cavern Room3
- Gible (`GIBLE`): Safari Zone North, Magma Hideout 2F 2R
- Gimmighoul (`GIMMIGHOUL`): pre-evolution of Gholdengo
- Girafarig (`GIRAFARIG`): Safari Zone South, Cave Of Origin Entrance
- Glaceon (`GLACEON`): evolves from Eevee (level-up (friendship/condition))
- Glalie (`GLALIE`): evolves from Snorunt (Lv 42)
- Gloom (`GLOOM`): evolves from Oddish (Lv 21)
- Gogoat (`GOGOAT`): Route 118, Route 119
- Golbat (`GOLBAT`): Victory Road B2F (surf), Victory Road 1F
- Goldeen (`GOLDEEN`): Safari Zone Southwest (fish), Safari Zone Northwest (fish)
- Golduck (`GOLDUCK`): Safari Zone Northwest (surf)
- Goodra (`GOODRA`): evolves from Sliggoo (Lv 50)
- Goodra Hisui (`GOODRA_HISUI`): evolves from Sliggoo Hisui (Lv 50)
- Goomy (`GOOMY`): Meteor Falls 1F 1R
- Gorebyss (`GOREBYSS`): evolves from Clamperl (Deep Sea Scale)
- Granbull (`GRANBULL`): evolves from Snubbull (Lv 23)
- Graveler (`GRAVELER`): Victory Road B1F (smash), Victory Road 1F
- Graveler Alola (`GRAVELER_ALOLA`): evolves from Geodude Alola (Lv 25)
- Greninja (`GRENINJA`): evolves from Frogadier (Lv 36)
- Grookey (`GROOKEY`): Route 114, Safari Zone Southwest
- Groudon (`GROUDON`): Static, Terra Cave
- Grovyle (`GROVYLE`): evolves from Treecko (Lv 16)
- Growlithe (`GROWLITHE`): Magma Hideout 1F, Magma Hideout 2F 1R
- Grumpig (`GRUMPIG`): evolves from Spoink (Lv 32)
- Gulpin (`GULPIN`): Oldale Town
- Gyarados (`GYARADOS`): Sootopolis City (fish)
- Hariyama (`HARIYAMA`): Victory Road 1F, Victory Road B1F
- Haunter (`HAUNTER`): Mt Pyre 1F, Mt Pyre 2F
- Heracross (`HERACROSS`): Victory Road 1F, Jagged Pass
- Hitmonchan (`HITMONCHAN`): evolves from Tyrogue (Lv 20)
- Hitmonlee (`HITMONLEE`): evolves from Tyrogue (Lv 20)
- Hitmontop (`HITMONTOP`): evolves from Tyrogue (Lv 20)
- Honchkrow (`HONCHKROW`): evolves from Murkrow (Dusk Stone)
- Honedge (`HONEDGE`): pre-evolution of Doublade
- Horsea (`HORSEA`): Route 105 (fish), Route 106 (surf)
- Houndoom (`HOUNDOOM`): evolves from Houndour (Lv 24)
- Houndour (`HOUNDOUR`): Altering Cave, Meteor Falls B1F 2R
- Huntail (`HUNTAIL`): evolves from Clamperl (Deep Sea Tooth)
- Hydrapple (`HYDRAPPLE`): evolves from Dipplin (level-up (friendship/condition))
- Hydreigon (`HYDREIGON`): evolves from Zweilous (Lv 64)
- Igglybuff (`IGGLYBUFF`): pre-evolution of Jigglypuff
- Incineroar (`INCINEROAR`): evolves from Torracat (Lv 34)
- Infernape (`INFERNAPE`): evolves from Monferno (Lv 36)
- Inkay (`INKAY`): pre-evolution of Malamar
- Ivysaur (`IVYSAUR`): evolves from Bulbasaur (Lv 16)
- Jigglypuff (`JIGGLYPUFF`): Route 116
- Jirachi (`JIRACHI`): Meteor Falls B1F 2R
- Jolteon (`JOLTEON`): evolves from Eevee (Thunder Stone)
- Joltik (`JOLTIK`): New Mauville Inside, New Mauville Entrance
- Jynx (`JYNX`): evolves from Smoochum (Lv 30)
- Kadabra (`KADABRA`): Cave Of Origin Entrance, Cave Of Origin 1F
- Kakuna (`KAKUNA`): evolves from Weedle (Lv 7)
- Kangaskhan (`KANGASKHAN`): Safari Zone Southeast, Safari Zone Northeast
- Kecleon (`KECLEON`): Static, Route 120 / kecleon.inc
- Kingdra (`KINGDRA`): evolves from Seadra (Dragon Scale)
- Kingler (`KINGLER`): evolves from Krabby (Lv 28)
- Kirlia (`KIRLIA`): evolves from Ralts (Lv 20)
- Klawf (`KLAWF`): Mauville City (smash)
- Kleavor (`KLEAVOR`): Victory Road 1F, Seafloor Cavern Room1
- Klefki (`KLEFKI`): Mt Pyre 1F, Mt Pyre 4F
- Koffing (`KOFFING`): Fiery Path
- Krabby (`KRABBY`): Route 104, Route 107 (fish)
- Krokorok (`KROKOROK`): evolves from Sandile (Lv 29)
- Krookodile (`KROOKODILE`): evolves from Krokorok (Lv 40)
- Kyogre (`KYOGRE`): Static, Marine Cave
- Lairon (`LAIRON`): evolves from Aron (Lv 32)
- Lampent (`LAMPENT`): evolves from Litwick (Lv 41)
- Landorus (`LANDORUS`): Route 111
- Lanturn (`LANTURN`): evolves from Chinchou (Lv 27)
- Lapras (`LAPRAS`): Route 124 (fish), Route 108 (fish)
- Larvesta (`LARVESTA`): Safari Zone Northeast, Safari Zone Southeast
- Larvitar (`LARVITAR`): Route 111, Petalburg Woods
- Leafeon (`LEAFEON`): evolves from Eevee (level-up (friendship/condition))
- Lileep (`LILEEP`): Fossil, Devon Corp
- Linoone (`LINOONE`): Route 119, Route 118
- Litten (`LITTEN`): pre-evolution of Torracat
- Litwick (`LITWICK`): Mt Pyre 4F, Route 110
- Lombre (`LOMBRE`): Route 114, Route 109 (fish)
- Lotad (`LOTAD`): Route 104, Route 114
- Loudred (`LOUDRED`): evolves from Whismur (Lv 20)
- Lucario (`LUCARIO`): evolves from Riolu (level-up (friendship/condition))
- Ludicolo (`LUDICOLO`): evolves from Lombre (Water Stone)
- Lunatone (`LUNATONE`): Route 115, Safari Zone Northwest
- Luxio (`LUXIO`): evolves from Shinx (Lv 15)
- Luxray (`LUXRAY`): evolves from Luxio (Lv 30)
- Lycanroc Midday (`LYCANROC_MIDDAY`): evolves from Rockruff (Lv 25)
- Lycanroc Midnight (`LYCANROC_MIDNIGHT`): evolves from Rockruff (Lv 25)
- Machoke (`MACHOKE`): evolves from Machop (Lv 28)
- Machop (`MACHOP`): Jagged Pass, Dewford Town
- Magby (`MAGBY`): Route 110
- Magcargo (`MAGCARGO`): evolves from Slugma (Lv 38)
- Magikarp (`MAGIKARP`): Route 104 (fish), Sootopolis City (fish)
- Magmar (`MAGMAR`): evolves from Magby (Lv 30)
- Magmortar (`MAGMORTAR`): evolves from Magmar (Magmarizer)
- Magnemite (`MAGNEMITE`): Granite Cave 1F, New Mauville Inside
- Magneton (`MAGNETON`): evolves from Magnemite (Lv 30)
- Magnezone (`MAGNEZONE`): evolves from Magneton (level-up (friendship/condition))
- Makuhita (`MAKUHITA`): Granite Cave 1F, Jagged Pass
- Malamar (`MALAMAR`): Seafloor Cavern Room2, Sky Pillar 3F
- Mamoswine (`MAMOSWINE`): evolves from Piloswine (level-up (friendship/condition))
- Manectric (`MANECTRIC`): evolves from Electrike (Lv 26)
- Mantine (`MANTINE`): evolves from Mantyke (level-up (friendship/condition))
- Mantyke (`MANTYKE`): Route 109 (surf), Route 126 (fish)
- Mareep (`MAREEP`): Altering Cave, New Mauville Entrance
- Marill (`MARILL`): Petalburg City (surf), Route 102 (surf)
- Marowak (`MAROWAK`): evolves from Cubone (Lv 28)
- Marowak Alola (`MAROWAK_ALOLA`): evolves from Cubone (Lv 28)
- Marshtomp (`MARSHTOMP`): evolves from Mudkip (Lv 16)
- Masquerain (`MASQUERAIN`): evolves from Surskit (Lv 22)
- Maushold (`MAUSHOLD`): evolves from Tandemaus (level_battle_only)
- Mawile (`MAWILE`): Granite Cave Stevens Room, Meteor Falls Stevens Cave
- Medicham (`MEDICHAM`): evolves from Meditite (Lv 37)
- Meditite (`MEDITITE`): Cave Of Origin 1F, Route 112
- Meowscarada (`MEOWSCARADA`): evolves from Floragato (Lv 36)
- Metagross (`METAGROSS`): evolves from Metang (Lv 45)
- Metang (`METANG`): evolves from Beldum (Lv 20)
- Metapod (`METAPOD`): evolves from Caterpie (Lv 7)
- Mew (`MEW`): Petalburg Woods
- Mightyena (`MIGHTYENA`): Route 120, Route 121
- Milotic (`MILOTIC`): evolves from Feebas (level-up (friendship/condition))
- Mime Jr. (`MIME_JR`): Route 116, Route 115
- Misdreavus (`MISDREAVUS`): Route 116
- Mismagius (`MISMAGIUS`): evolves from Misdreavus (Dusk Stone)
- Monferno (`MONFERNO`): evolves from Chimchar (Lv 14)
- Mr. Mime (`MR_MIME`): evolves from Mime Jr (level-up (friendship/condition))
- Mr. Mime Galar (`MR_MIME_GALAR`): evolves from Mime Jr (level-up (friendship/condition))
- Mr Rime (`MR_RIME`): Route 111, Sky Pillar 1F
- Mudbray (`MUDBRAY`): pre-evolution of Mudsdale
- Mudkip (`MUDKIP`): Starter (Birch)
- Mudsdale (`MUDSDALE`): Victory Road 1F, Victory Road B1F
- Munchlax (`MUNCHLAX`): pre-evolution of Snorlax
- Murkrow (`MURKROW`): Petalburg Woods
- Nacli (`NACLI`): Granite Cave 1F, Meteor Falls 1F 1R
- Naclstack (`NACLSTACK`): evolves from Nacli (Lv 24)
- Nidoking (`NIDOKING`): evolves from Nidorino (Moon Stone)
- Nidoqueen (`NIDOQUEEN`): evolves from Nidorina (Moon Stone)
- Nidoran F (`NIDORAN_F`): Oldale Town
- Nidoran M (`NIDORAN_M`): Oldale Town
- Nidorina (`NIDORINA`): evolves from Nidoran F (Lv 16)
- Nidorino (`NIDORINO`): evolves from Nidoran M (Lv 16)
- Nincada (`NINCADA`): Route 119, Route 110
- Ninetales (`NINETALES`): evolves from Vulpix (Fire Stone)
- Ninetales Alola (`NINETALES_ALOLA`): evolves from Vulpix Alola (Ice Stone)
- Ninjask (`NINJASK`): evolves from Nincada (Lv 20)
- Nosepass (`NOSEPASS`): Jagged Pass, Shoal Cave Low Tide Inner Room
- Numel (`NUMEL`): Route 112, Fiery Path
- Nuzleaf (`NUZLEAF`): evolves from Seedot (Lv 14)
- Octillery (`OCTILLERY`): Safari Zone Southeast (fish)
- Oddish (`ODDISH`): Safari Zone South, Safari Zone Southwest
- Orbeetle (`ORBEETLE`): evolves from Dottler (Lv 30)
- Oricorio (`ORICORIO`): Mt Pyre 3F, Sky Pillar 3F
- Overqwil (`OVERQWIL`): evolves from Qwilfish Hisui (level-up (friendship/condition))
- Pachirisu (`PACHIRISU`): New Mauville Entrance, Route 118
- Palafin (`PALAFIN`): evolves from Finizen (Lv 38)
- Palpitoad (`PALPITOAD`): evolves from Tympole (Lv 25)
- Pelipper (`PELIPPER`): Route 103 (surf), Route 104 (surf)
- Phanpy (`PHANPY`): Safari Zone North, Route 101
- Pichu (`PICHU`): Egg gift (gift_pichu)
- Pikachu (`PIKACHU`): Route 118, New Mauville Inside
- Piloswine (`PILOSWINE`): evolves from Swinub (Lv 33)
- Pineco (`PINECO`): Altering Cave, Route 101
- Piplup (`PIPLUP`): pre-evolution of Prinplup
- Plusle (`PLUSLE`): New Mauville Inside, New Mauville Entrance
- Politoed (`POLITOED`): evolves from Poliwhirl (Kings Rock)
- Poliwag (`POLIWAG`): Route 105 (fish), Route 124 (fish)
- Poliwhirl (`POLIWHIRL`): evolves from Poliwag (Lv 25)
- Poliwrath (`POLIWRATH`): evolves from Poliwhirl (Water Stone)
- Poltchageist (`POLTCHAGEIST`): Route 118, Mt Pyre 5F
- Poochyena (`POOCHYENA`): Route 120, Route 121
- Popplio (`POPPLIO`): Route 115 (fish)
- Primarina (`PRIMARINA`): Route 125 (fish), Route 126 (fish)
- Prinplup (`PRINPLUP`): evolves from Piplup (Lv 16)
- Probopass (`PROBOPASS`): evolves from Nosepass (level-up (friendship/condition))
- Psyduck (`PSYDUCK`): Safari Zone Southwest (surf), Safari Zone Northwest (surf)
- Pupitar (`PUPITAR`): evolves from Larvitar (Lv 30)
- Quagsire (`QUAGSIRE`): Safari Zone Southeast (surf)
- Quaquaval (`QUAQUAVAL`): evolves from Quaxwell (Lv 36)
- Quaxly (`QUAXLY`): pre-evolution of Quaxwell
- Quaxwell (`QUAXWELL`): Route 124 (surf), Route 124 (fish)
- Quilava (`QUILAVA`): evolves from Cyndaquil (Lv 14)
- Quilladin (`QUILLADIN`): Safari Zone South, Route 114
- Qwilfish (`QWILFISH`): Route 124 (fish), Route 108 (surf)
- Qwilfish Hisui (`QWILFISH_HISUI`): Slateport City (fish)
- Raichu (`RAICHU`): evolves from Pikachu (Thunder Stone)
- Raichu Alola (`RAICHU_ALOLA`): evolves from Pikachu (Thunder Stone)
- Ralts (`RALTS`): Route 116, Route 102
- Rampardos (`RAMPARDOS`): evolves from Cranidos (Lv 30)
- Raticate Alola (`RATICATE_ALOLA`): evolves from Rattata Alola (Lv 20)
- Rattata Alola (`RATTATA_ALOLA`): Granite Cave B2F
- Rayquaza (`RAYQUAZA`): Static, Sky Pillar
- Regice (`REGICE`): Static, Island Cave
- Regirock (`REGIROCK`): Static, Desert Ruins
- Registeel (`REGISTEEL`): Static, Ancient Tomb
- Relicanth (`RELICANTH`): Underwater Route126 (surf), Underwater Route124 (surf)
- Remoraid (`REMORAID`): Safari Zone Southeast (fish), Route 125 (fish)
- Reuniclus (`REUNICLUS`): evolves from Duosion (Lv 41)
- Rhydon (`RHYDON`): evolves from Rhyhorn (Lv 42)
- Rhyhorn (`RHYHORN`): Safari Zone Northwest, Mauville City (smash)
- Rhyperior (`RHYPERIOR`): evolves from Rhydon (Protector)
- Rillaboom (`RILLABOOM`): evolves from Thwackey (Lv 35)
- Riolu (`RIOLU`): Victory Road B1F, Victory Road B2F
- Rockruff (`ROCKRUFF`): Route 103
- Roggenrola (`ROGGENROLA`): Mauville City (smash)
- Rolycoly (`ROLYCOLY`): pre-evolution of Carkol
- Rookidee (`ROOKIDEE`): pre-evolution of Corvisquire
- Roselia (`ROSELIA`): Route 110, Mt Pyre 1F
- Roserade (`ROSERADE`): evolves from Roselia (Shiny Stone)
- Rowlet (`ROWLET`): Dewford Town
- Sableye (`SABLEYE`): Granite Cave B1F, Sky Pillar 1F
- Salamence (`SALAMENCE`): evolves from Shelgon (Lv 50)
- Salandit (`SALANDIT`): Oldale Town
- Salazzle (`SALAZZLE`): Route 113, Jagged Pass
- Sandile (`SANDILE`): Granite Cave B2F, Route 113
- Sandshrew (`SANDSHREW`): Route 111, Mirage Tower 1F
- Sandshrew Alola (`SANDSHREW_ALOLA`): Rusturf Tunnel, Granite Cave Stevens Room
- Sandslash (`SANDSLASH`): evolves from Sandshrew (Lv 22)
- Sandslash Alola (`SANDSLASH_ALOLA`): evolves from Sandshrew Alola (Ice Stone)
- Sceptile (`SCEPTILE`): evolves from Grovyle (Lv 36)
- Scizor (`SCIZOR`): evolves from Scyther (Metal Coat)
- Scrafty (`SCRAFTY`): evolves from Scraggy (Lv 39)
- Scraggy (`SCRAGGY`): Granite Cave B2F, Seafloor Cavern Room5
- Scyther (`SCYTHER`): Route 121, Mt Pyre Exterior
- Seadra (`SEADRA`): evolves from Horsea (Lv 32)
- Seaking (`SEAKING`): Safari Zone Southwest (fish), Safari Zone Northwest (fish)
- Sealeo (`SEALEO`): evolves from Spheal (Lv 32)
- Seedot (`SEEDOT`): Route 104
- Seismitoad (`SEISMITOAD`): evolves from Palpitoad (Lv 36)
- Sentret (`SENTRET`): pre-evolution of Furret
- Seviper (`SEVIPER`): Route 112, Route 119
- Sharpedo (`SHARPEDO`): Route 103 (fish), Route 118 (fish)
- Shelgon (`SHELGON`): evolves from Bagon (Lv 30)
- Shellder (`SHELLDER`): Route 104 (fish), Route 107 (fish)
- Shellos (`SHELLOS`): Slateport City
- Shieldon (`SHIELDON`): Granite Cave 1F
- Shiftry (`SHIFTRY`): evolves from Nuzleaf (Leaf Stone)
- Shinx (`SHINX`): Route 103, New Mauville Inside
- Shroomish (`SHROOMISH`): Petalburg Woods, Route 117
- Shuckle (`SHUCKLE`): Altering Cave, Safari Zone Northeast (smash)
- Shuppet (`SHUPPET`): Mt Pyre 1F, Mt Pyre 2F
- Silcoon (`SILCOON`): evolves from Wurmple (Lv 7)
- Skarmory (`SKARMORY`): Route 113, Meteor Falls B1F 2R
- Skeledirge (`SKELEDIRGE`): Victory Road 1F, Seafloor Cavern Room1
- Skiddo (`SKIDDO`): pre-evolution of Gogoat
- Skorupi (`SKORUPI`): Safari Zone South, Route 120
- Skrelp (`SKRELP`): Route 106 (fish)
- Slaking (`SLAKING`): evolves from Vigoroth (Lv 36)
- Slakoth (`SLAKOTH`): Petalburg Woods, Route 115
- Sliggoo (`SLIGGOO`): evolves from Goomy (Lv 40)
- Sliggoo Hisui (`SLIGGOO_HISUI`): evolves from Goomy (Lv 40)
- Slowbro (`SLOWBRO`): evolves from Slowpoke (Lv 37)
- Slowbro Galar (`SLOWBRO_GALAR`): evolves from Slowpoke Galar (Galarica Cuff)
- Slowking (`SLOWKING`): evolves from Slowpoke (Kings Rock)
- Slowking Galar (`SLOWKING_GALAR`): evolves from Slowpoke Galar (Galarica Wreath)
- Slowpoke (`SLOWPOKE`): Route 125 (surf), Route 126 (fish)
- Slowpoke Galar (`SLOWPOKE_GALAR`): Granite Cave B1F
- Slugma (`SLUGMA`): Route 113, Magma Hideout 4F
- Smeargle (`SMEARGLE`): Artisan Cave B1F, Artisan Cave 1F
- Smoliv (`SMOLIV`): Route 102
- Smoochum (`SMOOCHUM`): Rusturf Tunnel
- Sneasel (`SNEASEL`): Rusturf Tunnel, Route 114
- Sneasel Hisui (`SNEASEL_HISUI`): pre-evolution of Sneasler
- Sneasler (`SNEASLER`): Mt Pyre Summit, Seafloor Cavern Room4
- Snom (`SNOM`): Shoal Cave Low Tide Entrance Room, Route 101
- Snorlax (`SNORLAX`): Safari Zone Southeast, Safari Zone Northeast
- Snorunt (`SNORUNT`): Shoal Cave Low Tide Lower Room, Shoal Cave Low Tide Inner Room
- Snubbull (`SNUBBULL`): Mt Pyre 2F, Mt Pyre 1F
- Solosis (`SOLOSIS`): Victory Road B2F, Route 111
- Solrock (`SOLROCK`): Meteor Falls B1F 2R (surf), Meteor Falls 1F 1R (surf)
- Spheal (`SPHEAL`): Rusturf Tunnel, Shoal Cave Low Tide Inner Room
- Spinarak (`SPINARAK`): Mt Pyre 1F, Safari Zone North
- Spinda (`SPINDA`): Route 113
- Spoink (`SPOINK`): Granite Cave Stevens Room, Mirage Tower 1F
- Sprigatito (`SPRIGATITO`): Route 114, Route 117
- Spritzee (`SPRITZEE`): Mt Pyre 3F, Mt Pyre 1F
- Squirtle (`SQUIRTLE`): Route 124 (surf), Route 124 (fish)
- Stantler (`STANTLER`): Altering Cave
- Staraptor (`STARAPTOR`): evolves from Staravia (Lv 34)
- Staravia (`STARAVIA`): Meteor Falls Stevens Cave, Route 114
- Starly (`STARLY`): Route 104
- Stunfisk Galar (`STUNFISK_GALAR`): Slateport City
- Sudowoodo (`SUDOWOODO`): Static, Battle Frontier outside
- Sunflora (`SUNFLORA`): evolves from Sunkern (Sun Stone)
- Sunkern (`SUNKERN`): Safari Zone Southeast
- Surskit (`SURSKIT`): Route 104
- Swablu (`SWABLU`): Route 114, Route 115
- Swalot (`SWALOT`): evolves from Gulpin (Lv 26)
- Swampert (`SWAMPERT`): evolves from Marshtomp (Lv 36)
- Swellow (`SWELLOW`): evolves from Taillow (Lv 22)
- Swinub (`SWINUB`): Rusturf Tunnel
- Swoobat (`SWOOBAT`): evolves from Woobat (level-up (friendship/condition))
- Sylveon (`SYLVEON`): evolves from Eevee (level-up (friendship/condition))
- Tadbulb (`TADBULB`): New Mauville Entrance, Route 112
- Taillow (`TAILLOW`): Route 104
- Talonflame (`TALONFLAME`): evolves from Fletchinder (Lv 35)
- Tandemaus (`TANDEMAUS`): Safari Zone South, Route 115
- Tatsugiri (`TATSUGIRI`): Meteor Falls B1F 2R, Meteor Falls B1F 1R
- Teddiursa (`TEDDIURSA`): Altering Cave, Safari Zone Northeast
- Tentacool (`TENTACOOL`): Abandoned Ship Rooms B1F (fish), Abandoned Ship Hidden Floor Corridors (fish)
- Tentacruel (`TENTACRUEL`): Abandoned Ship Rooms B1F (fish), Abandoned Ship Hidden Floor Corridors (fish)
- Throh (`THROH`): Victory Road B1F, Victory Road B2F
- Thundurus (`THUNDURUS`): Route 118
- Thwackey (`THWACKEY`): evolves from Grookey (Lv 16)
- Tinkatink (`TINKATINK`): Route 116, Route 113
- Tinkaton (`TINKATON`): evolves from Tinkatuff (Lv 38)
- Tinkatuff (`TINKATUFF`): evolves from Tinkatink (Lv 24)
- Tirtouga (`TIRTOUGA`): Route 124 (fish), Route 108 (fish)
- Toedscool (`TOEDSCOOL`): Route 102, Route 118
- Toedscruel (`TOEDSCRUEL`): evolves from Toedscool (Lv 30)
- Togedemaru (`TOGEDEMARU`): Granite Cave B1F, Route 118
- Togekiss (`TOGEKISS`): evolves from Togetic (Shiny Stone)
- Togepi (`TOGEPI`): Route 115
- Togetic (`TOGETIC`): evolves from Togepi (level-up (friendship/condition))
- Torchic (`TORCHIC`): Starter (Birch)
- Torkoal (`TORKOAL`): Magma Hideout 1F, Magma Hideout 2F 1R
- Tornadus (`TORNADUS`): Route 113
- Torracat (`TORRACAT`): Route 110, Fiery Path
- Totodile (`TOTODILE`): Route 105 (surf), Route 105 (fish); Johto starter (Birch lab)
- Toxicroak (`TOXICROAK`): evolves from Croagunk (Lv 37)
- Trapinch (`TRAPINCH`): Route 111, Magma Hideout 3F 1R
- Treecko (`TREECKO`): Starter (Birch)
- Tympole (`TYMPOLE`): Slateport City
- Typhlosion (`TYPHLOSION`): evolves from Quilava (Lv 36)
- Typhlosion Hisui (`TYPHLOSION_HISUI`): evolves from Quilava (Lv 36)
- Tyranitar (`TYRANITAR`): evolves from Pupitar (Lv 55)
- Tyrogue (`TYROGUE`): Route 103, Dewford Town
- Umbreon (`UMBREON`): evolves from Eevee (level-up (friendship/condition))
- Unown (`UNOWN`): Mirage Tower 1F, Mirage Tower 2F
- Ursaluna (`URSALUNA`): evolves from Ursaring (Peat Block)
- Ursaring (`URSARING`): evolves from Teddiursa (Lv 30)
- Vanillish (`VANILLISH`): evolves from Vanillite (Lv 35)
- Vanillite (`VANILLITE`): Rusturf Tunnel
- Vanilluxe (`VANILLUXE`): evolves from Vanillish (Lv 47)
- Vaporeon (`VAPOREON`): evolves from Eevee (Water Stone)
- Venomoth (`VENOMOTH`): evolves from Venonat (Lv 31)
- Venonat (`VENONAT`): Route 101, Route 121
- Venusaur (`VENUSAUR`): evolves from Ivysaur (Lv 32)
- Vespiquen (`VESPIQUEN`): evolves from Combee (Lv 21)
- Vibrava (`VIBRAVA`): evolves from Trapinch (Lv 35)
- Victreebel (`VICTREEBEL`): evolves from Weepinbell (Leaf Stone)
- Vigoroth (`VIGOROTH`): evolves from Slakoth (Lv 18)
- Vileplume (`VILEPLUME`): evolves from Gloom (Leaf Stone)
- Volcarona (`VOLCARONA`): evolves from Larvesta (Lv 59)
- Voltorb (`VOLTORB`): New Mauville Inside, New Mauville Entrance; Static, New Mauville
- Vulpix (`VULPIX`): Route 110, Mt Pyre Exterior
- Vulpix Alola (`VULPIX_ALOLA`): Rusturf Tunnel
- Wailmer (`WAILMER`): Route 110 (fish), Route 115 (fish)
- Wailord (`WAILORD`): Route 129 (surf)
- Walrein (`WALREIN`): evolves from Sealeo (Lv 44)
- Wartortle (`WARTORTLE`): evolves from Squirtle (Lv 16)
- Weavile (`WEAVILE`): evolves from Sneasel (level-up (friendship/condition))
- Weedle (`WEEDLE`): Route 104, Route 117
- Weepinbell (`WEEPINBELL`): evolves from Bellsprout (Lv 21)
- Weezing (`WEEZING`): evolves from Koffing (Lv 35)
- Weezing Galar (`WEEZING_GALAR`): evolves from Koffing (Lv 35)
- Whimsicott (`WHIMSICOTT`): evolves from Cottonee (Sun Stone)
- Whiscash (`WHISCASH`): Meteor Falls B1F 2R (fish), Victory Road B2F (fish)
- Whismur (`WHISMUR`): Desert Underpass
- Wigglytuff (`WIGGLYTUFF`): evolves from Jigglypuff (Moon Stone)
- Wingull (`WINGULL`): Route 104, Route 104 (surf)
- Wobbuffet (`WOBBUFFET`): evolves from Wynaut (Lv 15)
- Woobat (`WOOBAT`): Route 111, Granite Cave B1F
- Wooper (`WOOPER`): Route 103 (fish), Route 108 (fish)
- Wooper Paldea (`WOOPER_PALDEA`): Granite Cave 1F, Oldale Town
- Wurmple (`WURMPLE`): Route 101, Petalburg Woods
- Wynaut (`WYNAUT`): Route 130; Egg, Lavaridge
- Wyrdeer (`WYRDEER`): evolves from Stantler (level-up (friendship/condition))
- Yanma (`YANMA`): Mt Pyre 1F, Safari Zone South
- Zangoose (`ZANGOOSE`): Route 113, Route 121
- Zigzagoon (`ZIGZAGOON`): Route 118, Route 119
- Zoroark (`ZOROARK`): Mt Pyre Summit, Seafloor Cavern Room2
- Zorua (`ZORUA`): pre-evolution of Zoroark
- Zubat (`ZUBAT`): Altering Cave, Cave Of Origin Unused Ruby Sapphire Map1
- Zweilous (`ZWEILOUS`): evolves from Deino (Lv 50)

## Implementation notes

### Where teachable learnsets live

- `src/data/pokemon/teachable_learnsets.h` is **generated and gitignored** (`.gitignore` line 53). Do not edit it. `P_LEARNSET_HELPER_TEACHABLE` is TRUE (`include/config/pokemon.h`), so the Makefile rule (`Makefile` line ~553) runs `tools/learnset_helpers/make_teachables.py` whenever its inputs change.
- A move is teachable to a species when it is (a) a TM/HM in `include/constants/tms_hms.h` (or a tutor move found in `data/**/*.inc`, or in `special_movesets.json` `extraTutors`) **and** (b) listed for that species in **`src/data/pokemon/all_learnables.json`** (plus the universal moves in `src/data/pokemon/special_movesets.json`). `P_TM_LITERACY` is `GEN_LATEST`, so TM-illiterate species get the same rule.
- **So the file to edit is `src/data/pokemon/all_learnables.json`** (tracked). Format: one top-level key per teachable-learnset name, upper snake case of `s<Name>TeachableLearnset` (`WEEZING_GALAR`, `MR_MIME_GALAR`, `DARMANITAN_GALAR`, `ORICORIO`), value is a sorted array of `"MOVE_X"` strings. Add each new move string to the array of every key in section 4. Forms that share a key (Oricorio, Maushold, Gimmighoul) share the entry.
- Species rows come from `.teachableLearnset = sXTeachableLearnset` in `src/data/pokemon/species_info/gen_*_families.h` (and `species_info.h` for class species). `.teachingType` (`TM_ILLITERATE` etc.) is read by `tools/learnset_helpers/make_teaching_types.py` into `tools/learnset_helpers/build/all_teaching_types.json`.
- A merge script is trivial: parse the code block in section 4 and append to each key, `json.dump(..., indent=2)` with sorted lists (the file is 2-space indented, sorted arrays).
- **Risk to check first (blocker for regeneration):** `all_learnables.json` has no keys for `DRUID`, `HUNTER`, `MONK`, `PALADIN`, `SHAMAN`, `WARRIOR` (only `DEATHKNIGHT` and `MAGE`, per `wow-docs/README.md`), yet the current generated header defines `sDruidTeachableLearnset` etc. and `species_info.h` uses them. `make_teachables.py` does `all_learnables[species_upper]`, so a regeneration that rebuilds the teaching-types list from `species_info.h` will `KeyError`. Also `tools/learnset_helpers/build/all_teaching_types.json` is stale (Nov 15, only Deathknight/Mage). Add those six keys (copy the arrays currently in the header) in the same commit, and test a regeneration in a scratch copy first.
- Level-up learnsets (`src/data/pokemon/level_up_learnsets/gen_9.h`) are not involved; TMs should not be added there.

### Adding the TM numbers and items

- TM list: `FOREACH_TM(F)` in `include/constants/tms_hms.h`. Currently 50 entries (TM01-TM50, ending `F(OVERHEAT)`). Append `F(ICE_LANCE) \` etc. after it (keep the backslashes; last entry has none). Order = TM number: the 51st entry is TM51. Each `F(X)` needs `MOVE_X` to exist.
- Items: `include/constants/items.h` already reserves `ITEM_TM01`..`ITEM_TM100` (582-681) and builds `ITEM_TM_<MOVE>` aliases from `FOREACH_TM`. `src/data/items.h` already has placeholder entries `[ITEM_TM51]` .. `[ITEM_TM100]` with name "TMnn" and description `"?????"` / `// Todo`. Replace the description (and price if wanted) in the entry for each number used; leave the rest. TM icons/palettes are chosen automatically from the move type (`src/item_icon.c`).
- Max new TMs without touching constants: **50** (TM51-TM100). More would need new ITEM ids and shifting HM ids (not recommended).
- Bag: `BAG_TMHM_COUNT` is 64 (`include/constants/global.h`); 50 TMs + 8 HMs already use 58 slots. Adding more than 6 TMs risks a full TM pocket for a player who owns everything. Raising it changes the SaveBlock1 layout (4 B per slot, `include/global.h` `bag.TMsHMs`), and `wow-docs/design/memory-budget.md` says SaveBlock1 has only about 300 B spare, so a bump to 80 slots (+64 B) is affordable but breaks old saves.
- `I_REUSABLE_TMS` is TRUE, so each Azerite purchase is a permanent TM; the test NPC SUPPLIES (`data/scripts/gjt_test_warp.inc`) already hands out TM01-TM100, so new TMs show up there automatically.
- Name-length: item names are fixed "TMnn", move display names come from `moves_info.h` (already shortened for the 12-char limit).
- Birch turn-in script: no new data files needed; a menu plus `giveitem ITEM_TM_<MOVE>` branch in the Birch lab script (`data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`), with a sliver check and `removeitem`; `data/scripts/gjt_spec_stone.inc` shows the repo's dynmultipush menu pattern. Reserve moves can be added later without touching any species data except `all_learnables.json`.

### Suggested first wave (about 14 TMs, one per class flavor)

Ice Lance, Blast Wave, Arcane Missiles, Polymorph, Howling Blast, Marrowrend, Consumption, Lightning Bolt, Healing Wave, Moonfire (after fixing its power), Keg Smash, Holy Shock, Serpent Sting, Chimaera Shot. This keeps one or two of each class on the list and leaves TM65+ free for later waves.
