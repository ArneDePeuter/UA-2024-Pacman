#include "../../include/pacmanLogic/model/Consumable.h"
#include <utility>

Consumable::Consumable(DerivedType derivedType, const Pos &pos, float value) : Model(pos), value(value), derivedType(derivedType) {}

void Consumable::notifyPoint() {
    pointEvent.notify(value);
}

void Consumable::notifyConsumed() {
    consumedEvent.notify();
}

void Consumable::subscribePointEvent(std::shared_ptr<PointsListener> listener) {
    pointEvent.attach(std::move(listener), &PointsListener::onPoints);
}

void Consumable::subscribeConsumedEvent(std::shared_ptr<ConsumedListener> listener) {
    consumedEvent.attach(std::move(listener), &ConsumedListener::onConsumed);
}

void Consumable::consume() {
    notifyPoint();
    notifyConsumed();
}

void Consumable::applyEffect(Level &level) {}

Consumable::DerivedType Consumable::getDerivedType() const {
    return derivedType;
}
