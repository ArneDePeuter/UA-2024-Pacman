#include "../../include/pacmanLogic/model/Entity.h"

Entity::Entity(std::shared_ptr<PathNode> startNode, float speed)
: Model(Pos(startNode->getPos().getX(), startNode->getPos().getY())), speed(speed), lastNode(std::move(startNode)), direction(Direction::none) {}

void Entity::updatePosition(float deltaTimeSeconds) {
    float distance = speed * deltaTimeSeconds;
    float distanceToTarget, smallestDistance;

    if (direction == Direction::none) {
        updateDirection();
    }

    while (distance > 0 && direction != Direction::none) {
        std::shared_ptr<PathNode> target = getTargetNode();
        distanceToTarget = getDist(*target);
        smallestDistance = std::min(distance, distanceToTarget);

        move(smallestDistance);
        distance -= smallestDistance;

        if (smallestDistance == distanceToTarget) {
            lastNode = target;
            updateDirection();
        }
    }
}

void Entity::move(float distance) {
    switch (getDirection()) {
        case Direction::up:
            pos.move(0, -distance); break;
        case Direction::down:
            pos.move(0, distance); break;
        case Direction::left:
            pos.move(-distance, 0); break;
        case Direction::right:
            pos.move(distance, 0); break;
        case Direction::none:
            return;
    }
    notify(SubjectEvent::moved);
}

Direction Entity::getDirection() const {
    return direction;
}

std::shared_ptr<PathNode> Entity::getLastNode() const {
    return lastNode;
}

std::shared_ptr<PathNode> Entity::getTargetNode() const {
    return lastNode->getNeighbour(direction);
}

