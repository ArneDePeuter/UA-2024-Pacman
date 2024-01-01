#ifndef PACMAN4_PATHGENERATOR_H
#define PACMAN4_PATHGENERATOR_H

#include <forward_list>
#include "model/other/PathNode.h"

class PathGenerator {
public:
    /**
     * Generate a path between 2 nodes, using the A* pathfinding algorithm
     * @param start
     * @param end
     * @return
     */
    static std::forward_list<std::shared_ptr<PathNode>> AStar(const std::shared_ptr<PathNode> &start, const std::shared_ptr<PathNode> &end);
    /**
     * Generate a random path, param "size" is the size of the generated path
     * @param start
     * @param size
     * @return
     */
    static std::forward_list<std::shared_ptr<PathNode>> RandomPath(const std::shared_ptr<PathNode> &start, int size);
};


#endif //PACMAN4_PATHGENERATOR_H
