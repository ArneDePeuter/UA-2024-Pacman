#ifndef PACMAN4_GAME_H
#define PACMAN4_GAME_H

#include <pacmanLogic/Level.h>
#include <pacmanLogic/Leaderboard.h>
#include "./Stopwatch.h"
#include "./view/LevelView.h"
#include <SFML/Graphics.hpp>

class Game {
    int screenWidth;
    int screenHeight;
    Stopwatch renderStopwatch;
    Stopwatch updateStopwatch;

    std::shared_ptr<Level> level;
    std::shared_ptr<LevelView> levelView;

    Leaderboard leaderBoard;

    sf::RenderWindow window;
    bool running;
    bool levelPaused;
public:
    Game(int screenWidth, int screenHeight, int fps, int ups, const std::string &leaderBoardFile);
public:
    void start();
    void loadLevel(const std::string &levelFile, const std::string &sfmlFolder, int mapWidth, int mapHeight);
private:
    void updateLoop();
    void renderLoop();
};

#endif //PACMAN4_GAME_H
