#ifndef PACMANSFMLLIBRARY_POWERUP_H
#define PACMANSFMLLIBRARY_POWERUP_H

#include "Consumable.h"

class EffectConsumable: public Consumable {
protected:
    float duration;
public:
    EffectConsumable(DerivedType derivedType, const Pos &pos, float value, float duration);
};


#endif //PACMANSFMLLIBRARY_POWERUP_H
