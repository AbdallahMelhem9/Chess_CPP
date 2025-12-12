#include "Rook.h"
#include "Board.h"
#include <cmath>

bool Rook::isLegalMove(int fromRow, int fromCol,
                       int toRow, int toCol,
                       const Board& board) const
{
    if (!board.isInside(toRow, toCol)) return false;
    if (fromRow == toRow && fromCol == toCol) return false;

    int dRow = toRow - fromRow;
    int dCol = toCol - fromCol;

    // must be straight line
    if (dRow != 0 && dCol != 0) return false;

    ChessPiece* target = board.getPiece(toRow, toCol);
    if (target && target->isWhite() == white) return false;

    // check path clear
    if (dRow == 0) {
        int step = (dCol > 0) ? 1 : -1;
        for (int c = fromCol + step; c != toCol; c += step) {
            if (!board.isEmpty(fromRow, c)) return false;
        }
    } else {
        int step = (dRow > 0) ? 1 : -1;
        for (int r = fromRow + step; r != toRow; r += step) {
            if (!board.isEmpty(r, fromCol)) return false;
        }
    }

    return true;
}
