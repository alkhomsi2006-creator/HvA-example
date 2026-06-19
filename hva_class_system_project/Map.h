#ifndef MAP_H
#define MAP_H

#include <vector>
#include <wx/wx.h>
#include "Objects.h"

class Map {
private:
    int m_roomId;
    std::vector<Objects*> objects;

public:
    Map();
    ~Map();

    void updaten();
    bool cleared() const;
    void spawnEnemys();
    int roomId() const;

    void addObject(Objects* object);
    std::vector<Objects*>& getObjects();
    const std::vector<Objects*>& getObjects() const;

    void draw(wxDC& dc);
};

#endif
