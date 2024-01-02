#include "Game.h"
#include <pacmanLogic/factory/LevelFactory.h>
#include <thread>
#include "./singleton/Camera.h"
#include "./singleton/SFMLContainer.h"

Game::Game(int screenWidth, int screenHeight, int fps, int ups, const std::string &leaderBoardFile)
: screenWidth(screenWidth), screenHeight(screenHeight), leaderBoard(leaderBoardFile), running(true), levelPaused(false) {
    if (fps > 0) {
        renderStopwatch = Stopwatch(std::chrono::seconds(1/fps));
    } // else use default constructor

    if (ups > 0) {
        updateStopwatch = Stopwatch(std::chrono::seconds(1/fps));
    } // else use default constructor
}

void Game::start() {
    window.create(sf::VideoMode(screenWidth, screenHeight), "Pacman");
    window.setActive(true);
    running = true;

    std::thread renderThread(&Game::renderLoop, this);

    updateLoop();
    renderThread.join();

    window.close();
}

void Game::loadLevel(const std::string &levelFile, const std::string &sfmlFolder, int mapWidth, int mapHeight) {
    Camera::getInstance().setWindowContext(WindowContext(screenWidth, screenHeight, mapWidth, mapHeight));
    SFMLContainer::getInstance().setTargetFolder(sfmlFolder);
    levelView = std::make_shared<LevelView>();
    level = std::make_shared<Level>(LevelFactory::fromJson(levelFile, levelView));
    levelView->setLevel(level);
}

void Game::updateLoop() {
    updateStopwatch.prepare();
    while (running) {
        sf::Event event{};
        if (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                running = false;
                break;
            }
        }
        if (!levelPaused && level != nullptr) {
            level->tick(updateStopwatch.getDeltaTimeSeconds());
        }
        updateStopwatch.tick();
    }
}

void Game::renderLoop() {
    renderStopwatch.prepare();
    while (running) {
        window.clear();
        if (levelView != nullptr) {
            levelView->draw(window);
        }
        window.display();
        renderStopwatch.tick();
    }
}

