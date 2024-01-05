#include "../../include/pacmanLogic/model/EffectConsumable.h"

EffectConsumable::EffectConsumable(const Pos &pos, float value, float duration) : Consumable(pos, value), duration(duration) {}
