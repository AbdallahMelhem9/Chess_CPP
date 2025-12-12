#include "Queen.h"
#include "Board.h"
#include <cmath>

bool Queen::isLegalMove(int fromRow, int fromCol,
                        int toRow, int toCol,
                        const Board& board) const
{
    if (!board.isInside(toRow, toCol)) return false;
    if (fromRow == toRow && fromCol == toCol) return false;

    int dRow = toRow - fromRow;
    int dCol = toCol - fromCol;

    ChessPiece* target = board.getPiece(toRow, toCol);
    if (target && target->isWhite() == white) return false;

    // rook-like move
    if (dRow == 0 || dCol == 0) {
        // straight line check (like rook)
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

    // bishop-like move
    if (std::abs(dRow) == std::abs(dCol)) {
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

    return false;
}
