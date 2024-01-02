#include "../include/pacmanLogic/Map.h"

Map::Map(int width, int height): width(width), height(height), consumableCount(0) {
    consumables = std::vector<std::vector<std::shared_ptr<Consumable>>>(height, std::vector<std::shared_ptr<Consumable>>(width, nullptr));
    pathNodes = std::vector<std::vector<std::shared_ptr<PathNode>>>(height, std::vector<std::shared_ptr<PathNode>>(width, nullptr));
}

void Map::addConsumable(const std::shared_ptr<Consumable> &consumable) {
    consumableCount++;
    Pos pos = consumable->getPos();
    consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] = consumable;
}

void Map::addPathNode(const std::shared_ptr<PathNode> &pathNode) {
    Pos pos = pathNode->getPos();
    pathNodes[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] = pathNode;
}

void Map::removeConsumable(const std::shared_ptr<Consumable> &consumable) {
    Pos pos = consumable->getPos();
    if (consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] != nullptr) {
        consumableCount--;
        consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] = nullptr;
    }
}

const std::shared_ptr<Consumable> &Map::getConsumable(const Pos &pos) const {
    return consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())];
}

const std::shared_ptr<PathNode> &Map::getPathNode(const Pos &pos) const {
    return pathNodes[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())];
}

const std::shared_ptr<PathNode> &Map::getGhostRespawn() const {
    return ghostRespawn;
}

void Map::setGhostRespawn(const std::shared_ptr<PathNode> &newGhostRespawn) {
    Map::ghostRespawn = newGhostRespawn;
}

bool Map::hasConsumables() const {
    return consumableCount > 0;
}
