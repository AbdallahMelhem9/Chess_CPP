#ifndef BISHOP_H
#define BISHOP_H

#include "ChessPiece.h"

class Bishop : public ChessPiece {
public:
    Bishop(bool isWhite) : ChessPiece('B', isWhite) {}

    bool isLegalMove(int fromRow, int fromCol,
                     int toRow, int toCol,
                     const Board& board) const override;
};

#endif // BISHOP_H
