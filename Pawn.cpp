#include "Pawn.h"
#include "Board.h"
#include <cmath>

bool Pawn::isLegalMove(int fromRow, int fromCol,
                       int toRow, int toCol,
                       const Board& board) const
{
    if (!board.isInside(toRow, toCol)) return false;

    int dir = white ? -1 : 1;  // white moves "up" board (towards row 0), black "down"
    int startRow = white ? 6 : 1;

    int dRow = toRow - fromRow;
    int dCol = toCol - fromCol;

    // Target piece info
    ChessPiece* target = board.getPiece(toRow, toCol);

    // Cannot capture own piece
    if (target && target->isWhite() == white)
        return false;

    // Move forward (no capture)
    if (dCol == 0) {
        // one step
        if (dRow == dir && board.isEmpty(toRow, toCol)) {
            return true;
        }
        // two steps from starting rank
        if (fromRow == startRow && dRow == 2 * dir) {
            int midRow = fromRow + dir;
            if (board.isEmpty(midRow, fromCol) && board.isEmpty(toRow, toCol)) {
                return true;
            }
        }
        return false;
    }

    // Capture diagonally
    if (std::abs(dCol) == 1 && dRow == dir) {
        if (target && target->isWhite() != white) {
            return true;
        }
    }

    return false;
}
