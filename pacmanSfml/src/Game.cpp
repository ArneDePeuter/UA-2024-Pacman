#include "Game.h"
#include <thread>
#include "./state/State.h"
#include "./state/MainMenu.h"
#include "./singleton/Config.h"

Game::Game(int fps, int ups)
: running(true) {
    stateManager = std::make_shared<StateManager>();

    stateManager->push(std::make_unique<MainMenu>(stateManager));

    if (fps > 0) {
        renderStopwatch = Stopwatch(std::chrono::seconds(1/fps));
    } // else use default constructor

    if (ups > 0) {
        updateStopwatch = Stopwatch(std::chrono::seconds(1/ups));
    } // else use default constructor
}

void Game::start() {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    window.create(sf::VideoMode(screenWidth, screenHeight), "Pacman");
    window.setActive(true);
    running = true;

    std::thread renderThread(&Game::renderLoop, this);

    updateLoop();
    renderThread.join();

    window.close();
}

void Game::updateLoop() {
    updateStopwatch.prepare();
    while (running) {
        sf::Event event{};
        if (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                running = false;
                break;
            } else if (event.type == sf::Event::KeyPressed) {
                mt.lock();
                stateManager->top()->handleKey(event.key.code);
                mt.unlock();
            }
        }
        mt.lock();
        stateManager->top()->update(updateStopwatch.getDeltaTimeSeconds());
        mt.unlock();
        updateStopwatch.tick();
    }
}

void Game::renderLoop() {
    renderStopwatch.prepare();
    while (running) {
        window.clear();
        mt.lock();
        stateManager->top()->draw(window);
        stateManager->top()->updateAnimations(renderStopwatch.getDeltaTimeSeconds());
        mt.unlock();
        window.display();
        renderStopwatch.tick();
    }
}

