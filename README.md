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

```text
games/
  my_game.json

eof


