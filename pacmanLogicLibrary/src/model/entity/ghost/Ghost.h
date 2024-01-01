#ifndef PACMAN4_GHOST_H
#define PACMAN4_GHOST_H

#include <forward_list>
#include "model/entity/Entity.h"
#include "./enum/GhostState.h"

class Ghost: public Entity {
private:
    GhostState state;
    std::shared_ptr<PathNode> lastNode;
    std::shared_ptr<PathNode> spawnNode;
    std::shared_ptr<PathNode> respawn;
    std::forward_list<std::shared_ptr<PathNode>> path;
public:
    Ghost(const std::shared_ptr<PathNode> &startNode, float speed, GhostState state, const std::shared_ptr<PathNode> &respawn);
public:
    /**
     * Get the next target node.
     */
    const std::shared_ptr<PathNode> &getNextTargetNode() override;
    /**
     * Update the current path depending on the current state
     */
     void updatePath();
    /**
     * Get the target for the case state
     */
     [[nodiscard]] virtual const std::shared_ptr<PathNode> &getChaseTarget() const=0;
};


#endif //PACMAN4_GHOST_H
