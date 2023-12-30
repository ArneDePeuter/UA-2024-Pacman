#include "NodeMap.h"

NodeMap::NodeMap(const TypeMap &typeMap) {
    int width = typeMap.getWidth();
    int height = typeMap.getHeight();

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            MapType type = typeMap.get(x, y);
            if (type == MapType::wall) continue;
            if (x > 0 && x < width && y > 0 && y < height) {
                bool top = typeMap.get(x, y-1) == MapType::wall;
                bool bottom = typeMap.get(x, y+1) == MapType::wall;
                bool left = typeMap.get(x-1, y) == MapType::wall;
                bool right = typeMap.get(x+1, y) == MapType::wall;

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
                if (typeMap.get(x,y) == MapType::wall) {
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
                if (typeMap.get(x,y) == MapType::wall) {
                    prevNode = nullptr;
                }
                continue;
            }

            if (prevNode != nullptr) {
                if (typeMap.get(x,y) != MapType::gate) {
                    prevNode->setNeighbour(Direction::down, currNode);
                }
                currNode->setNeighbour(Direction::up, prevNode);
            }
            prevNode = currNode;
        }
    }
}

const std::shared_ptr<PathNode> &NodeMap::getNode(int row, int col) const {
    return nodeMap[col][row];
}

const std::shared_ptr<PathNode> &NodeMap::getPrisonSpawn() const {
    return prisonSpawn;
}
