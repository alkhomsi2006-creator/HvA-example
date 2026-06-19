#ifndef COLLISION_H
#define COLLISION_H

#include <vector>
#include "Physics.h"
#include "Objects.h"

class Collision : public Physics {
public:
    bool checkWallCollision(const Objects& object, const std::vector<Objects*>& objects) const;
    bool checkObjectCollision(const Objects& first, const Objects& second) const;
};

#endif
