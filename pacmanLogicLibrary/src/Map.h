#ifndef PACMANLOGICLIBRARY_MAP_H
#define PACMANLOGICLIBRARY_MAP_H

#include <vector>
#include "model/consumable/Consumable.h"
#include "model/other/PathNode.h"

class Map {
private:
    int width;
    int height;
    std::vector<std::vector<std::shared_ptr<Consumable>>> consumables;
    int consumableCount;
    std::vector<std::vector<std::shared_ptr<PathNode>>> pathNodes;
    std::shared_ptr<PathNode> ghostRespawn;
public:
    Map(int width, int height);
    /**
     * Add a given consumable to the map
     * @param consumable
     */
    void addConsumable(const std::shared_ptr<Consumable> &consumable);
    /**
     * Add a given pathNode to the map
     * @param pathNode
     */
    void addPathNode(const std::shared_ptr<PathNode> &pathNode);
    /**
     * Remove a given consumable from the map.
     * @param pathNode
     */
    void removeConsumable(const std::shared_ptr<Consumable> &consumable);
    /**
     * Set the ghost respawn node
     * @param newGhostRespawn
     */
    void setGhostRespawn(const std::shared_ptr<PathNode> &newGhostRespawn);
public:
    /**
     * Retrieve a consumable at a given positions
     * @param pos
     * @return
     */
    [[nodiscard]] const std::shared_ptr<Consumable> &getConsumable(const Pos &pos) const;
    /**
     * Retrieve a pathNode at a given positions
     * @param pos
     * @return
     */
    [[nodiscard]] const std::shared_ptr<PathNode> &getPathNode(const Pos &pos) const;
    /**
     * Get the ghost respawn node
     * @return
     */
    [[nodiscard]] const std::shared_ptr<PathNode> &getGhostRespawn() const;
    /**
     * Returns true if the map has consumables
     * @return
     */
    [[nodiscard]] bool hasConsumables() const;
};


#endif //PACMANLOGICLIBRARY_MAP_H
