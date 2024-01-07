#ifndef PACMAN4_GHOST_H
#define PACMAN4_GHOST_H

#include <forward_list>
#include "Entity.h"
#include "../enum/GhostState.h"
#include "../listener/ChangedGhostStateListener.h"
#include "../listener/PointsListener.h"

class Ghost: public Entity {
private:
    GhostState state;
    float durationSeconds;
    float counterSeconds;
    float fearFactor;

    std::shared_ptr<PathNode> respawn;
    std::forward_list<std::shared_ptr<PathNode>> path;
private:
    Event<bool,GhostState> changedGhostStateEvent;
    Event<bool,float> killedEvent;
public:
    Ghost(std::shared_ptr<PathNode> startNode, float speed, std::shared_ptr<PathNode> respawn, GhostState state, float durationSeconds);
    /**
     * Notify all the event listener of a change in ghost state
     */
    void notifyChangedGhostState();
    /**
     * Notify all the event listeners that the ghost was killed
     */
    void notifyKilled();
    /**
     * Subscribe a listener to the changed ghost state event
     * @param listener
     */
    void subscribeChangedGhostStateEvent(std::shared_ptr<ChangedGhostStateListener> listener);
    /**
     * Subscribe a listener to the killed ghost event
     * @param listener
     */
    void subscribeKilledEvent(std::shared_ptr<PointsListener> listener);
public:
    /**
     * update the direction of the entity
     */
    void updateDirection() override;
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
     * Request a new state for a certain duration in seconds, applied if possible
     * @param state
     * @param durationSeconds
     */
    void requestState(GhostState newState, float newDurationSeconds);
    /**
     * Increase the difficulty for this ghost
     */
    void increaseDifficulty();
    /**
     * Restart the ghost, reset its state
     */
    void restart() override;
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
private:
    /**
     * Set the state
     * @param newState
     */
    void setState(GhostState newState);
};


#endif //PACMAN4_GHOST_H
