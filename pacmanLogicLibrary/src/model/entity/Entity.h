#ifndef PACMAN4_ENTITY_H
#define PACMAN4_ENTITY_H

#include "model/Model.h"
#include "./enum/Direction.h"
#include "model/other/PathNode.h"

class Entity: public Model {
protected:
    std::shared_ptr<PathNode> targetNode;
    float speed;
    Direction direction;
public:
    Entity(const std::shared_ptr<PathNode> &startNode, float speed);
public:
    /**
     * Return the current direction of the entity.
     * @return
     */
    [[nodiscard]] Direction getDirection() const;
    /**
     * Get the target node
     */
    const std::shared_ptr<PathNode> &getTargetNode() const;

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
     * Get the next target node.
     */
    virtual const std::shared_ptr<PathNode> &getNextTargetNode()=0;
    /**
     * Set the targetNode and update the direction accordingly.
     * @param newTargetNode
     */
    void setTargetNode(const std::shared_ptr<PathNode> &newTargetNode);
    /**
     * Update the direction depending on the current target node
     */
     void updateDirection();
};


#endif //PACMAN4_ENTITY_H
