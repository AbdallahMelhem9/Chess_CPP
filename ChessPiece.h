#ifndef CHESSPIECE_H
#define CHESSPIECE_H

class Board; // forward declaration

class ChessPiece {
public:
    ChessPiece(char symbol, bool isWhite)
        : symbol(symbol), white(isWhite) {}

    virtual ~ChessPiece() = default;

    char getSymbol() const { return symbol; }
    bool isWhite() const { return white; }

    // ONLY this: movement rule
    virtual bool isLegalMove(int fromRow, int fromCol,
                             int toRow, int toCol,
                             const Board& board) const = 0;

protected:
    char symbol;
    bool white;
};

#endif // CHESSPIECE_H
