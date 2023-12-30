#include "Level.h"

Level::Level(const std::shared_ptr<Pacman> &pacman, const std::forward_list<std::shared_ptr<Ghost>> &ghosts, const TypeMap &typeMap, const std::shared_ptr<Score> &score)
: pacman(pacman), ghosts(ghosts), typeMap(typeMap), score(score) {}

void Level::requestDirection(Direction direction) {
    pacman->requestDirection(direction);
}

void Level::tick(float deltaTimeSeconds) {
    pacman->updatePosition(deltaTimeSeconds);

    for (const auto &ghost: ghosts) {
        ghost->updatePath();
        ghost->updatePosition(deltaTimeSeconds);
    }
}

void Level::interactMap(float x, float y) {
    Pos pacmanPos = pacman->getPos();
    int pacXRound = (int)std::roundf(pacmanPos.getX());
    int pacYRound = (int)std::roundf(pacmanPos.getY());

    switch (typeMap.get(pacXRound, pacYRound)) {
        case MapType::coin:
            score->addScore(10);
            typeMap.set(pacXRound, pacYRound, MapType::air);
            break;
        case MapType::fruit:
            score->addScore(100);
            typeMap.set(pacXRound, pacYRound, MapType::air);
            break;
        case MapType::iceBlock:
            score->addScore(50);
            typeMap.set(pacXRound, pacYRound, MapType::air);
            break;
        default:
            return;
    }
}


