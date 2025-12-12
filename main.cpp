#include <iostream>
#include <string>
#include <cctype>
#include <vector>

#include "Board.h"
#include "Menu.h"
#include "Database.h"

bool parseSquare(const std::string& s, int& row, int& col) {
    if (s.size() != 2) return false;

    char file = std::tolower(s[0]); // a..h
    char rank = s[1];               // '1'..'8'

    if (file < 'a' || file > 'h') return false;
    if (rank < '1' || rank > '8') return false;

    col = file - 'a';               // a -> 0
    row = 8 - (rank - '0');         // '8'->0, '1'->7
    return true;
}

std::string pieceName(char pieceChar) {
    switch (pieceChar) {
        case 'p': return "pawn";
        case 'n': return "knight";
        case 'b': return "bishop";
        case 'r': return "rook";
        case 'q': return "queen";
        case 'k': return "king";
        default:  return "piece";
    }
}

// Play one game, record moves in moveHistory
void playGame(bool playerIsWhite, std::vector<std::string>& moveHistory) {
    (void)playerIsWhite; // currently unused, but stored for future AI/human split

    Board board;
    board.initializeBoard();

    bool whiteToMove = true;
    std::string move;

    while (true) {
        board.printBoard();

        std::cout << "\n"
                  << (whiteToMove ? "White" : "Black")
                  << " to move.\n";
        std::cout << "Enter move as <piece><square>, e.g. qe5, pe4, nf3\n";
        std::cout << "  p=Pawn, n=Knight, b=Bishop, r=Rook, q=Queen, k=King\n";
        std::cout << "Enter 'q' to end game.\n> ";

        if (!(std::cin >> move)) {
            std::cout << "Input error, ending game.\n";
            break;
        }

        if (move == "q" || move == "Q") {
            std::cout << "Game ended by user.\n";
            break;
        }

        if (move.size() != 3) {
            std::cout << "Invalid format. Example: qe5 or nf3.\n";
            continue;
        }

        char pieceChar = std::tolower(move[0]);
        if (pieceChar != 'p' && pieceChar != 'n' && pieceChar != 'b' &&
            pieceChar != 'r' && pieceChar != 'q' && pieceChar != 'k') {
            std::cout << "Unknown piece type. Use p,n,b,r,q,k.\n";
            continue;
        }

        std::string sqStr = move.substr(1, 2); // "e5"
        int toRow, toCol;
        if (!parseSquare(sqStr, toRow, toCol)) {
            std::cout << "Invalid square: " << sqStr << ". Use like e5.\n";
            continue;
        }

        // Find a piece of this type and color that can go there
        int fromRow = -1, fromCol = -1;
        for (int r = 0; r < 8 && fromRow == -1; ++r) {
            for (int c = 0; c < 8; ++c) {
                ChessPiece* p = board.getPiece(r, c);
                if (!p) continue;
                if (p->isWhite() != whiteToMove) continue;

                char s = std::tolower(p->getSymbol());
                if (s != pieceChar) continue;

                if (!p->isLegalMove(r, c, toRow, toCol, board)) continue;

                fromRow = r;
                fromCol = c;
                break;
            }
        }

        if (fromRow == -1) {
            std::cout << "No " << (whiteToMove ? "white " : "black ")
                      << pieceName(pieceChar) << " can move to "
                      << sqStr << ".\n";
            continue;
        }

        // Execute move (also checks king safety)
        if (!board.movePiece(fromRow, fromCol, toRow, toCol, /*verbose=*/true)) {
            std::cout << "Move " << move << " is illegal. Try again.\n";
            continue;
        }

        // Record move in history
        moveHistory.push_back(move);

        // Switch side
        whiteToMove = !whiteToMove;

        // Check game status for the side ABOUT to move
        bool sideInCheck = board.isKingInCheck(whiteToMove);
        bool sideHasMoves = board.hasAnyLegalMove(whiteToMove);

        if (sideInCheck && !sideHasMoves) {
            std::cout << "\nCHECKMATE! "
                      << (whiteToMove ? "White" : "Black")
                      << " is checkmated.\n";
            std::cout << (whiteToMove ? "Black" : "White") << " wins!\n";
            board.printBoard();
            break;
        } else if (!sideInCheck && !sideHasMoves) {
            std::cout << "\nSTALEMATE! "
                      << (whiteToMove ? "White" : "Black")
                      << " has no legal moves.\n";
            board.printBoard();
            break;
        } else if (sideInCheck) {
            std::cout << "\nCHECK against "
                      << (whiteToMove ? "White" : "Black")
                      << "!\n";
        }

        std::cout << "\n";
    }
}

// Replay a game from a list of moves
void replayGame(const std::vector<std::string>& moves) {
    Board board;
    board.initializeBoard();

    bool whiteToMove = true;

    std::cout << "\nReplaying game...\n\n";
    board.printBoard();
    std::cout << "\n";

    for (const auto& move : moves) {
        if (move.size() != 3) {
            std::cout << "Skipping invalid move string: " << move << "\n";
            continue;
        }

        char pieceChar = std::tolower(move[0]);
        std::string sqStr = move.substr(1, 2);

        int toRow, toCol;
        if (!parseSquare(sqStr, toRow, toCol)) {
            std::cout << "Invalid square in stored move: " << move << "\n";
            continue;
        }

        int fromRow = -1, fromCol = -1;
        for (int r = 0; r < 8 && fromRow == -1; ++r) {
            for (int c = 0; c < 8; ++c) {
                ChessPiece* p = board.getPiece(r, c);
                if (!p) continue;
                if (p->isWhite() != whiteToMove) continue;
                if (std::tolower(p->getSymbol()) != pieceChar) continue;
                if (!p->isLegalMove(r, c, toRow, toCol, board)) continue;

                fromRow = r;
                fromCol = c;
                break;
            }
        }

        if (fromRow == -1) {
            std::cout << "Could not apply move: " << move << "\n";
            continue;
        }

        if (!board.movePiece(fromRow, fromCol, toRow, toCol, /*verbose=*/false)) {
            std::cout << "Illegal stored move (king in check): " << move << "\n";
            continue;
        }

        std::cout << (whiteToMove ? "White" : "Black")
                  << " plays " << move << "\n";
        board.printBoard();
        std::cout << "\n";

        whiteToMove = !whiteToMove;
    }

    std::cout << "Replay finished.\n";
}

int main() {
    Database::instance().init();

    while (true) {
        MenuResult menu = Menu::showMainMenu();

        if (menu.type == MenuChoiceType::Quit) {
            std::cout << "Exiting.\n";
            break;
        } else if (menu.type == MenuChoiceType::StartNewGame) {
            std::vector<std::string> moveHistory;
            playGame(menu.playerIsWhite, moveHistory);

            if (!moveHistory.empty()) {
                char saveChoice;
                std::cout << "Save this game? (y/n): ";
                std::cin >> saveChoice;
                if (std::tolower(saveChoice) == 'y') {
                    std::string gameName;
                    std::cout << "Enter game name (no spaces): ";
                    std::cin >> gameName;

                    if (Database::instance().saveGame(gameName, moveHistory)) {
                        std::cout << "Game saved as '" << gameName << "'.\n";
                    } else {
                        std::cout << "Failed to save game.\n";
                    }
                }
            }

        } else if (menu.type == MenuChoiceType::ReplayGame) {
            std::vector<std::string> moves;
            if (Database::instance().loadGame(menu.selectedGame, moves)) {
                replayGame(moves);
            } else {
                std::cout << "Failed to load game '" << menu.selectedGame << "'.\n";
            }
        }
    }

    return 0;
}
