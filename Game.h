#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"

class Game {
public:
    Game();
    void startGame();

private:
    Board board;
    Player player1;
    Player player2;
};

#endif // GAME_H
