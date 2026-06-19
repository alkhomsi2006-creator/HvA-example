#include "Wall.h"

Wall::Wall() : Inanimate(50, 50, 200, 20) {}

Wall::Wall(int x, int y, int w, int h) : Inanimate(x, y, w, h) {}

void Wall::draw(wxDC& dc) {
    dc.DrawRectangle(getPosition().getX(), getPosition().getY(), getWidth(), getHeight());
}
