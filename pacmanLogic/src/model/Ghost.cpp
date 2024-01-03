#include "../../include/pacmanLogic/model/Ghost.h"
#include "../../include/pacmanLogic/PathGenerator.h"
#include <utility>

Ghost::Ghost(std::shared_ptr<PathNode> startNode, float speed, std::shared_ptr<PathNode> respawn, GhostState state, float durationSeconds, bool forceFinish)
: Entity(std::move(startNode), speed), respawn(std::move(respawn)), state(state), durationSeconds(durationSeconds), forceFinish(forceFinish), counterSeconds(0) {
    spawnNode = lastNode;
}

void Ghost::updateDirection() {
    if (path.empty()) {
        if (direction != Direction::none) notify(SubjectEvent::changedDirection);
        direction = Direction::none;
        return;
    }

    std::shared_ptr<PathNode> nextTargetNode = path.front();
    path.pop_front();

    for (Direction d: allDirections(true)) {
        if (lastNode->getNeighbour(d) == nextTargetNode) {
            if (direction != d) notify(SubjectEvent::changedDirection);
            direction = d;
            return;
        }
    }
    if (direction != Direction::none) notify(SubjectEvent::changedDirection);
    direction = Direction::none;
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
        state = GhostState::scatter;
        durationSeconds = 5;
        forceFinish = false;
        counterSeconds = 0;
        notify(SubjectEvent::changedState);
        return;
    }

    counterSeconds += deltaTimeSeconds;

    bool changedState = false;
    while (counterSeconds > durationSeconds) {
        changedState = true;
        counterSeconds -= durationSeconds;
        switch (state) {
            case GhostState::chase:
                state = GhostState::scatter;
                durationSeconds = 5;
                forceFinish = false;
                break;
            default:
                state = GhostState::chase;
                durationSeconds = 5;
                forceFinish = false;
        }
    }
    if (changedState) {
        counterSeconds = 0;
        notify(SubjectEvent::changedState);
    }
}

void Ghost::requestState(GhostState newState, float newDurationSeconds, bool newForceFinish) {
    if (forceFinish && !newForceFinish) {
        return;
    }
    state = newState;
    durationSeconds = newDurationSeconds;
    forceFinish = newForceFinish;
    notify(SubjectEvent::changedState);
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
