#ifndef PACMAN4_LEVEL_H
#define PACMAN4_LEVEL_H

#include "./enum/Direction.h"
#include "./datastruct/Pos.h"
#include "model/entity/Pacman.h"
#include "model/entity/ghost/Ghost.h"
#include "./Map.h"
#include <memory>
#include <forward_list>
#include "./factory/ViewFactory.h"

class Level {
private:
    std::shared_ptr<Pacman> pacman;
    std::forward_list<std::shared_ptr<Ghost>> ghosts;
    ViewFactory *viewFactory;
    Map map;
    float score;
    bool gameOver;
    bool gameWon;
public:
    Level(const std::shared_ptr<Pacman> &pacman, const std::forward_list<std::shared_ptr<Ghost>> &ghosts, const Map &map, ViewFactory *viewFactory);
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
public:
    /**
     * Add a certain amount to the score
     * @param amount
     */
    void addScore(float amount);
public:
    /**
     * Get the score of the game
     * @return
     */
    [[nodiscard]] float getScore() const;
    /**
     * True if the game is lost
     * @return
     */
    [[nodiscard]] bool isGameOver() const;
    /**
     * True if the game is won
     * @return
     */
    [[nodiscard]] bool isGameWon() const;
};


#endif //PACMAN4_LEVEL_H
