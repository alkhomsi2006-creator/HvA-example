#include "Weapon.h"

Weapon::Weapon() : Inanimate(200, 200, 20, 10), damage(25) {}

Weapon::Weapon(int x, int y, int startDamage)
    : Inanimate(x, y, 20, 10), damage(startDamage) {}

void Weapon::use(Animate& target) {
    target.setHealth(target.getHealth() - damage);
}

void Weapon::draw(wxDC& dc) {
    dc.DrawRectangle(getPosition().getX(), getPosition().getY(), getWidth(), getHeight());
    dc.DrawText("Weapon", getPosition().getX(), getPosition().getY() - 20);
}
