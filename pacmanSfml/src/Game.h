#ifndef PACMAN4_GAME_H
#define PACMAN4_GAME_H

#include "./Stopwatch.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include "./state/StateManager.h"

class Game {
    Stopwatch renderStopwatch;
    Stopwatch updateStopwatch;

    std::shared_ptr<StateManager> stateManager;

    std::mutex mt;

    sf::RenderWindow window;
    bool running;
public:
    Game(int fps, int ups);
public:
    void start();
private:
    void updateLoop();
    void renderLoop();
};

#endif //PACMAN4_GAME_H
