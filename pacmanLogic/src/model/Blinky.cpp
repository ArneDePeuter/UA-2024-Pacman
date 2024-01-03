#include "../../include/pacmanLogic/model/Blinky.h"
#include <utility>

Blinky::Blinky(std::shared_ptr<PathNode> startNode, float speed, std::shared_ptr<PathNode> respawn,
GhostState state, float durationSeconds, std::shared_ptr<Pacman> pacman)
: Ghost(std::move(startNode), speed, std::move(respawn), state, durationSeconds), pacman(std::move(pacman)) {}

std::shared_ptr<PathNode> Blinky::getChaseTarget() const {
    return pacman->getLastNode();
}

