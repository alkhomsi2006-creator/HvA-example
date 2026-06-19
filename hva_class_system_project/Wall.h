#ifndef WALL_H
#define WALL_H

#include "Inanimate.h"

class Wall : public Inanimate {
public:
    Wall();
    Wall(int x, int y, int w, int h);

    void draw(wxDC& dc) override;
};

#endif
