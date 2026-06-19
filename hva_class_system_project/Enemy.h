#ifndef ENEMY_H
#define ENEMY_H

#include "Animate.h"
#include "Player.h"
#include "Movement.h"

class Enemy : public Animate {
public:
    Enemy();
    Enemy(int x, int y);

    void chasePlayer(Player& player, Movement& movement);
    void draw(wxDC& dc) override;
};

#endif
