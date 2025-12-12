#ifndef MENU_H
#define MENU_H

#include <string>
#include "Database.h"

enum class MenuChoiceType {
    StartNewGame,
    ReplayGame,
    Quit
};

struct MenuResult {
    MenuChoiceType type;
    bool playerIsWhite;       // valid if StartNewGame
    std::string selectedGame; // valid if ReplayGame
};

class Menu {
public:
    static MenuResult showMainMenu();
};

#endif // MENU_H
