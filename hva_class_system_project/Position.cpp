#include "Position.h"

Position::Position() : x(0), y(0) {}

Position::Position(int startX, int startY) : x(startX), y(startY) {}

void Position::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

int Position::getX() const {
    return x;
}

int Position::getY() const {
    return y;
}
