#include "../../include/pacmanLogic/model/PathNode.h"

PathNode::PathNode(const Pos &pos): Model(pos) {
    // ensure that neighbours.at() does not throw an error
    for (Direction direction: allDirections()) {
        setNeighbour(direction, nullptr);
    }
}

void PathNode::setNeighbour(Direction direction, const std::shared_ptr<PathNode> &pathNode) {
    neighbours[direction] = pathNode;
}

const std::shared_ptr<PathNode> &PathNode::getNeighbour(Direction direction) const {
    return neighbours.at(direction);
}
