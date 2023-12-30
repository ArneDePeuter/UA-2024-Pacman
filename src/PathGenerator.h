#ifndef PACMAN4_PATHGENERATOR_H
#define PACMAN4_PATHGENERATOR_H

#include <forward_list>
#include "PathNode.h"

class PathGenerator {
public:
    static std::forward_list<std::shared_ptr<PathNode>> AStar(const std::shared_ptr<PathNode> &start, const std::shared_ptr<PathNode> &end);
    static std::forward_list<std::shared_ptr<PathNode>> RandomPath(const std::shared_ptr<PathNode> &start, int amount);
};


#endif //PACMAN4_PATHGENERATOR_H
