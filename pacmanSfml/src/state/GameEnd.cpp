#include "GameEnd.h"
#include "../singleton/SFMLContainer.h"
#include <utility>

GameEnd::GameEnd(std::shared_ptr<StateManager> stateManager, bool victory, float score, int screenWidth, int screenHeight)
: State(std::move(stateManager)), sprite() {
    std::string s = std::to_string(score);
    scoreText = SFMLContainer::getInstance().createText(s,50);
    scoreText.setPosition(screenWidth/2, screenHeight/2);

    std::shared_ptr<sf::Texture> texture = (victory) ? SFMLContainer::getInstance().getVictoryTexture():SFMLContainer::getInstance().getLossTexture();

    sprite.setTexture(*texture);
    sf::Vector2u textureSize = (*texture).getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);
}


void GameEnd::handleKey(sf::Keyboard::Key key) {
    stateManager->nPop(2);
}

void GameEnd::draw(sf::RenderTarget &target) {
    target.draw(sprite);
    target.draw(scoreText);
}