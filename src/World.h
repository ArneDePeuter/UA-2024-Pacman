#ifndef PACMAN4_WORLD_H
#define PACMAN4_WORLD_H

#include "./enum/Direction.h"
#include "./enum/MapType.h"
#include "./datastruct/Pos.h"
#include "Pacman.h"
#include "Blinky.h"

class World {
private:
    Pacman pacman;
    Blinky blinky;

public:
    /**
     * Request a direction for the pacman
     * @param dir
     */
    void requestDirection(Direction dir);
    /**
     * Tick the game by a given deltaTime
     * @param deltaTimeSeconds
     */
    void tick(float deltaTimeSeconds);
public:
    /**
     * Get the width of the map
     * @return
     */
    [[nodiscard]] int getMapWidth() const;
    /**
     * Get the height of the map
     * @return
     */
    [[nodiscard]] int getMapHeight() const;
    /**
     * Get the MapType at a certain row and col on the map
     * @param row
     * @param col
     * @return
     */
    [[nodiscard]] MapType getMapType(int row, int col) const;
    /**
     * Get the current position of the pacman
     * @return
     */
    [[nodiscard]] const Pos &getPacmanPos() const;
    /**
     * Get the current pacman Direction
     * @return
     */
    [[nodiscard]] Direction getPacmanDirection() const;
    /**
     * Return the current score of the world
     * @return
     */
    [[nodiscard]] float getScore() const;
};


#endif //PACMAN4_WORLD_H
