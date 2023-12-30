#ifndef PACMAN4_LEVEL_H
#define PACMAN4_LEVEL_H

#include "./enum/Direction.h"
#include "./enum/MapType.h"
#include "./datastruct/Pos.h"
#include "Pacman.h"
#include "Blinky.h"
#include "./TypeMap.h"
#include "./Score.h"

class Level {
private:
    Pacman pacman;
    Blinky blinky;
    TypeMap typeMap;
    Score *score;
public:
    /**
     * Request a direction for the pacman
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
