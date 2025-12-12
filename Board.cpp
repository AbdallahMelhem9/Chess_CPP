#include "Board.h"
#include <cctype>

Board::Board() {
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            board[r][c] = nullptr;
}

Board::~Board() {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            delete board[r][c];
            board[r][c] = nullptr;
        }
    }
}

bool Board::isInside(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

bool Board::isEmpty(int row, int col) const {
    return isInside(row, col) && board[row][col] == nullptr;
}

ChessPiece* Board::getPiece(int row, int col) const {
    if (!isInside(row, col)) return nullptr;
    return board[row][col];
}

void Board::initializeBoard() {
    // Clear
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            board[r][c] = nullptr;

    // Black pieces (top, rows 0 and 1)
    board[0][0] = new Rook(false);
    board[0][1] = new Knight(false);
    board[0][2] = new Bishop(false);
    board[0][3] = new Queen(false);
    board[0][4] = new King(false);
    board[0][5] = new Bishop(false);
    board[0][6] = new Knight(false);
    board[0][7] = new Rook(false);
    for (int c = 0; c < 8; ++c)
        board[1][c] = new Pawn(false);

    // White pieces (bottom, rows 7 and 6)
    board[7][0] = new Rook(true);
    board[7][1] = new Knight(true);
    board[7][2] = new Bishop(true);
    board[7][3] = new Queen(true);
    board[7][4] = new King(true);
    board[7][5] = new Bishop(true);
    board[7][6] = new Knight(true);
    board[7][7] = new Rook(true);
    for (int c = 0; c < 8; ++c)
        board[6][c] = new Pawn(true);
}

void Board::printBoard() const {
    std::cout << "  a b c d e f g h\n";
    for (int r = 0; r < 8; ++r) {
        std::cout << 8 - r << " ";
        for (int c = 0; c < 8; ++c) {
            if (board[r][c]) {
                char sym = board[r][c]->getSymbol();
                // Uppercase = white, lowercase = black
                if (!board[r][c]->isWhite())
                    sym = std::tolower(sym);
                std::cout << sym << " ";
            } else {
                std::cout << ". ";
            }
        }
        std::cout << 8 - r << "\n";
    }
    std::cout << "  a b c d e f g h\n";
}

bool Board::isKingInCheck(bool white) const {
    int kingRow = -1, kingCol = -1;

    // Find king
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            ChessPiece* p = board[r][c];
            if (p && p->isWhite() == white && p->getSymbol() == 'K') {
                kingRow = r;
                kingCol = c;
                break;
            }
        }
        if (kingRow != -1) break;
    }

    if (kingRow == -1) {
        // King not found (captured?) – treat as not in check
        return false;
    }

    // Any enemy piece can legally move to the king?
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            ChessPiece* p = board[r][c];
            if (p && p->isWhite() != white) {
                if (p->isLegalMove(r, c, kingRow, kingCol, *this)) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool Board::simulateMoveKeepsKingSafe(int fromRow, int fromCol, int toRow, int toCol) {
    ChessPiece* piece = board[fromRow][fromCol];
    ChessPiece* captured = board[toRow][toCol];

    board[toRow][toCol] = piece;
    board[fromRow][fromCol] = nullptr;

    bool inCheck = isKingInCheck(piece->isWhite());

    // undo
    board[fromRow][fromCol] = piece;
    board[toRow][toCol] = captured;

    return !inCheck;
}

bool Board::movePiece(int fromRow, int fromCol, int toRow, int toCol, bool verbose) {
    if (!isInside(fromRow, fromCol) || !isInside(toRow, toCol)) {
        if (verbose) std::cout << "Move out of board.\n";
        return false;
    }

    ChessPiece* piece = board[fromRow][fromCol];
    if (!piece) {
        if (verbose) std::cout << "No piece at source square.\n";
        return false;
    }

    if (!piece->isLegalMove(fromRow, fromCol, toRow, toCol, *this)) {
        if (verbose) std::cout << "Illegal move for that piece.\n";
        return false;
    }

    // Check king safety by simulation
    if (!simulateMoveKeepsKingSafe(fromRow, fromCol, toRow, toCol)) {
        if (verbose) std::cout << "Move leaves your king in check.\n";
        return false;
    }

    // Commit move
    ChessPiece* captured = board[toRow][toCol];
    board[toRow][toCol] = piece;
    board[fromRow][fromCol] = nullptr;
    if (captured) delete captured;

    if (verbose) {
        std::cout << "Move OK.\n";
    }

    return true;
}

bool Board::hasAnyLegalMove(bool white) {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            ChessPiece* p = board[r][c];
            if (!p || p->isWhite() != white) continue;

            for (int tr = 0; tr < 8; ++tr) {
                for (int tc = 0; tc < 8; ++tc) {
                    if (r == tr && c == tc) continue;
                    if (!p->isLegalMove(r, c, tr, tc, *this)) continue;

                    if (simulateMoveKeepsKingSafe(r, c, tr, tc)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
