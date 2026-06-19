#ifndef ANIMATE_H
#define ANIMATE_H

#include "Objects.h"

class Animate : public Objects {
private:
    int health;
    int damage;

public:
    Animate();
    Animate(int x, int y, int w, int h, int startHealth, int startDamage);
    virtual ~Animate();

    int getHealth() const;
    int getDamage() const;
    void setHealth(int newHealth);

    virtual void attack(Animate& target);
};

#endif
