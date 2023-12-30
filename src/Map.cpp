#include "Map.h"

Map::Map(const std::vector<std::vector<MapType>> &typeMap)
: width((int)typeMap.at(0).size()), height((int)typeMap.size()), typeMap(typeMap) {

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            MapType type = getMapType(x, y);
            if (type == MapType::wall) continue;

            if (x > 0 && x < width && y > 0 && y < height) {
                bool top = getMapType(x, y-1) == MapType::wall;
                bool bottom = getMapType(x, y+1) == MapType::wall;
                bool left = getMapType(x-1, y) == MapType::wall;
                bool right = getMapType(x+1, y) == MapType::wall;

                if ((top ^ bottom) || (left ^ right) || (!top && !bottom && !left && !right)) {
                    std::shared_ptr<PathNode> newNode = std::make_shared<PathNode>(Pos((float)x,(float)y));
                    nodeMap[y][x] = newNode;
                    if (type == MapType::prisonSpawn) {
                        prisonSpawn = newNode;
                    }
                }
            }
        }
    }

    // connect pathNodes properly horizontal
    for (int y = 0; y < height; y++) {
        std::shared_ptr<PathNode> prevNode;
        for (int x = 0; x < width; x++) {
            std::shared_ptr<PathNode> currNode = nodeMap[y][x];
            if (currNode == nullptr) {
                if (getMapType(x,y) == MapType::wall) {
                    prevNode = nullptr;
                }
                continue;
            }

            if (prevNode != nullptr) {
                prevNode->setNeighbour(Direction::right, currNode);
                currNode->setNeighbour(Direction::left, prevNode);
            }
            prevNode = currNode;
        }
    }

    // connect pathNodes properly vertical
    for (int x = 0; x < width; x++) {
        std::shared_ptr<PathNode> prevNode;
        for (int y = 0; y < height; y++) {
            std::shared_ptr<PathNode> currNode = nodeMap[y][x];
            if (currNode == nullptr) {
                if (getMapType(x,y) == MapType::wall) {
                    prevNode = nullptr;
                }
                continue;
            }

            if (prevNode != nullptr) {
                if (getMapType(x,y) != MapType::gate) {
                    prevNode->setNeighbour(Direction::down, currNode);
                }
                currNode->setNeighbour(Direction::up, prevNode);
            }
            prevNode = currNode;
        }
    }
}

MapType Map::getMapType(int row, int col) const {
    return typeMap[col][row];
}

const std::shared_ptr<PathNode> &Map::getNode(int row, int col) const {
    return nodeMap[col][row];
}