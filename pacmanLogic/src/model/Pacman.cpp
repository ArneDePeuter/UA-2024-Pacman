#include "../../include/pacmanLogic/model/Pacman.h"

Pacman::Pacman(const std::shared_ptr<PathNode> &startNode, float speed)
: Entity(startNode, speed), requestedDirection(Direction::none) {}

void Pacman::requestDirection(Direction newDirection) {
    if (newDirection == getOpposite(direction)) {
        targetNode = targetNode->getNeighbour(newDirection);
    } else {
        requestedDirection = newDirection;
    }
}

const std::shared_ptr<PathNode> &Pacman::getNextTargetNode() {
    if (requestedDirection != Direction::none) {
        const std::shared_ptr<PathNode> &nextTargetNode = targetNode->getNeighbour(requestedDirection);
        if (nextTargetNode != nullptr) {
            requestedDirection = Direction::none;
            return nextTargetNode;
        }
    }
    return targetNode->getNeighbour(direction);
}