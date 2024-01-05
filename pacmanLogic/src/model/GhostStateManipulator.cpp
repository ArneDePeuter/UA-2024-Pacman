#include "pacmanLogic/model/GhostStateManipulator.h"
#include "pacmanLogic/Level.h"

GhostStateManipulator::GhostStateManipulator(const Pos &pos, float value, float duration, GhostState state)
: EffectConsumable(pos, value, duration), state(state) {}

void GhostStateManipulator::applyEffect(Level &level) {
    level.applyGlobalGhostEffect(state, duration);
}