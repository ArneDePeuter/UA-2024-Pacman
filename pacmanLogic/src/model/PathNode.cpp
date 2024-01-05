#include "../../include/pacmanLogic/model/PathNode.h"
#include <utility>

PathNode::PathNode(const Pos &pos, bool walkAbleByPacman): Model(pos), walkAbleByPacman(walkAbleByPacman) {
    // ensure that neighbours.at() does not throw an error
    for (Direction direction: allDirections()) {
        setNeighbour(direction, nullptr);
    }
}

void PathNode::setNeighbour(Direction direction, std::shared_ptr<PathNode> pathNode) {
    neighbours[direction] = std::move(pathNode);
}

std::shared_ptr<PathNode> PathNode::getNeighbour(Direction direction) const {
    return neighbours.at(direction).lock();
}

bool PathNode::isWalkableByPacman() const {
    return walkAbleByPacman;
}