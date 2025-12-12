#ifndef KNIGHT_H
#define KNIGHT_H

#include "ChessPiece.h"

class Knight : public ChessPiece {
public:
    Knight(bool isWhite) : ChessPiece('N', isWhite) {}

    bool isLegalMove(int fromRow, int fromCol,
                     int toRow, int toCol,
                     const Board& board) const override;
};

#endif // KNIGHT_H
