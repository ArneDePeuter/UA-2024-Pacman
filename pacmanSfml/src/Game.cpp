#include "Game.h"
#include <pacmanLogic/factory/LevelFactory.h>
#include <thread>
#include "./singleton/SFMLContainer.h"

Game::Game(int screenWidth, int screenHeight, int fps, int ups, const std::string &leaderBoardFile)
: screenWidth(screenWidth), screenHeight(screenHeight), leaderBoard(leaderBoardFile), running(true), levelPaused(false) {
    if (fps > 0) {
        renderStopwatch = Stopwatch(std::chrono::seconds(1/fps));
    } // else use default constructor

    if (ups > 0) {
        updateStopwatch = Stopwatch(std::chrono::seconds(1/ups));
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
    SFMLContainer::getInstance().setTargetFolder(sfmlFolder);
    levelViewManager = std::make_shared<LevelViewManager>(screenWidth, screenHeight, mapWidth, mapHeight);
    level = std::make_shared<Level>(LevelFactory::fromJson(levelFile, levelViewManager));
    levelViewManager->setLevel(level);
}

void Game::updateLoop() {
    updateStopwatch.prepare();
    while (running) {
        sf::Event event{};
        if (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                running = false;
                break;
            } else if (event.type == sf::Event::KeyPressed && level != nullptr) {
                switch (event.key.code)
                {
                    case sf::Keyboard::Up:
                        level->requestDirection(Direction::up); break;
                    case sf::Keyboard::Down:
                        level->requestDirection(Direction::down); break;
                    case sf::Keyboard::Left:
                        level->requestDirection(Direction::left); break;
                    case sf::Keyboard::Right:
                        level->requestDirection(Direction::right); break;
                    default:
                        return;
                }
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
        if (levelViewManager != nullptr) {
            levelViewManager->draw(window);
        }
        window.display();
        renderStopwatch.tick();
    }
}

