#include "Bishop.h"
#include "Board.h"
#include <cmath>

bool Bishop::isLegalMove(int fromRow, int fromCol,
                         int toRow, int toCol,
                         const Board& board) const
{
    if (!board.isInside(toRow, toCol)) return false;
    if (fromRow == toRow && fromCol == toCol) return false;

    int dRow = toRow - fromRow;
    int dCol = toCol - fromCol;

    if (std::abs(dRow) != std::abs(dCol)) return false;

    ChessPiece* target = board.getPiece(toRow, toCol);
    if (target && target->isWhite() == white) return false;

    int stepRow = (dRow > 0) ? 1 : -1;
    int stepCol = (dCol > 0) ? 1 : -1;

    int r = fromRow + stepRow;
    int c = fromCol + stepCol;
    while (r != toRow && c != toCol) {
        if (!board.isEmpty(r, c)) return false;
        r += stepRow;
        c += stepCol;
    }

    return true;
}
