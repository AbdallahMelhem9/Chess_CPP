#include "Knight.h"
#include "Board.h"
#include <cmath>

bool Knight::isLegalMove(int fromRow, int fromCol,
                         int toRow, int toCol,
                         const Board& board) const
{
    if (!board.isInside(toRow, toCol)) return false;
    if (fromRow == toRow && fromCol == toCol) return false;

    int dRow = std::abs(toRow - fromRow);
    int dCol = std::abs(toCol - fromCol);

    if (!((dRow == 2 && dCol == 1) || (dRow == 1 && dCol == 2)))
        return false;

    ChessPiece* target = board.getPiece(toRow, toCol);
    if (target && target->isWhite() == white) return false;

    return true;
}
