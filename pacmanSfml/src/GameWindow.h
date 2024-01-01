#ifndef PACMAN4_GAME_H
#define PACMAN4_GAME_H

#include "./state/StateManager.h"
#include "./Stopwatch.h"

class GameWindow {
    int screenWidth;
    int screenHeight;
    Stopwatch stopwatch;

    StateManager stateManager;
    bool running;
    sf::RenderWindow window;
public:
    GameWindow(int screenWidth, int screenHeight, int fps, const StateManager &stateManager);
public:
    void start();
private:
    void updateLoop();
    void renderLoop();
};


#endif //PACMAN4_GAME_H
