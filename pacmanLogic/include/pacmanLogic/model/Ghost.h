#ifndef PACMAN4_GHOST_H
#define PACMAN4_GHOST_H

#include <forward_list>
#include "Entity.h"
#include "../enum/GhostState.h"

class Ghost: public Entity {
private:
    GhostState state;
    float durationSeconds;
    bool forceFinish;
    float counterSeconds;

    std::shared_ptr<PathNode> spawnNode;
    std::shared_ptr<PathNode> respawn;
    std::forward_list<std::shared_ptr<PathNode>> path;
public:
    Ghost(const std::shared_ptr<PathNode> &startNode, float speed, const std::shared_ptr<PathNode> &respawn, GhostState state, float durationSeconds, bool forceFinish);
public:
    /**
     * Get the next target node.
     */
    std::shared_ptr<PathNode> getNextTargetNode() override;
    /**
     * Update the current path depending on the current state
     */
    void updatePath();
    /**
     * Update the state of the ghost
     * @param deltaTimeSeconds
     */
    void updateState(float deltaTimeSeconds);
    /**
     * Request a new state, if the current state is forceFinish and the requested is not. It wont be applied.
     * @param state
     * @param durationSeconds
     * @param forceFinish
     */
    void requestState(GhostState newState, float newDurationSeconds, bool newForceFinish);
public:
    /**
     * true if pacman can eat the ghost
     * @return
     */
    [[nodiscard]] bool isEdible() const;
    /**
     * True if the pacman can die from the ghost
     * @return
     */
    [[nodiscard]] bool isDeadly() const;
    /**
     * Get the current state of the ghost
     * @return
     */
    [[nodiscard]] GhostState getState() const;
    /**
     * Get the target for the case state
     */
     [[nodiscard]] virtual std::shared_ptr<PathNode> getChaseTarget() const=0;
};


#endif //PACMAN4_GHOST_H
