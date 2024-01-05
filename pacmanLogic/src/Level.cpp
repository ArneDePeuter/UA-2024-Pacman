#include "../include/pacmanLogic/Level.h"
#include <utility>

Level::Level(const std::string &levelName, std::shared_ptr<Pacman> pacman, std::forward_list<std::shared_ptr<Ghost>> ghosts, Map map, std::shared_ptr<Score> score, std::shared_ptr<ViewFactory> viewFactory)
: levelName(levelName), pacman(std::move(pacman)), ghosts(std::move(ghosts)), map(std::move(map)), score(std::move(score)), gameOver(false), gameWon(false), viewFactory(std::move(viewFactory)) {}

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
                    ghost->requestState(GhostState::killed, 100000);
                }
            } else {
                gameOver = true;
            }
        }
    }

    std::shared_ptr<Consumable> consumable = map.getConsumable(pacman->getPos());
    if (consumable != nullptr) {
        consumable->applyEffect(*this);
        consumable->consume();
        map.removeConsumable(consumable);
        if (!map.hasConsumables()) {
            gameWon = true;
        }
    }
    score->addPoints(-deltaTimeSeconds * 5);
}

float Level::getScore() const {
    return score->getPoints();
}

bool Level::isGameOver() const {
    return gameOver;
}

bool Level::isGameWon() const {
    return gameWon;
}

void Level::applyGlobalGhostEffect(GhostState state, float duration) {
    for (const auto &ghost: ghosts) {
        ghost->requestState(state, duration);
    }
}

const std::string &Level::getLevelName() const {
    return levelName;
}
