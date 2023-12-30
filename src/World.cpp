#include "World.h"

void World::requestDirection(Direction direction) {
    pacman.requestDirection(direction);
}

void World::tick(float deltaTimeSeconds) {
    pacman.updatePosition(deltaTimeSeconds);

    blinky.updatePosition(deltaTimeSeconds);
}

void World::interactMap(float x, float y) {
    Pos pacmanPos = pacman.getPos();
    int pacXRound = (int)std::roundf(pacmanPos.getX());
    int pacYRound = (int)std::roundf(pacmanPos.getY());

    switch (typeMap.get(pacXRound, pacYRound)) {
        case MapType::coin:


        default:
            return;
    }

}

