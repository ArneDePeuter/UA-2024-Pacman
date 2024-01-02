#include "../../include/pacmanLogic/model/Blinky.h"

Blinky::Blinky(const std::shared_ptr<PathNode> &startNode, float speed, const std::shared_ptr<PathNode> &respawn,
               GhostState state, float durationSeconds, bool forceFinish, const std::shared_ptr<Pacman> &pacman)
: Ghost(startNode, speed, respawn, state, durationSeconds, forceFinish), pacman(pacman) {}

const std::shared_ptr<PathNode> &Blinky::getChaseTarget() const {
    return pacman->getTargetNode();
}

