#ifndef PACMANLOGIC_GHOSTSTATEMANIPULATOR_H
#define PACMANLOGIC_GHOSTSTATEMANIPULATOR_H

#include "EffectConsumable.h"
#include "../enum/GhostState.h"

class GhostStateManipulator: public EffectConsumable {
private:
    GhostState state;
public:
    GhostStateManipulator(DerivedType derivedType, const Pos &pos, float value, float duration, GhostState state);
public:
    void applyEffect(Level &level) override;
};


#endif //PACMANLOGIC_GHOSTSTATEMANIPULATOR_H
