#include "Menu.h"
#include <iostream>

MenuResult Menu::showMainMenu() {
    MenuResult result;
    result.type = MenuChoiceType::Quit;
    result.playerIsWhite = true;
    result.selectedGame.clear();

    Database& db = Database::instance();
    db.init();

    while (true) {
        std::cout << "\n=== Chess Console ===\n";
        std::cout << "1) Start new game\n";
        std::cout << "2) Replay saved game\n";
        std::cout << "3) Quit\n";
        std::cout << "Choose an option: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1) {
            char c;
            while (true) {
                std::cout << "Play as White or Black? (w/b): ";
                if (!(std::cin >> c)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    continue;
                }
                c = std::tolower(c);
                if (c == 'w') {
                    result.type = MenuChoiceType::StartNewGame;
                    result.playerIsWhite = true;
                    return result;
                } else if (c == 'b') {
                    result.type = MenuChoiceType::StartNewGame;
                    result.playerIsWhite = false;
                    return result;
                } else {
                    std::cout << "Please enter 'w' or 'b'.\n";
                }
            }
        } else if (choice == 2) {
            auto games = db.listGames();
            if (games.empty()) {
                std::cout << "No saved games found.\n";
                continue;
            }

            std::cout << "\nSaved games:\n";
            for (size_t i = 0; i < games.size(); ++i) {
                std::cout << "  " << (i + 1) << ") " << games[i] << "\n";
            }

            std::cout << "Select game number: ";
            size_t idx;
            if (!(std::cin >> idx) || idx == 0 || idx > games.size()) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid selection.\n";
                continue;
            }

            result.type = MenuChoiceType::ReplayGame;
            result.selectedGame = games[idx - 1];
            return result;

        } else if (choice == 3) {
            result.type = MenuChoiceType::Quit;
            return result;
        } else {
            std::cout << "Please choose 1, 2, or 3.\n";
        }
    }
}
