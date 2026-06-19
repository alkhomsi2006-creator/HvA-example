#ifndef WEAPON_H
#define WEAPON_H

#include "Inanimate.h"
#include "Animate.h"

class Weapon : public Inanimate {
private:
    int damage;

public:
    Weapon();
    Weapon(int x, int y, int startDamage);

    void use(Animate& target);
    void draw(wxDC& dc) override;
};

#endif
