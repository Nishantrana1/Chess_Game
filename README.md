# Chess Game

A desktop chess game written in **C++** using **SFML 3**, supporting both **Two-Player** (local pass-and-play) and **Play with Computer** modes with full legal-move validation, check/checkmate/stalemate detection, pawn promotion, castling, material scoring, and a Minimax + Alpha-Beta pruning AI.

## Features

- **Start Menu**: Choose between **Play Two Player** and **Play with Computer** (Black AI).
- **8×8 Interactive Board**: 680 × 780 window (`Chess Board`) with 75 px alternating white/grey tiles, file (`a`–`h`) and rank (`1`–`8`) labels, and scaled PNG piece sprites.
- **Turn Management**: Alternates turns starting with White, displaying the current status at the top (`White's Turn`, `Black's Turn`, `Choose a piece`, checkmate, or stalemate).
- **Complete Piece Movement & Legality**: Enforces standard movement rules for pawns, knights, bishops, rooks, queens, and kings, preventing self-capture and moves that leave the player's own king in check.
- **Check Highlighting**: Highlights the attacked king's square in red (`RGB(220, 50, 50)`).
- **Checkmate & Stalemate Detection**: Automatically ends the game when the active side has no legal moves, distinguishing checkmate from stalemate.
- **Pawn Promotion UI**: Displays a centered 4-piece popup (Queen, Rook, Bishop, Knight) over a dimmed overlay when a human pawn reaches the back rank.
- **Castling Tracking**: Maintains king and rook movement flags via `CastleState` (see [Known Limitations](#known-limitations) for the queenside bug).
- **Material Score Display**: Tracks captured piece values and shows the current advantage (`+N`) near the leading side (Pawn = 1, Knight/Bishop = 3, Rook = 5, Queen = 9).
- **Computer Opponent (AI)**: Plays Black using depth-3 Minimax with Alpha-Beta pruning, capture-first move ordering, centipawn evaluation, and automatic queen promotion.
- **New Game Button**: Resets the board, castling flags, scores, turn, selection, promotion state, and game-over state in the current mode.

## Project Structure

```text
ChessGame/
|-- Assets/
|   |-- bB.png, bK.png, bN.png, bP.png, bQ.png, bR.png   # Black piece sprites
|   `-- wB.png, wK.png, wN.png, wP.png, wQ.png, wR.png   # White piece sprites
|-- Chess_board.cpp   # Main SFML 3 app, UI, input loop, rendering, and AI trigger
|-- setup.h           # Board initializer declaration
|-- setup.cpp         # Initial 8x8 board setup (createBoard)
|-- rules.h           # CastleState, Move, and rule/move-generation declarations
|-- rules.cpp         # Piece rules, check detection, legal-move gen, applyMove
|-- ai.h              # AI entry point declaration
|-- ai.cpp            # Centipawn evaluation, Minimax, Alpha-Beta pruning
|-- Chess_board.exe   # Prebuilt Windows executable (gitignored)
|-- sfml-*-3.dll      # SFML 3 runtime DLLs (gitignored)
|-- .gitignore        # Ignores *.exe, *.dll, *.o, .vscode/
`-- README.md
```

## Asset Naming

Piece textures are loaded dynamically from `Assets/` in `Chess_board.cpp` using the pattern:

```text
Assets/<color><PIECE>.png
```

- Color prefix: `w` = White (uppercase board chars), `b` = Black (lowercase board chars)
- Piece letter: `K` (King), `Q` (Queen), `R` (Rook), `B` (Bishop), `N` (Knight), `P` (Pawn)

If any image or `C:/Windows/Fonts/arial.ttf` fails to load, the program exits immediately with code `-1`.

## Data Structures

### Board Representation (`setup.cpp`, `rules.h`)

The board is stored as `typedef vector<vector<char>> Board;` (8×8 grid):

- Row `0` is rank `8` (Black's back rank); row `7` is rank `1` (White's back rank).
- Column `0` is file `a`; column `7` is file `h`.
- Uppercase letters (`K Q R B N P`) represent White pieces.
- Lowercase letters (`k q r b n p`) represent Black pieces.
- Space (`' '`) represents an empty square.

### `CastleState` (`rules.h`)

Tracks castling eligibility using six booleans:

- `wKingMoved`, `wRookAMoved` (col 0), `wRookHMoved` (col 7)
- `bKingMoved`, `bRookAMoved` (col 0), `bRookHMoved` (col 7)

A rook flag is set both when the rook moves and when another piece captures onto its starting square.

### `Move` (`rules.h`)

```cpp
struct Move { int fr, fc, tr, tc; };
```

Stores source coordinates `(fr, fc)` and destination coordinates `(tr, tc)`.

## Algorithms & Architecture

### 1. Application Loop (`Chess_board.cpp`)

The game uses a two-state `Screen` enum (`Menu`, `Playing`):

```mermaid
flowchart TD
    A["Start (Screen::Menu)"] -->|"Play Two Player / Play with Computer"| B["Screen::Playing"]
    B --> C["Poll SFML Events"]
    C --> D["Handle New Game / Promotion / Board Click"]
    D --> E["Compute isInCheck & hasAnyLegalMove"]
    E --> F["Render Board, Pieces, Labels, Status, Score, Overlay"]
    F --> G{"vsComputer & Black's turn & active?"}
    G -->|Yes| H["findBestMove(board, cs, false, 3) & applyMove"]
    G -->|No| C
    H --> C
```

Because rendering happens right before `findBestMove`, the player's move is drawn on screen before the AI begins computing its reply.

### 2. Ray Path Clearance (`pathClear` in `rules.cpp`)

For sliding pieces (rook, bishop, queen), unit step vectors move one square at a time strictly between source `(fr, fc)` and destination `(tr, tc)`:

```cpp
int stepR = (tr > fr) - (tr < fr); // -1, 0, or +1
int stepC = (tc > fc) - (tc < fc); // -1, 0, or +1
```

If any intermediate square is not `' '`, `pathClear` returns `false`.

### 3. Piece Move Validation (`isLegalMove` in `rules.cpp`)

First rejects capturing a piece of the same color, then dispatches by `tolower(piece)`:

| Piece | Rule Implemented |
| --- | --- |
| Rook (`rookMove`) | `(dr == 0 \|\| dc == 0)`, non-zero displacement, and `pathClear`. |
| Bishop (`bishopMove`) | `abs(dr) == abs(dc)`, non-zero displacement, and `pathClear`. |
| Queen | `rookMove \|\| bishopMove`. |
| Knight (`knightMove`) | `(abs(dr) == 2 && abs(dc) == 1) \|\| (abs(dr) == 1 && abs(dc) == 2)`. |
| Pawn (`pawnMove`) | Moves `dir = -1` (White) or `+1` (Black). 1 step forward if empty; 2 steps forward from start row (`6` or `1`) if both squares are empty; 1 step diagonally if occupied by an enemy piece. |
| King (`kingMove`) | Moves at most 1 square in any direction (non-zero), plus castling checks (king/rook unmoved, rook present, intervening squares empty). |

### 4. Attack & Check Detection (`rules.cpp`)

- **`isSquareAttacked(b, r, c, byWhite)`**: Scans all 64 squares for pieces belonging to `byWhite` and checks if any piece threatens `(r, c)`. Pawns use a dedicated diagonal check (`r - fr == dir && abs(c - fc) == 1`) because pawn attacks differ from forward pawn pushes; kings check Chebyshev distance `<= 1`.
- **`isInCheck(b, white)`**: Finds `'K'` or `'k'` on the board and returns `isSquareAttacked(b, r, c, !white)`.

### 5. Self-Check & Full Legality (`rules.cpp`)

- **`leavesKingInCheck(b, fr, fc, tr, tc)`**: Copies the board by value, applies the move `(fr, fc) -> (tr, tc)`, and calls `isInCheck` for the moving side.
- **`isFullyLegal(b, fr, fc, tr, tc, cs)`**: Returns `isLegalMove(...) && !leavesKingInCheck(...)`.

This ensures pinned pieces cannot move off a pin line and a king in check can only escape via legal blocks, captures, or retreats.

### 6. Checkmate & Stalemate Detection (`hasAnyLegalMove` in `rules.cpp`)

Iterates over all source/destination pairs (`8 × 8 × 8 × 8 = 4096` worst case) for the active side and returns `true` on the first move that passes `isFullyLegal`.

If `hasAnyLegalMove` returns `false` (and no promotion popup is open):
- `isInCheck` is `true` → **Checkmate** (opposing side wins)
- `isInCheck` is `false` → **Stalemate: draw**

### 7. Move Generation & Move Ordering (`generateMoves` in `rules.cpp`)

1. Enumerates all `(fr, fc) -> (tr, tc)` pairs passing `isFullyLegal`.
2. Reorders the list using `std::stable_partition` so **captures** (`b[m.tr][m.tc] != ' '`) come before quiet moves.

Checking captures first tends to produce tighter Alpha-Beta bounds early, which significantly increases branch pruning during search.

### 8. Board State Transition (`applyMove` in `rules.cpp`)

Used by both the AI search tree and committing the AI's chosen move:

1. Moves the piece from `(fr, fc)` to `(tr, tc)` and clears the origin.
2. Detects castling (`tolower(piece) == 'k' && abs(tc - fc) == 2`) and relocates the corresponding rook (`h`-file → col `5`, `a`-file → col `3`).
3. Updates `CastleState` movement flags.
4. Auto-promotes any pawn reaching rank `8` (`row 0`) or rank `1` (`row 7`) to a queen (`'Q'` / `'q'`).

### 9. Static Board Evaluation (`ai.cpp`)

Scores positions purely by material in **centipawns** from White's perspective (`+` favors White, `-` favors Black):

| Piece | Value (centipawns) |
| --- | ---: |
| Pawn (`p`/`P`) | 100 |
| Knight (`n`/`N`) | 320 |
| Bishop (`b`/`B`) | 330 |
| Rook (`r`/`R`) | 500 |
| Queen (`q`/`Q`) | 900 |
| King / Empty | 0 |

```cpp
score += isupper(p) ? pieceScore(p) : -pieceScore(p);
```

*(Note: The GUI's on-screen score counter in `Chess_board.cpp` uses simplified integer values: P=1, N=3, B=3, R=5, Q=9.)*

### 10. Minimax with Alpha-Beta Pruning (`minimax` & `findBestMove` in `ai.cpp`)

- **Maximizing / Minimizing**: White maximizes the evaluation score; Black minimizes it.
- **Horizon (`depth == 0`)**: Returns `evaluate(b)`.
- **Terminal Positions (`moves.empty()`)**:
  - **Checkmate**: Returns `-(100000 + depth)` if White is mated, or `+(100000 + depth)` if Black is mated. Adding `depth` rewards **faster checkmates** and delays losses as long as possible.
  - **Stalemate**: Returns `0`.
- **Alpha-Beta Pruning**: Maintains the best score already guaranteed to White (`alpha`) and Black (`beta`). Whenever `beta <= alpha`, the remaining sibling moves cannot affect the outcome and the loop breaks early.
- **Root Selection (`findBestMove`)**: Called from `Chess_board.cpp` with `white = false` and `depth = 3` (looks 3 plies ahead: Black → White → Black). It evaluates each legal move by copying `Board` and `CastleState`, running `minimax(..., depth - 1, -INF, INF, !white)`, and returning the lowest-scoring move for Black (or `{-1, -1, -1, -1}` if no legal moves exist).

### Complexity Summary

- **Move validation (`isLegalMove` / `isFullyLegal`)**: $O(1)$ per candidate move (bounded 8×8 board, `pathClear` scans at most 6 squares, `isSquareAttacked` scans 64 squares).
- **Move generation (`generateMoves`)**: Up to $64 \times 64$ checks per node plus $O(b)$ `stable_partition`, where $b$ is the legal branching factor.
- **AI Search (`minimax`)**: Worst-case $O(b^d)$ time with depth $d = 3$ and $O(d)$ recursion depth (each node copies an 8×8 `Board` and a 6-byte `CastleState`). Alpha-Beta pruning with capture-first ordering cuts down the explored nodes in practice.

## Requirements

- Windows
- C++ compiler with C++17 or newer support (uses `std::optional`, `<bits/stdc++.h>`)
- SFML 3 (`graphics`, `window`, `system`)
- Windows Arial font at `C:/Windows/Fonts/arial.ttf`

## Build and Run

### Run Prebuilt Executable

If `Chess_board.exe`, the `sfml-*-3.dll` libraries, and the `Assets/` folder are in the same directory:

```bat
.\Chess_board.exe
```

### Build from Source

Compile all four `.cpp` files together and link against SFML 3:

```bat
g++ -std=c++17 Chess_board.cpp setup.cpp rules.cpp ai.cpp -I"<SFML_INCLUDE_PATH>" -L"<SFML_LIBRARY_PATH>" -lsfml-graphics-3 -lsfml-window-3 -lsfml-system-3 -o Chess_board.exe
```

Replace `<SFML_INCLUDE_PATH>` and `<SFML_LIBRARY_PATH>` with your local SFML 3 include and library paths.

## Known Limitations

- **Queenside castling condition**: In `kingMove` (`rules.cpp`), `dc` is computed with `abs(sc)`, so the queenside check `dc == -2` is always `false` and queenside castling cannot trigger as written.
- **Castling through/out of check**: `kingMove` does not call `isSquareAttacked` on the king's starting or pass-through squares (`leavesKingInCheck` only prevents ending in check).
- **En passant**: Not implemented.
- **Extra draw rules**: Threefold repetition, the fifty-move rule, and insufficient-material draws are not implemented (only stalemate).
- **AI limitations**:
  - Uses pure material evaluation (no piece-square tables, mobility, king safety, or quiescence search).
  - Runs synchronously on the main UI thread at fixed depth `3` and passes a fresh `(-INF, INF)` window for each root move in `findBestMove`.
  - AI always plays Black and always promotes to a queen.
- **Promotion & event-loop details**: `whiteTurn` flips as soon as a pawn reaches the promotion rank while the popup waits for the piece choice (game-over and AI execution are held off until `promoting` becomes `false`). `Chess_board.cpp` also contains duplicate board-click/promotion branches inside the selection `else` block.
- **Not yet implemented**: Legal-move highlight dots, move history/notation, undo, captured-pieces tray, game clocks, and sound effects.

## Development History

- Initial prototype built with SFML window setup and basic `README.md`.
- Added `.gitignore`, chessboard grid, board setup (`setup.h`/`setup.cpp`), and chess piece assets.
- Implemented piece movement rules, `CastleState`, pawn promotion popup, material score display, check detection, and checkmate/stalemate detection (`rules.h`/`rules.cpp`).
- Added start menu (`Two Player` vs `Computer`) and Minimax + Alpha-Beta pruning AI (`ai.h`/`ai.cpp`).
- Renamed piece assets to `<color><PIECE>.png` and fixed gameplay bugs.
