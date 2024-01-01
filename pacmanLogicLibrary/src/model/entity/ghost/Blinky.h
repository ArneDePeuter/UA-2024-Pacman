#ifndef PACMAN4_BLINKY_H
#define PACMAN4_BLINKY_H

#include "Ghost.h"
#include "model/entity/Pacman.h"

class Blinky: public Ghost {
private:
    std::shared_ptr<Pacman> pacman;
public:
    Blinky(const std::shared_ptr<PathNode> &startNode, float speed, const std::shared_ptr<PathNode> &respawn, GhostState state, float durationSeconds, bool forceFinish, const std::shared_ptr<Pacman> &pacman);
public:
    /**
     * Get the target for the case state
     */
    [[nodiscard]] const std::shared_ptr<PathNode> &getChaseTarget() const override;
};


#endif //PACMAN4_BLINKY_H
