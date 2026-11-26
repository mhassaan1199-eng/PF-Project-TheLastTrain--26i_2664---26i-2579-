# The Last Train

CS-1002 Programming Fundamentals (BS AI & DS) - semester project.
A text-based rescue game written in C++ using only `int`, `char`, `bool` and arrays (no structs, no classes).

## Story
A building with 5 floors and 4 rooms per floor (20 rooms) is in trouble. Rescue the passenger,
secure the cat and prepare the last train at **F5-R2** before your **Energy (100)** or **Time (50)** runs out.

## How to build and run
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train            # Windows: last_train.exe
```
Run it from this folder so the program can find `data/` and `out/`.
CMake also works: `mkdir build && cd build && cmake .. && make`.

**Easy way:** Windows - double-click `build_windows.bat`, then run `last_train.exe`. Mac/Linux - `./build_mac_linux.sh`, then `./last_train`.
After you enter the starting floor and room, the full building architecture (map + legend) is printed.

## Commands
| Command | What it does |
|---|---|
| `HELP` | list commands |
| `STATUS` | location, energy, time, score, inventory |
| `GOALS` | objectives checklist |
| `MAP` | building map with your position |
| `INSPECT` | look at the room (finds clue digits) |
| `MOVE floor room` | e.g. `MOVE 2 1` |
| `COLLECT symbol` | e.g. `COLLECT <` |
| `USE symbol` | use an item you carry (fuse `*`, medical kit `%`, cat carrier `@`) |
| `UNLOCK code` | open the cabinet at F5-R1 (code is the three clues) |
| `PREPARE` | prepare the train at F5-R2 (wins the game) |
| `SAVE` / `LOAD` | `out/savegame.txt` |
| `QUIT` | exit |

## Rules in short
- Move: door 2 energy / 1 time, window 3 / 2, lift 4 / 3 (stairs count as a door).
- Inspect, collect and use: 1 energy / 1 time each.
- Energy Pack +25 energy, Emergency Toolkit +15 energy, Observation Token +15 time.
- Locked door (F3-R1 to F3-R2) needs the Master Key.
- Lift 2 works after the Fuse is installed (F3-R4) **and** the Lift Pass is collected,
  or with the 3 emergency trips from the Emergency Access Card.
- To win you need the Train Key, the rescued passenger, the secured cat and a working Lift 2.

## Folder structure
```
include/   config.h state.h level.h physics.h switches.h simulator.h logger.h util.h viewer_iface.h
src/core/  main_core.cpp level.cpp physics.cpp switches.cpp simulator.cpp
           logger.cpp util.cpp viewer_iface_core.cpp
build_windows.bat  build_mac_linux.sh   (one-click build)
data/      building.txt (map)   initial-state.txt (start values)
out/       sample_run.txt (a full winning run)   game_summary.txt (report of that run)
docs/      HOW_TO_PLAY.md   The_Last_Train_Presentation.pptx
```

## Sample run
`out/sample_run.txt` is the real output of a complete winning game
(start at F1-R2, final score 520, 8 energy and 2 time left).
To replay it: `./last_train < docs/winning_input.txt`
