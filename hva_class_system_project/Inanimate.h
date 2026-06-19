#ifndef INANIMATE_H
#define INANIMATE_H

#include "Objects.h"

class Inanimate : public Objects {
public:
    Inanimate();
    Inanimate(int x, int y, int w, int h);
    virtual ~Inanimate();
};

#endif
