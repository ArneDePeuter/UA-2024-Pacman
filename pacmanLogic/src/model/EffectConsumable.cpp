#include "../../include/pacmanLogic/model/EffectConsumable.h"

EffectConsumable::EffectConsumable(DerivedType derivedType, , const Pos &pos, float value, float duration) : Consumable(derivedType, pos, value), duration(duration) {}
