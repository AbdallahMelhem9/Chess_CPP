#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player {
public:
    Player(std::string name, bool isWhite);
    std::string getName() const;
    bool getColor() const;

private:
    std::string name;
    bool isWhite; // True for white, false for black
};

#endif // PLAYER_H
