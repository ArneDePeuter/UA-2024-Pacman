#include "Blinky.h"

Blinky::Blinky(const std::shared_ptr<PathNode> &startNode, float speed, GhostStateManager state, const std::shared_ptr<PathNode> &prisonNode, const std::shared_ptr<Pacman> &pacman)
: Ghost(startNode, speed, state, prisonNode), pacman(pacman) {}

const std::shared_ptr<PathNode> &Blinky::getChaseTarget() const {
    return pacman->getTargetNode();
}