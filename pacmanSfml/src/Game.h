#ifndef PACMAN4_GAME_H
#define PACMAN4_GAME_H

#include <pacmanLogic/Leaderboard.h>
#include "./Stopwatch.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include "./state/StateManager.h"

class Game {
    int screenWidth;
    int screenHeight;
    Stopwatch renderStopwatch;
    Stopwatch updateStopwatch;

    std::shared_ptr<StateManager> stateManager;
    Leaderboard leaderBoard;

    std::mutex mt;

    sf::RenderWindow window;
    bool running;
public:
    Game(int screenHeight, int fps, int ups, const std::string &leaderBoardFile);
public:
    void start();
private:
    void updateLoop();
    void renderLoop();
};

#endif //PACMAN4_GAME_H
