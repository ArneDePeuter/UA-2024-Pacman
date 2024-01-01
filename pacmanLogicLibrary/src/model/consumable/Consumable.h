#ifndef PACMANLOGICLIBRARY_CONSUMABLE_H
#define PACMANLOGICLIBRARY_CONSUMABLE_H

#include "model/Model.h"

class Level;

class Consumable: public Model {
private:
    float value;
public:
    explicit Consumable(const Pos &pos, float value);
public:
    virtual void consume(Level *level) = 0;
};


#endif //PACMANLOGICLIBRARY_CONSUMABLE_H