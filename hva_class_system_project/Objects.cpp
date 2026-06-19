#include "Objects.h"

Objects::Objects() : placed(false), position(0, 0), width(20), height(20) {}

Objects::Objects(int x, int y, int w, int h)
    : placed(true), position(x, y), width(w), height(h) {}

Objects::~Objects() {}

void Objects::setPlaced(bool value) {
    placed = value;
}

bool Objects::isPlaced() const {
    return placed;
}

Position& Objects::getPosition() {
    return position;
}

const Position& Objects::getPosition() const {
    return position;
}

int Objects::getWidth() const {
    return width;
}

int Objects::getHeight() const {
    return height;
}

void Objects::draw(wxDC& dc) {
    dc.DrawRectangle(position.getX(), position.getY(), width, height);
}
