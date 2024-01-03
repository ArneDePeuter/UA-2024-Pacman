#include "../../include/pacmanLogic/model/Entity.h"

Entity::Entity(std::shared_ptr<PathNode> startNode, float speed)
: Model(Pos(startNode->getPos().getX(), startNode->getPos().getY())), speed(speed), targetNode(nullptr), lastNode(std::move(startNode)), direction(Direction::none) {}

void Entity::updatePosition(float deltaTimeSeconds) {
    float distance = speed * deltaTimeSeconds;
    float distanceToTarget, smallestDistance;

    if (targetNode == nullptr) {
        setTargetNode(getNextTargetNode());
        if (targetNode == nullptr) return;
    }

    Direction prevDir = getDirection();
    while (distance > 0 && targetNode != nullptr) {
        distanceToTarget = getDist(*targetNode);
        smallestDistance = std::min(distance, distanceToTarget);

        move(smallestDistance);
        distance -= smallestDistance;

        if (smallestDistance == distanceToTarget) {
            lastNode = targetNode;
            setTargetNode(getNextTargetNode());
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

void Entity::setTargetNode(const std::shared_ptr<PathNode> &newTargetNode) {
    targetNode = newTargetNode;
    updateDirection();
}

void Entity::updateDirection() {
    Direction b4 = direction;
    if (targetNode == nullptr) {
        direction = Direction::none;
    } else {
        Pos targetPos = targetNode->getPos();
        bool verticalMovement = targetPos.getX() == pos.getX();
        if (verticalMovement) {
            if (targetPos.getX() < pos.getX()) {
                direction = Direction::left;
            } else {
                direction = Direction::right;
            }
        } else {
            if (targetPos.getY() < pos.getY()) {
                direction = Direction::up;
            } else {
                direction = Direction::right;
            }
        }
    }
    if (b4 != direction) {
        notify(SubjectEvent::changedDirection);
    }
}

std::shared_ptr<PathNode> Entity::getLastNode() const {
    return lastNode;
}

std::shared_ptr<PathNode> Entity::getTargetNode() const {
    return targetNode;
}

