#include "Level.h"

Level::Level(const std::shared_ptr<Pacman> &pacman, const std::forward_list<std::shared_ptr<Ghost>> &ghosts, const Map &map, const std::shared_ptr<Score> &score)
: pacman(pacman), ghosts(ghosts), map(map), score(score) {}

void Level::requestDirection(Direction direction) {
    pacman->requestDirection(direction);
}

void Level::tick(float deltaTimeSeconds) {
    pacman->updatePosition(deltaTimeSeconds);

    for (const auto &ghost: ghosts) {
        ghost->updatePath();
        ghost->updatePosition(deltaTimeSeconds);
    }

    std::shared_ptr<Consumable> consumable = map.getConsumable(pacman->getPos());
    if (consumable != nullptr) {
        consumable->consume(this);
        map.removeConsumable(consumable);
    }
}



