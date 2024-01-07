#ifndef PACMANLOGICLIBRARY_CONSUMABLE_H
#define PACMANLOGICLIBRARY_CONSUMABLE_H

#include "Model.h"
#include "../event/Event.h"
#include "../listener/PointsListener.h"
#include "../listener/ConsumedListener.h"
#include <memory>

class Level;

class Consumable: public Model {
public:
    enum DerivedType {
        dot,
        powerdot
    };
protected:
    DerivedType derivedType;
    float value;
private:
    Event<bool, float> pointEvent;
    Event<bool> consumedEvent;
public:
    explicit Consumable(DerivedType derivedType, const Pos &pos, float value);
public:
    /**
     * Notify all listeners of the point event
     */
    void notifyPoint();
    /**
     * Notify all the listeners of the consumed event
     */
    void notifyConsumed();
    /**
     * Add a listener for the point event
     * @param listener
     */
    void subscribePointEvent(std::shared_ptr<PointsListener> listener);
    /**
     * Add a listener for the consumed event
     * @param listener
     */
    void subscribeConsumedEvent(std::shared_ptr<ConsumedListener> listener);
public:
    /**
     * Consume the consumable
     */
    void consume();
public:
    /**
     * Get the derived type of the consumable
     * @return
     */
    [[nodiscard]] DerivedType getDerivedType() const;
public:
    virtual void applyEffect(Level &level);
};


#endif //PACMANLOGICLIBRARY_CONSUMABLE_H