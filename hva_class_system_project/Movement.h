#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "Physics.h"
#include "Position.h"

class Movement : public Physics {
private:
    float speed;

public:
    Movement();
    Movement(float startSpeed);

    void setSpeed(float newSpeed);
    float getSpeed() const;

    void moveUp(Position& position);
    void moveDown(Position& position);
    void moveLeft(Position& position);
    void moveRight(Position& position);
};

#endif
