#ifndef PACMAN4_MAP_H
#define PACMAN4_MAP_H

#include <vector>
#include "./enum/MapType.h"
#include "PathNode.h"
#include <memory>

class Map {
private:
    int width;
    int height;
    std::vector<std::vector<MapType>> typeMap;
    std::vector<std::vector<std::shared_ptr<PathNode>>> nodeMap;
    std::shared_ptr<PathNode> prisonSpawn;
public:
    Map(const std::vector<std::vector<MapType>> &typeMap);
public:
    [[nodiscard]] int getWidth() const;
    [[nodiscard]] int getHeight() const;
    [[nodiscard]] MapType getMapType(int row, int col) const;
    [[nodiscard]] const std::shared_ptr<PathNode> &getNode(int row, int col) const;
};


#endif //PACMAN4_MAP_H
