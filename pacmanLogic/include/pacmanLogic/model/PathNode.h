#ifndef PACMAN4_PATHNODE_H
#define PACMAN4_PATHNODE_H

#include "Model.h"
#include "../enum/Direction.h"
#include <memory>
#include <unordered_map>

class PathNode: public Model {
private:
    std::unordered_map<Direction, std::shared_ptr<PathNode>> neighbours;
    bool walkAbleByPacman;
public:
    PathNode(const Pos &pos, bool walkAbleByPacman);
    /**
     * Set the neighbour of the given direction. (Overwrites previous set neighbour)
     * @param direction
     * @param pathNode
     */
    void setNeighbour(Direction direction, std::shared_ptr<PathNode> pathNode);
public:
    /**
     * Return the neighbour node of the given direction. (nullptr if no neighbour)
     * @param direction
     * @return
     */
    [[nodiscard]] std::shared_ptr<PathNode> getNeighbour(Direction direction) const;
    /**
     * Wether pacman can walk on/towards this node
     * @return
     */
    [[nodiscard]] bool isWalkableByPacman() const;
};


#endif //PACMAN4_PATHNODE_H
