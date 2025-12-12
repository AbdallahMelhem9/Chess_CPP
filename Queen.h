#ifndef QUEEN_H
#define QUEEN_H

#include "ChessPiece.h"

class Queen : public ChessPiece {
public:
    Queen(bool isWhite) : ChessPiece('Q', isWhite) {}

    bool isLegalMove(int fromRow, int fromCol,
                     int toRow, int toCol,
                     const Board& board) const override;
};

#endif // QUEEN_H
