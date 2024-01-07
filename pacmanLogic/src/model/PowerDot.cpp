#include "../../include/pacmanLogic/model/PowerDot.h"
#include "../../include/pacmanLogic/Level.h"

PowerDot::PowerDot(const Pos &pos) : GhostStateManipulator(Consumable::DerivedType::powerdot, pos, 100, 5, GhostState::feared) {}
