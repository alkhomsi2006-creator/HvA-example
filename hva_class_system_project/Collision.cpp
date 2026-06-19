#include "Collision.h"
#include "Wall.h"

bool Collision::checkWallCollision(const Objects& object, const std::vector<Objects*>& objects) const {
    for (unsigned int i = 0; i < objects.size(); i++) {
        const Wall* wall = dynamic_cast<const Wall*>(objects[i]);
        if (wall != 0 && checkObjectCollision(object, *wall)) {
            return true;
        }
    }
    return false;
}

bool Collision::checkObjectCollision(const Objects& first, const Objects& second) const {
    int leftA = first.getPosition().getX();
    int rightA = first.getPosition().getX() + first.getWidth();
    int topA = first.getPosition().getY();
    int bottomA = first.getPosition().getY() + first.getHeight();

    int leftB = second.getPosition().getX();
    int rightB = second.getPosition().getX() + second.getWidth();
    int topB = second.getPosition().getY();
    int bottomB = second.getPosition().getY() + second.getHeight();

    if (bottomA < topB) return false;
    if (topA > bottomB) return false;
    if (rightA < leftB) return false;
    if (leftA > rightB) return false;

    return true;
}
