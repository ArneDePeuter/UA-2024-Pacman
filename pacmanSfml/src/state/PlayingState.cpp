#include "PlayingState.h"
#include <utility>
#include <iostream>
#include "GameEnd.h"
#include "../singleton/Config.h"
#include <pacmanLogic/singleton/Leaderboard.h>
#include "../singleton/SFMLContainer.h"
#include <sstream>
#include "Paused.h"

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

    std::shared_ptr<sf::Texture> texture = SFMLContainer::getInstance().getPlayTexture();
    sprite.setTexture(*texture);
    sf::Vector2u textureSize = texture->getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);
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
        case sf::Keyboard::BackSpace:
            stateManager->push(std::make_unique<Paused>(stateManager)); break;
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

void PlayingState::updateAnimations(float deltaTimeSeconds) {
    levelViewManager->updateAnimations(deltaTimeSeconds);
}


void PlayingState::draw(sf::RenderTarget &target) {
    target.draw(sprite);
    levelViewManager->draw(target);

    std::stringstream ss;
    ss << std::fixed;
    ss.precision(2);
    ss << level->getScore();

    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    sf::Text scoreText = SFMLContainer::getInstance().createText(ss.str(), 16);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(screenWidth*0.1f,screenHeight*0.1f);
    target.draw(scoreText);
}