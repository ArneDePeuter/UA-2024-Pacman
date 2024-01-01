#include "GameWindow.h"
#include "./factory/StateFactory.h"
#include <thread>

GameWindow::GameWindow(int screenWidth, int screenHeight, int fps, const StateManager &stateManager)
: screenWidth(screenWidth), screenHeight(screenHeight), stateManager(stateManager), running(false) {
    if (fps > 0) {
        stopwatch = Stopwatch(std::chrono::seconds(1/fps));
    } // else use default constructor
}

void GameWindow::start() {
    window.create(sf::VideoMode(screenWidth, screenHeight), "Pacman");
    window.setActive(true);
    running = true;

    std::thread renderThread(&GameWindow::renderLoop, this);

    updateLoop();
    renderThread.join();

    window.close();
}

void GameWindow::updateLoop() {
    while (running) {
        sf::Event event{};
        if (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                running = false;
                break;
            } else {
                stateManager.getCurrentState().handleEvent(event);
            }
        }
        stateManager.getCurrentState().update();
    }
}

void GameWindow::renderLoop() {
    stopwatch.prepare();
    while (running) {
        stateManager.getCurrentState().render(window);
        stopwatch.tick();
    }
}