#ifndef PACMAN4_ENTITY_H
#define PACMAN4_ENTITY_H

#include "Model.h"
#include "../enum/Direction.h"
#include "PathNode.h"
#include "../event/Event.h"
#include "../listener/MoveListener.h"
#include "../listener/ChangedDirectionListener.h"

class Entity: public Model {
protected:
    std::shared_ptr<PathNode> lastNode;
    std::shared_ptr<PathNode> spawnNode;
    float speed;
    Direction direction;
private:
    Event<bool,float,float> moveEvent;
    Event<bool,Direction> changedDirectionEvent;
public:
    Entity(std::shared_ptr<PathNode> startNode, float speed);
public:
    /**
     * Notify all the event listener of changedDirectionEvent
     */
    void notifyChangedDirection();
    /**
     * Notify all the event listener of moveEvent
     */
    void notifyMove();
    /**
     * Subscribe a move listener to the move event
     * @param listener
     */
    void subscribeMoveEvent(std::shared_ptr<MoveListener> listener);
    /**
     * Subscribe a change direction listener to the change direction event
     * @param listener
     */
    void subscribeChangedDirectionEvent(std::shared_ptr<ChangedDirectionListener> listener);
public:
    /**
     * Return the current direction of the entity.
     * @return
     */
    [[nodiscard]] Direction getDirection() const;
    /**
     * Get the last node
     */
    [[nodiscard]] std::shared_ptr<PathNode> getLastNode() const;
    /**
     * Get the target node
     */
    [[nodiscard]] std::shared_ptr<PathNode> getTargetNode() const;
public:
    /**
     * Update the position of the entity.
     * @param deltaTimeSeconds
     */
    void updatePosition(float deltaTimeSeconds);
    /**
     * Update the direction depending on the current target node
     */
     virtual void updateDirection() = 0;
     /**
      * Restart the entity, teleport it to its spawn
      */
     virtual void restart();
protected:
    /**
     * Move an entity towards it targetNode by a given distance.
     * @param distance
     */
    void move(float distance);
    /**
     * Set a new direction
     * @param newDirection
     */
     void setDirection(Direction newDirection);
};


#endif //PACMAN4_ENTITY_H
