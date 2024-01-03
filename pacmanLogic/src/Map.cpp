#include "../include/pacmanLogic/Map.h"
#include <utility>

Map::Map(int width, int height): consumableCount(0) {
    consumables = std::vector<std::vector<std::shared_ptr<Consumable>>>(height, std::vector<std::shared_ptr<Consumable>>(width, nullptr));
    pathNodes = std::vector<std::vector<std::shared_ptr<PathNode>>>(height, std::vector<std::shared_ptr<PathNode>>(width, nullptr));
}

void Map::addConsumable(std::shared_ptr<Consumable> consumable) {
    consumableCount++;
    Pos pos = consumable->getPos();
    consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] = std::move(consumable);
}

void Map::addPathNode(std::shared_ptr<PathNode> pathNode) {
    Pos pos = pathNode->getPos();
    pathNodes[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] = std::move(pathNode);
}

void Map::removeConsumable(const std::shared_ptr<Consumable>& consumable) {
    if (consumable == nullptr) return;
    Pos pos = consumable->getPos();
    if (consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] != nullptr) {
        consumableCount--;
        consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())] = nullptr;
    }
}

std::shared_ptr<Consumable> Map::getConsumable(const Pos &pos) const {
    return consumables[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())];
}

std::shared_ptr<PathNode> Map::getPathNode(const Pos &pos) const {
    return pathNodes[(int)std::roundf(pos.getY())][(int)std::roundf(pos.getX())];
}

std::shared_ptr<PathNode> Map::getGhostRespawn() const {
    return ghostRespawn;
}

void Map::setGhostRespawn(std::shared_ptr<PathNode> newGhostRespawn) {
    ghostRespawn = std::move(newGhostRespawn);
}

bool Map::hasConsumables() const {
    return consumableCount > 0;
}
