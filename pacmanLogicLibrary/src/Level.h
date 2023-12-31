#ifndef PACMAN4_LEVEL_H
#define PACMAN4_LEVEL_H

#include "./enum/Direction.h"
#include "./enum/MapType.h"
#include "./datastruct/Pos.h"
#include "Pacman.h"
#include "Ghost.h"
#include "./TypeMap.h"
#include "./Score.h"
#include <memory>
#include <forward_list>

class Level {
private:
    std::shared_ptr<Pacman> pacman;
    std::forward_list<std::shared_ptr<Ghost>> ghosts;
    TypeMap typeMap;
    std::shared_ptr<Score> score;
public:
    Level(const std::shared_ptr<Pacman> &pacman, const std::forward_list<std::shared_ptr<Ghost>> &ghosts,
          const TypeMap &typeMap, const std::shared_ptr<Score> &score);

public:
    /**
     * Request a direction for the pacmanLogicLibrary
     * @param direction
     */
    void requestDirection(Direction direction);
    /**
     * Tick the game by a given deltaTime
     * @param deltaTimeSeconds
     */
    void tick(float deltaTimeSeconds);
private:
    /**
     * Interact with the map at a given position
     * @param x
     * @param y
     */
    void interactMap(float x, float y);
};


#endif //PACMAN4_LEVEL_H
