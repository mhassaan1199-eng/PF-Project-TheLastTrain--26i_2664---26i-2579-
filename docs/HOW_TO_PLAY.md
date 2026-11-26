# How to Play - The Last Train

1. Start the game and type the floor (1-5) and room (1-4) where you want to begin. **F1-R2 is a good start** (the Master Key is there).
2. Type `HELP` any time to see the commands, `MAP` to see where you are and `GOALS` to see what is left.
3. Items are shown with symbols, e.g. `<` Master Key, `*` Fuse, `(` Lift Pass, `%` Medical Kit, `@` Cat Carrier.

## Symbols
| Symbol | Item | Symbol | Item |
|---|---|---|---|
| `<` | Master Key | `!` | Passenger |
| `)` | Energy Pack | `%` | Medical Kit |
| `\` | Emergency Toolkit | `$` | Emergency Access Card |
| `4` `2` `7` | Clue digits | `^` | Cabinet / Train Key |
| `*` | Fuse | `@` | Cat Carrier |
| `~` | Cat | `&` | Observation Token |
| `;` | Control Panel | `(` | Lift Pass |

## Where things are
- Floor 1: `<` Master Key (R2), `)` Energy Pack (R4)
- Floor 2: `\` Emergency Toolkit (R3)
- Floor 3: clue `4` and Fuse (R2), Cat (R3), Control Panel and Lift Pass (R4)
- Floor 4: Passenger (R1), Medical Kit and Access Card (R2), clue `2` (R3)
- Floor 5: clue `7` and Cabinet (R1), Train is prepared in R2, Cat Carrier (R3), Observation Token (R4)

## Winning route (the exact route used in out/sample_run.txt)
Start F1-R2
1. `COLLECT <` then `MOVE 1 1`, `MOVE 2 1`, `MOVE 3 1`, `MOVE 3 2`
2. `INSPECT` (clue 4), `COLLECT *`, `MOVE 3 3`, `MOVE 3 4`, `COLLECT (`, `USE *` (Lift 2 is now working)
3. `MOVE 3 3`, `MOVE 3 2`, `MOVE 3 1`, `MOVE 2 1`, `MOVE 2 2`, `MOVE 5 2`, `MOVE 5 3`, `MOVE 5 4`
4. `COLLECT &`, `MOVE 5 3`, `MOVE 4 3`, `INSPECT` (clue 2), `MOVE 5 3`, `COLLECT @`
5. `MOVE 5 2`, `MOVE 4 2`, `COLLECT %`, `MOVE 4 1`, `USE %` (passenger rescued)
6. `MOVE 2 1`, `MOVE 3 1`, `MOVE 3 2`, `MOVE 3 3`, `USE @` (cat secured)
7. `MOVE 3 2`, `MOVE 3 1`, `MOVE 2 1`, `MOVE 5 1`, `INSPECT` (clue 7), `UNLOCK 427`
8. `MOVE 5 2`, `PREPARE`

The game is tight on purpose: this route finishes with only 2 time units left.
