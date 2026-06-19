#include "Enemy.h"

Enemy::Enemy() : Animate(300, 300, 25, 25, 50, 5) {}

Enemy::Enemy(int x, int y) : Animate(x, y, 25, 25, 50, 5) {}

void Enemy::chasePlayer(Player& player, Movement& movement) {
    if (player.getPosition().getX() < getPosition().getX()) {
        movement.moveLeft(getPosition());
    } else if (player.getPosition().getX() > getPosition().getX()) {
        movement.moveRight(getPosition());
    }

    if (player.getPosition().getY() < getPosition().getY()) {
        movement.moveUp(getPosition());
    } else if (player.getPosition().getY() > getPosition().getY()) {
        movement.moveDown(getPosition());
    }
}

void Enemy::draw(wxDC& dc) {
    dc.DrawRectangle(getPosition().getX(), getPosition().getY(), getWidth(), getHeight());
    dc.DrawText("Enemy", getPosition().getX(), getPosition().getY() - 20);
}
