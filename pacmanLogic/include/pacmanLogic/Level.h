#ifndef PACMAN4_LEVEL_H
#define PACMAN4_LEVEL_H

#include "enum/Direction.h"
#include "datastruct/Pos.h"
#include "model/Pacman.h"
#include "model/Ghost.h"
#include "./Map.h"
#include <memory>
#include <forward_list>
#include "factory/ViewFactory.h"
#include "Score.h"
#include <string>

class Level {
private:
    std::string levelName;
    std::shared_ptr<Pacman> pacman;
    std::forward_list<std::shared_ptr<Ghost>> ghosts;
    std::shared_ptr<ViewFactory> viewFactory;
    std::forward_list<std::shared_ptr<Consumable>> consumed;
    Map map;
    std::shared_ptr<Score> score;
    int lives;
    bool gameOver;
    bool gameWon;
public:
    Level(const std::string &levelName, std::shared_ptr<Pacman> pacman, std::forward_list<std::shared_ptr<Ghost>> ghosts, Map map, std::shared_ptr<Score> score, int lives, std::shared_ptr<ViewFactory> viewFactory);
public:
    /**
     * Request a direction for the pacmanLogic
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
     * Applies an effect to every ghost in the game
     * @param state
     * @param duration
     */
    void applyGlobalGhostEffect(GhostState state, float duration);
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
    /**
     * Get the levelName
     * @return
     */
    [[nodiscard]] const std::string &getLevelName() const;
};


#endif //PACMAN4_LEVEL_H
