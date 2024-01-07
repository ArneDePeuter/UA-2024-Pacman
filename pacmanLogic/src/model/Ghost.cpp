#include "../../include/pacmanLogic/model/Ghost.h"
#include "../../include/pacmanLogic/PathGenerator.h"
#include <utility>

Ghost::Ghost(std::shared_ptr<PathNode> startNode, float speed, std::shared_ptr<PathNode> respawn, GhostState state, float durationSeconds)
: Entity(std::move(startNode), speed), respawn(std::move(respawn)), state(state), durationSeconds(durationSeconds), counterSeconds(0), fearFactor(1) {}

void Ghost::updateDirection() {
    if (path.empty()) {
        setDirection(Direction::none);
        return;
    }

    std::shared_ptr<PathNode> nextTargetNode = path.front();
    path.pop_front();

    for (Direction d: allDirections(true)) {
        if (lastNode->getNeighbour(d) == nextTargetNode) {
            setDirection(d);
            return;
        }
    }

    setDirection(Direction::none);
}

void Ghost::updatePath() {
    switch (state) {
        case GhostState::scatter:
            path = PathGenerator::RandomPath(lastNode, 10); break;
        case GhostState::chase:
            path = PathGenerator::AStar(lastNode, getChaseTarget()); break;
        case GhostState::killed:
            path = PathGenerator::AStar(lastNode, respawn); break;
        case GhostState::feared:
            path = PathGenerator::AStar(lastNode, spawnNode); break;
        case GhostState::frozen:
            path = {}; break;
    }
}

void Ghost::updateState(float deltaTimeSeconds) {
    if (state == GhostState::killed && lastNode == respawn) {
        setState(GhostState::scatter);
        durationSeconds = 2;
        counterSeconds = 0;
        return;
    }

    counterSeconds += deltaTimeSeconds;

    bool changedState = false;
    while (counterSeconds > durationSeconds) {
        changedState = true;
        counterSeconds -= durationSeconds;
        switch (state) {
            case GhostState::chase:
                setState(GhostState::scatter);
                durationSeconds = 5;
                break;
            case GhostState::feared:
                speed /= 0.8;
            default:
                setState(GhostState::chase);
                durationSeconds = 5;
        }
    }
    if (changedState) {
        counterSeconds = 0;
    }
}

void Ghost::requestState(GhostState newState, float newDurationSeconds) {
    if (state == GhostState::killed || state == GhostState::frozen) return;

    if (newState == GhostState::killed) notifyKilled();

    setState(newState);
    if (state == GhostState::feared) {
        speed *= 0.8;
        newDurationSeconds *= fearFactor;
    }
    durationSeconds = newDurationSeconds;
    counterSeconds = 0;
    updatePath();
}

bool Ghost::isEdible() const {
    return state == GhostState::feared;
}

bool Ghost::isDeadly() const {
    return !isEdible() && state != GhostState::killed;
}

GhostState Ghost::getState() const {
    return state;
}

void Ghost::notifyChangedGhostState() {
    changedGhostStateEvent.notify(state);
}

void Ghost::notifyKilled() {
    killedEvent.notify(300);
}

void Ghost::subscribeChangedGhostStateEvent(std::shared_ptr<ChangedGhostStateListener> listener) {
    changedGhostStateEvent.attach(std::move(listener), &ChangedGhostStateListener::onChangedGhostState);
}

void Ghost::subscribeKilledEvent(std::shared_ptr<PointsListener> listener) {
    killedEvent.attach(std::move(listener), &PointsListener::onPoints);
}

void Ghost::setState(GhostState newState) {
    if (state != newState) {
        state = newState;
        notifyChangedGhostState();
    }
}

void Ghost::increaseDifficulty() {
    speed *= 1.1;
    fearFactor *= 0.9;
}

void Ghost::restart() {
    Entity::restart();
    if (state == GhostState::feared) {
        speed /= 0.8;
    }
    state = GhostState::chase;
    notifyChangedGhostState();
}