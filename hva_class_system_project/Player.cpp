#include "Player.h"

Player::Player() : Animate(100, 100, 30, 30, 100, 10) {}

Player::Player(int x, int y) : Animate(x, y, 30, 30, 100, 10) {}

void Player::move(Movement& movement, const char direction) {
    if (direction == 'U') {
        movement.moveUp(getPosition());
    } else if (direction == 'D') {
        movement.moveDown(getPosition());
    } else if (direction == 'L') {
        movement.moveLeft(getPosition());
    } else if (direction == 'R') {
        movement.moveRight(getPosition());
    }
}

void Player::draw(wxDC& dc) {
    dc.DrawCircle(wxPoint(getPosition().getX(), getPosition().getY()), 15);
    dc.DrawText("Player", getPosition().getX() - 15, getPosition().getY() - 30);
}
