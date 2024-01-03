#include "../include/pacmanLogic/Level.h"
#include <utility>

Level::Level(std::shared_ptr<Pacman> pacman, std::forward_list<std::shared_ptr<Ghost>> ghosts, Map map, std::shared_ptr<ViewFactory> viewFactory)
: pacman(std::move(pacman)), ghosts(std::move(ghosts)), map(std::move(map)), score(0), gameOver(false), gameWon(false), viewFactory(std::move(viewFactory)) {}

void Level::requestDirection(Direction direction) {
    pacman->requestDirection(direction);
}

void Level::tick(float deltaTimeSeconds) {
    pacman->updatePosition(deltaTimeSeconds);

    for (const auto &ghost: ghosts) {
        ghost->updateState(deltaTimeSeconds);
        ghost->updatePath();
        ghost->updatePosition(deltaTimeSeconds);

        if (pacman->getDist(*ghost) < 1) {
            if (!ghost->isDeadly()) {
                if (ghost->isEdible()) {
                    ghost->requestState(GhostState::killed, 100000, true);
                    addScore(100);
                }
            } else {
                gameOver = true;
            }
        }
    }

    std::shared_ptr<Consumable> consumable = map.getConsumable(pacman->getPos());
    if (consumable != nullptr) {
        consumable->consume(*this);
        map.removeConsumable(consumable);
        if (!map.hasConsumables()) {
            gameWon = true;
        }
    }
}

void Level::addScore(float amount) {
    score += amount;
}

float Level::getScore() const {
    return score;
}

bool Level::isGameOver() const {
    return gameOver;
}

bool Level::isGameWon() const {
    return gameWon;
}

void Level::applyGlobalGhostEffect(GhostState state, float duration, bool forced) {
    for (const auto &ghost: ghosts) {
        ghost->requestState(state, duration, forced);
    }
}
