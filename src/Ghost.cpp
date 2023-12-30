#include "Ghost.h"
#include "PathGenerator.h"

Ghost::Ghost(const std::shared_ptr<PathNode> &startNode, float speed, GhostState state, const std::shared_ptr<PathNode> &prisonNode)
: Entity(startNode, speed), state(state), spawnNode(startNode), lastNode(startNode), prisonNode(prisonNode) {}

const std::shared_ptr<PathNode> &Ghost::getNextTargetNode() {
    // A static null shared_ptr for cases when path is empty
    static const std::shared_ptr<PathNode> nullNode = nullptr;
    if (path.empty()) {
        return nullNode;
    }

    lastNode = targetNode;
    const std::shared_ptr<PathNode> &nextTargetNode = path.front();
    path.pop_front();

    return nextTargetNode;
}

void Ghost::updatePath() {
    switch (state) {
        case GhostState::scatter:
            path = PathGenerator::RandomPath(lastNode, 10); break;
        case GhostState::chase:
            path = PathGenerator::AStar(lastNode, getChaseTarget()); break;
        case GhostState::killed:
            path = PathGenerator::AStar(lastNode, prisonNode); break;
        case GhostState::feared:
            path = PathGenerator::AStar(lastNode, spawnNode); break;
        case GhostState::frozen:
            path = {}; break;
    }
}
