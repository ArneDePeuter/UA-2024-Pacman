#include "../../include/pacmanLogic/model/PowerDot.h"
#include "../../include/pacmanLogic/Level.h"

PowerDot::PowerDot(const Pos &pos, float value, float duration) : PowerUp(pos, value, duration) {}

void PowerDot::consume(Level *level) {
    level->addScore(value);
    level->applyGlobalGhostEffect(GhostState::feared, 10, true);
    notify(SubjectEvent::consumed);
}
