#ifndef GAME_H
#define GAME_H

#include <wx/wx.h>
#include "Map.h"
#include "Player.h"
#include "Movement.h"
#include "Collision.h"

class Game {
private:
    Map map;
    Player player;
    Movement movement;
    Collision collision;

public:
    Game();

    void starten();
    void updaten();
    int welkeKamer() const;

    void movePlayer(char direction);
    void draw(wxDC& dc);
};

#endif
