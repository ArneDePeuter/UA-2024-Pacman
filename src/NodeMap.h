#ifndef PACMAN4_NODEMAP_H
#define PACMAN4_NODEMAP_H

#include <vector>
#include <memory>

#include "PathNode.h"
#include "TypeMap.h"

class NodeMap {
private:
    std::vector<std::vector<std::shared_ptr<PathNode>>> nodeMap;
    std::shared_ptr<PathNode> prisonSpawn;
public:
    NodeMap(const TypeMap &typeMap);
public:
    [[nodiscard]] const std::shared_ptr<PathNode> &getNode(int row, int col) const;
    const std::shared_ptr<PathNode> &getPrisonSpawn() const;
};


#endif //PACMAN4_NODEMAP_H
