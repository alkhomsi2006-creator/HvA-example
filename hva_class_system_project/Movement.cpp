#include "Movement.h"

Movement::Movement() : speed(10.0f) {}

Movement::Movement(float startSpeed) : speed(startSpeed) {}

void Movement::setSpeed(float newSpeed) {
    speed = newSpeed;
}

float Movement::getSpeed() const {
    return speed;
}

void Movement::moveUp(Position& position) {
    position.setPosition(position.getX(), position.getY() - static_cast<int>(speed));
}

void Movement::moveDown(Position& position) {
    position.setPosition(position.getX(), position.getY() + static_cast<int>(speed));
}

void Movement::moveLeft(Position& position) {
    position.setPosition(position.getX() - static_cast<int>(speed), position.getY());
}

void Movement::moveRight(Position& position) {
    position.setPosition(position.getX() + static_cast<int>(speed), position.getY());
}
