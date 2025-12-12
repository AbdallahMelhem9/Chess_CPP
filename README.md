# Chess Game Console (C++)

A console chess project in C++ built with CMake.  
Includes a menu, move input (like `qe5`), turn handling, basic check/checkmate/stalemate logic, and saving/replaying games from `games/`.

---

## Project Layout

- `CMakeLists.txt` — build configuration
- `main.cpp` — menu + game loop
- `Board.h/.cpp` — board state, move execution, check/checkmate checks
- `ChessPiece.h` — base class
- Pieces:
  - `Pawn.*`, `Rook.*`, `Knight.*`, `Bishop.*`, `Queen.*`, `King.*`
- Persistence:
  - `Database.*` — reads/writes games in `games/*.json`
  - `Menu.*` — start / replay / quit menu

Saved games are stored in:

games/
  my_game.json


## Ubuntu: Build & Run (CMake)

### Install dependencies
```bash
sudo apt update
sudo apt install -y build-essential cmake
sudo apt install -y qtcreator
```

## Build
```bash
cd chess_game_console
mkdir -p build
cd build
cmake ..
```

## Windows: Visual Studio Community
Install Visual Studio Community

Select workload: Desktop development with C++

Visual Studio → Open a local folder → select the repo folder (contains CMakeLists.txt)

Build and Run

## How to Play

### Menu:

### Start new game (choose White/Black)
#### Quit

Quit current game:

type q

#### Move input format (case-insensitive):

<piece><square>

#### Examples:

pe4 pawn to e4

nf3 knight to f3

qe5 queen to e5

kd2 king to d2

#### Piece letters:

p Pawn

n Knight

b Bishop

r Rook

q Queen

k King

### Replay saved game


After a game ends, you can save it:

it creates games/<name>.json

### Replay:

choose “Replay saved game” in the menu

select a saved game from the list


