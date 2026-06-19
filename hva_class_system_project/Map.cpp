#include "Map.h"
#include "Wall.h"
#include "Enemy.h"

Map::Map() : m_roomId(1) {
    addObject(new Wall(50, 80, 300, 20));
    addObject(new Wall(50, 500, 300, 20));
    addObject(new Wall(50, 80, 20, 440));
    addObject(new Wall(330, 80, 20, 440));
    spawnEnemys();
}

Map::~Map() {
    for (unsigned int i = 0; i < objects.size(); i++) {
        delete objects[i];
    }
    objects.clear();
}

void Map::updaten() {
    // Hier kan later room logic komen.
}

bool Map::cleared() const {
    return false;
}

void Map::spawnEnemys() {
    addObject(new Enemy(250, 250));
}

int Map::roomId() const {
    return m_roomId;
}

void Map::addObject(Objects* object) {
    objects.push_back(object);
}

std::vector<Objects*>& Map::getObjects() {
    return objects;
}

const std::vector<Objects*>& Map::getObjects() const {
    return objects;
}

void Map::draw(wxDC& dc) {
    for (unsigned int i = 0; i < objects.size(); i++) {
        objects[i]->draw(dc);
    }
}
