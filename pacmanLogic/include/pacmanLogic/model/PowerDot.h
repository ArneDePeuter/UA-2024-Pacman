#ifndef PACMANLOGICLIBRARY_FRUIT_H
#define PACMANLOGICLIBRARY_FRUIT_H

#include "GhostStateManipulator.h"

class PowerDot: public GhostStateManipulator {
public:
    PowerDot(const Pos &pos);
};


#endif //PACMANLOGICLIBRARY_FRUIT_H
