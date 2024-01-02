#ifndef PACMAN4_PACMAN_H
#define PACMAN4_PACMAN_H

#include "Entity.h"

class Pacman: public Entity {
private:
    Direction requestedDirection;
public:
    Pacman(const std::shared_ptr<PathNode> &startNode, float speed);
public:
    /**
     * Request a new direction. This will be stored and applied when possible.
     * If instantly possible. TargetNode gets immediately changed.
     * @param newDirection
     */
    void requestDirection(Direction newDirection);
    /**
     * Get the next target node.
     */
    [[nodiscard]] std::shared_ptr<PathNode> getNextTargetNode() override;
};


#endif //PACMAN4_PACMAN_H
