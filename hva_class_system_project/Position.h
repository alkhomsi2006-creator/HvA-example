#ifndef POSITION_H
#define POSITION_H

#include "Physics.h"

class Position : public Physics {
private:
    int x;
    int y;

public:
    Position();
    Position(int startX, int startY);

    void setPosition(int newX, int newY);
    int getX() const;
    int getY() const;
};

#endif
