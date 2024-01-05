#include "../../include/pacmanLogic/model/Pacman.h"
#include <utility>

Pacman::Pacman(std::shared_ptr<PathNode> startNode, float speed)
: Entity(std::move(startNode), speed), requestedDirection(Direction::none) {}

void Pacman::requestDirection(Direction newDirection) {
    if (newDirection == getOpposite(direction)) {
        lastNode = getTargetNode();
        setDirection(newDirection);
    } else {
        requestedDirection = newDirection;
    }
}

void Pacman::updateDirection() {
    if (requestedDirection != Direction::none) {
        std::shared_ptr<PathNode> nextTargetNode = lastNode->getNeighbour(requestedDirection);
        if (nextTargetNode != nullptr) {
            if (nextTargetNode->isWalkableByPacman()) {
                setDirection(requestedDirection);
                requestedDirection = Direction::none;
            }
        }
    }
    if (lastNode->getNeighbour(direction) == nullptr && direction != Direction::none) {
        setDirection(Direction::none);
    }
}
