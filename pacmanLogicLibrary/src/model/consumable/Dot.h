#ifndef PACMANLOGICLIBRARY_DOT_H
#define PACMANLOGICLIBRARY_DOT_H

#include "Consumable.h"

class Dot: public Consumable {
public:
    Dot(const Pos &pos, float value);
public:
    void consume(Level *level) override;
};


#endif //PACMANLOGICLIBRARY_DOT_H
