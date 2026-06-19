#ifndef PLAYER_H
#define PLAYER_H

#include "Animate.h"
#include "Movement.h"

class Player : public Animate {
public:
    Player();
    Player(int x, int y);

    void move(Movement& movement, const char direction);
    void draw(wxDC& dc) override;
};

#endif
