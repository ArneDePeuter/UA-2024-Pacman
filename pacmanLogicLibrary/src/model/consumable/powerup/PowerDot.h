#ifndef PACMANLOGICLIBRARY_FRUIT_H
#define PACMANLOGICLIBRARY_FRUIT_H

#include "PowerUp.h"

class PowerDot: public PowerUp {
public:
    PowerDot(const Pos &pos, float value, float duration);
public:
    void consume(Level *level) override;
};


#endif //PACMANLOGICLIBRARY_FRUIT_H
