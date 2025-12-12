#include "King.h"
#include "Board.h"
#include <cmath>

bool King::isLegalMove(int fromRow, int fromCol,
                       int toRow, int toCol,
                       const Board& board) const
{
    if (!board.isInside(toRow, toCol)) return false;
    if (fromRow == toRow && fromCol == toCol) return false;

    int dRow = std::abs(toRow - fromRow);
    int dCol = std::abs(toCol - fromCol);

    if (dRow > 1 || dCol > 1) return false;

    ChessPiece* target = board.getPiece(toRow, toCol);
    if (target && target->isWhite() == isWhite()) return false;

    // moving into check is handled by Board::movePiece + isKingInCheck
    return true;
}
