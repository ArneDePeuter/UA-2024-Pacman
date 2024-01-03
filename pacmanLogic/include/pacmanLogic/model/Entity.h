#ifndef PACMAN4_ENTITY_H
#define PACMAN4_ENTITY_H

#include "Model.h"
#include "../enum/Direction.h"
#include "PathNode.h"

class Entity: public Model {
protected:
    std::shared_ptr<PathNode> lastNode;
    float speed;
    Direction direction;
public:
    Entity(std::shared_ptr<PathNode> startNode, float speed);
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
     * Move an entity towards it targetNode by a given distance.
     * @param distance
     */
    void move(float distance);
    /**
     * Update the direction depending on the current target node
     */
     virtual void updateDirection() = 0;
};


#endif //PACMAN4_ENTITY_H
