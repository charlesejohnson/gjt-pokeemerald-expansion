# Game modes (Adventure vs Quality of Life)

Chosen once on first entering the player's house (data/scripts/gjt_mode.inc). Flag: FLAG_GJT_QOL_MODE (0x30), set = QoL.

| | Adventure | Quality of Life |
|---|---|---|
| Exp | only battlers (+ held Exp. Share) | whole party (IsGen6ExpShareEnabled returns the flag) |
| Exp. Share | regular held item | regular held item (redundant) |
| Rare Candy / Repel | normal items | plus key items Infinite Candy and Infinite Repel (toggle, FLAG_GJT_INFINITE_REPEL 0x31) |
| Move Relearner | key item, free, everyone | same |

Implemented v0.1.98 to v0.1.100.

## Battle style (v0.1.114)
Second question after the mode choice: Mixed (default, as designed) or Doubles. Doubles sets `FLAG_GJT_DOUBLES_MODE` (0x33) and forces double battles for every trainer with 2+ Pokemon while the player has 2 usable mons (including rematches). Singles-only is intentionally not offered. Balance was not tuned for it.
