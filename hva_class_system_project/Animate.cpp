#include "Animate.h"

Animate::Animate() : Objects(), health(100), damage(10) {}

Animate::Animate(int x, int y, int w, int h, int startHealth, int startDamage)
    : Objects(x, y, w, h), health(startHealth), damage(startDamage) {}

Animate::~Animate() {}

int Animate::getHealth() const {
    return health;
}

int Animate::getDamage() const {
    return damage;
}

void Animate::setHealth(int newHealth) {
    health = newHealth;
}

void Animate::attack(Animate& target) {
    target.setHealth(target.getHealth() - damage);
}
