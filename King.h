#ifndef KING_H
#define KING_H

#include "ChessPiece.h"

class King : public ChessPiece {
public:
    King(bool isWhite) : ChessPiece('K', isWhite) {}

    bool isLegalMove(int fromRow, int fromCol,
                     int toRow, int toCol,
                     const Board& board) const override;
};

#endif // KING_H
