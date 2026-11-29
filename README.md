# The Last Train — Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS) — Roll No. 26i-0035

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`), initial configuration (`initial-state.txt`), and a deterministic test input (`test_win.txt`).
- `out/`: Runtime save state (`savegame.txt`) and session summary report (`game_summary.txt`).
- `docs/`: Architecture diagram (`Project_Diagram.jpg`), game-loop flowchart (`Flowchart.png`), and console screenshot (`ConsoleUI.png`).

## Build Instructions (g++ C++17)
Run from the project root (so the relative `data/` and `out/` paths resolve):
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```
This compiles cleanly with zero warnings.

## Running the Simulation
```bash
./last_train
```
1. At the prompt `Select starting floor (1-5) and room (1-4):`, enter two numbers, e.g. `1 1`.
2. Each turn shows the dashboard (Energy, Time, Points), the building map (you are `P`), the current room's contents, and the objectives checklist.
3. Enter a command at the `Command:` prompt:

| Command | Action | Example |
|---------|--------|---------|
| `GO f r` | Move to floor `f`, room `r` | `GO 1 2` |
| `TAKE x` | Collect the item with symbol `x` | `TAKE <` |
| `APPLY x` | Use a carried item | `APPLY *` |
| `LOOK` | Inspect the current room | `LOOK` |
| `ENTER code` | Enter the cabinet code | `ENTER 427` |
| `ESCAPE` | Board the train (win) | `ESCAPE` |
| `SAVE` | Save the game to `out/savegame.txt` | `SAVE` |
| `LOAD` | Load the saved game | `LOAD` |
| `QUIT` | End the game | `QUIT` |

## Verifying Deterministic Outputs
The game is deterministic: identical initial state + identical commands produce identical results every run.

```bash
# Run the fixed command script; outputs are written to out/
./last_train < data/test_win.txt

# Inspect the generated report
cat out/game_summary.txt
```
Running the same script twice produces a byte-identical `out/game_summary.txt` (same final score, resources, and objective checklist):
```bash
./last_train < data/test_win.txt ; cp out/game_summary.txt /tmp/run1.txt
./last_train < data/test_win.txt ; diff out/game_summary.txt /tmp/run1.txt && echo "DETERMINISTIC: identical outputs"
```

## Resource / Time Note
Per the instructor's clarification on Google Classroom, `MAX_TIME` is set to `100` (the spec clamps Energy and Time to 0–100). `INITIAL_TIME` is likewise set to `100` so the full mission is completable within the time budget.
