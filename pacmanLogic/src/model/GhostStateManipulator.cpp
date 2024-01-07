#include "pacmanLogic/model/GhostStateManipulator.h"
#include "pacmanLogic/Level.h"

GhostStateManipulator::GhostStateManipulator(DerivedType derivedType, const Pos &pos, float value, float duration, GhostState state)
: EffectConsumable(derivedType, pos, value, duration), state(state) {}

void GhostStateManipulator::applyEffect(Level &level) {
    level.applyGlobalGhostEffect(state, duration);
}