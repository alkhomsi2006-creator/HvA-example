#ifndef OBJECTS_H
#define OBJECTS_H

#include <wx/wx.h>
#include "Position.h"

class Objects {
private:
    bool placed;

protected:
    Position position;
    int width;
    int height;

public:
    Objects();
    Objects(int x, int y, int w, int h);
    virtual ~Objects();

    void setPlaced(bool value);
    bool isPlaced() const;

    Position& getPosition();
    const Position& getPosition() const;

    int getWidth() const;
    int getHeight() const;

    virtual void draw(wxDC& dc);
};

#endif
