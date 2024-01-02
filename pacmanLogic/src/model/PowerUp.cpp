#include "../../include/pacmanLogic/model/PowerUp.h"

PowerUp::PowerUp(const Pos &pos, float value, float duration) : Consumable(pos, value), duration(duration) {}
