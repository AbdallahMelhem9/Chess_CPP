#ifndef BOARD_H
#define BOARD_H

#include "ChessPiece.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include <iostream>

class Board {
public:
    Board();
    ~Board();

    void initializeBoard();
    void printBoard() const;

    // Tries to move, returns true if successful and legal (including king safety)
    bool movePiece(int fromRow, int fromCol, int toRow, int toCol, bool verbose = true);

    ChessPiece* getPiece(int row, int col) const;
    bool isEmpty(int row, int col) const;
    bool isInside(int row, int col) const;

    bool isKingInCheck(bool white) const;   // "isCheckedForKing"
    bool hasAnyLegalMove(bool white);       // for checkmate / stalemate

private:
    ChessPiece* board[8][8];

    // simulate move and see if it leaves king safe (NO delete, NO commit)
    bool simulateMoveKeepsKingSafe(int fromRow, int fromCol, int toRow, int toCol);
};

#endif // BOARD_H
