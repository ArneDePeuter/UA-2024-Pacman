#include "PlayingState.h"
#include <utility>
#include <iostream>

PlayingState::PlayingState(std::shared_ptr<StateManager> stateManager, const std::string &levelFile, int screenWidth, int screenHeight, int mapWidth, int mapHeight)
: State(std::move(stateManager)) {
    float playSize = (float)screenHeight * .8f;
    float x = ((float)screenWidth - playSize)/2;
    float y = ((float)screenHeight - playSize)/2;

    std::shared_ptr<Camera> cam = std::make_shared<Camera>(
            x,y,
            screenWidth,screenHeight,
            mapWidth,mapHeight
    );
    levelViewManager = std::make_shared<LevelViewManager>(cam);
    level = std::make_shared<Level>(LevelFactory::fromJson(levelFile, levelViewManager));
}

void PlayingState::handleKey(sf::Keyboard::Key key) {
    switch (key)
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

void PlayingState::update(float deltaTimeSeconds) {
    level->tick(deltaTimeSeconds);
    levelViewManager->update(deltaTimeSeconds);
}

void PlayingState::draw(sf::RenderTarget &target) {
    levelViewManager->draw(target);
}