#include "../../include/pacmanLogic/model/Dot.h"

Dot::Dot(const Pos &pos, float value) : Consumable(pos, value) {}

void Dot::consume(Level &level) {
    notify(SubjectEvent::consumed);
}
