#include "GameEnd.h"
#include "../singleton/SFMLContainer.h"
#include <utility>
#include <sstream>
#include "../singleton/Config.h"
#include "../singleton/Mp3.h"

GameEnd::GameEnd(std::shared_ptr<StateManager> stateManager, bool victory, float score)
: State(std::move(stateManager)), sprite() {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    std::stringstream ss;
    ss << std::fixed;
    ss.precision(2);
    ss << score;

    scoreText = SFMLContainer::getInstance().createText( ss.str(),30);
    sf::FloatRect textRect = scoreText.getLocalBounds();
    scoreText.setFillColor(sf::Color::Black);
    scoreText.setOrigin(textRect.width/2,textRect.height/2);
    scoreText.setPosition(screenWidth/2, screenHeight/2);

    std::shared_ptr<sf::Texture> texture;
    if (victory) {
        texture = SFMLContainer::getInstance().getVictoryTexture();
        Mp3::getInstance().playVictory();
    } else {
        texture = SFMLContainer::getInstance().getLossTexture();
        Mp3::getInstance().playLoss();
    }

    sprite.setTexture(*texture);
    sf::Vector2u textureSize = (*texture).getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);
}


void GameEnd::handleKey(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::Enter:
        case sf::Keyboard::Space:
            stateManager->nPop(2);
        default:
            return;
    }
}

void GameEnd::draw(sf::RenderTarget &target) {
    target.draw(sprite);
    target.draw(scoreText);
}