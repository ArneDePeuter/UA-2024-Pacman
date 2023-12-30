#include "Level.h"

void Level::requestDirection(Direction direction) {
    pacman.requestDirection(direction);
}

void Level::tick(float deltaTimeSeconds) {
    pacman.updatePosition(deltaTimeSeconds);

    blinky.updatePosition(deltaTimeSeconds);
}

void Level::interactMap(float x, float y) {
    Pos pacmanPos = pacman.getPos();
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
        default:
            return;
    }

}

