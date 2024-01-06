#include "PlayingState.h"
#include <utility>
#include <iostream>
#include "GameEnd.h"
#include "../singleton/Config.h"
#include <pacmanLogic/singleton/Leaderboard.h>

PlayingState::PlayingState(std::shared_ptr<StateManager> stateManager, const std::string &levelFile, int mapWidth, int mapHeight)
: State(std::move(stateManager)) {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    float playSize = (float)screenHeight * .9f;
    float x = ((float)screenWidth - playSize)/2;
    float y = ((float)screenHeight - playSize)/2;

    std::shared_ptr<Camera> cam = std::make_shared<Camera>(
            x,y,
            playSize,playSize,
            mapWidth,mapHeight
    );
    levelViewManager = std::make_shared<LevelViewManager>(cam);
    level = std::make_shared<Level>(LevelFactory::fromJson(levelFile, levelViewManager));
}

void PlayingState::handleKey(sf::Keyboard::Key key) {
    switch (key)
    {
        case sf::Keyboard::Up:
        case sf::Keyboard::W:
            level->requestDirection(Direction::up); break;
        case sf::Keyboard::Down:
        case sf::Keyboard::S:
            level->requestDirection(Direction::down); break;
        case sf::Keyboard::Left:
        case sf::Keyboard::A:
            level->requestDirection(Direction::left); break;
        case sf::Keyboard::Right:
        case sf::Keyboard::D:
            level->requestDirection(Direction::right); break;
        default:
            return;
    }
}

void PlayingState::update(float deltaTimeSeconds) {
    level->tick(deltaTimeSeconds);
    if (level->isGameOver() || level->isGameWon()) {
        stateManager->push(std::make_shared<GameEnd>(
                stateManager,
                level->isGameWon(),
                level->getScore()
        ));
        Leaderboard::getInstance().addScore(level->getScore(), "player1", level->getLevelName());
    }
    levelViewManager->updateAnimations(deltaTimeSeconds);
}

void PlayingState::draw(sf::RenderTarget &target) {
    levelViewManager->draw(target);
}