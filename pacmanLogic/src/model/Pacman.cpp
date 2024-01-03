#include "../../include/pacmanLogic/model/Pacman.h"
#include <utility>

Pacman::Pacman(std::shared_ptr<PathNode> startNode, float speed)
: Entity(std::move(startNode), speed), requestedDirection(Direction::none) {}

void Pacman::requestDirection(Direction newDirection) {
    if (newDirection == getOpposite(direction)) {
        targetNode = targetNode->getNeighbour(newDirection);
    } else {
        requestedDirection = newDirection;
    }
}

std::shared_ptr<PathNode> Pacman::getNextTargetNode() {
    if (requestedDirection != Direction::none) {
        const std::shared_ptr<PathNode> &nextTargetNode = targetNode->getNeighbour(requestedDirection);
        if (nextTargetNode != nullptr) {
            requestedDirection = Direction::none;
            return nextTargetNode;
        }
    }
    return targetNode->getNeighbour(direction);
}