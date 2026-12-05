# Game modes (Adventure vs Quality of Life)

Chosen once on first entering the player's house (data/scripts/gjt_mode.inc). Flag: FLAG_GJT_QOL_MODE (0x30), set = QoL.

| | Adventure | Quality of Life |
|---|---|---|
| Exp | only battlers (+ held Exp. Share) | whole party (IsGen6ExpShareEnabled returns the flag) |
| Exp. Share | regular held item | regular held item (redundant) |
| Rare Candy | normal | infinite (done v0.1.99) |
| Repel | normal | infinite (done v0.1.99) |
| Move relearning | Fallarbor tutor, 1000 yen per move (done v0.1.99) | free (Fallarbor tutor, free) |

Stages: 1 flag+prompt+Exp (done v0.1.98), 2 infinite candy/repel, 3 paid relearner NPC.
