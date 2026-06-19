#include "Game.h"

Game::Game() : map(), player(150, 150), movement(10.0f), collision() {}

void Game::starten() {
    // Startwaarden staan in de constructors van Map en Player.
}

void Game::updaten() {
    map.updaten();
}

int Game::welkeKamer() const {
    return map.roomId();
}

void Game::movePlayer(char direction) {
    Position oldPosition(player.getPosition().getX(), player.getPosition().getY());
    player.move(movement, direction);

    if (collision.checkWallCollision(player, map.getObjects())) {
        player.getPosition().setPosition(oldPosition.getX(), oldPosition.getY());
    }
}

void Game::draw(wxDC& dc) {
    dc.DrawText("Enter the HVA", 10, 10);
    dc.DrawText("Room: " + wxString::Format("%d", welkeKamer()), 10, 30);
    map.draw(dc);
    player.draw(dc);
}
