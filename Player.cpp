#include "Player.h"

Player::Player(std::string name, bool isWhite)
    : name(name), isWhite(isWhite) {}

std::string Player::getName() const {
    return name;
}

bool Player::getColor() const {
    return isWhite;
}
