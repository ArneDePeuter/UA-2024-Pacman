#include "MenuState.h"
#include <utility>
#include <iostream>
#include "../singleton/SFMLContainer.h"

MenuState::MenuState(std::shared_ptr<StateManager> stateManager, const std::vector<std::function<void()>> &functionVec, const std::vector<sf::Texture> &textureVec, int screenWidth, int screenHeight)
: State(std::move(stateManager)), functionVec(functionVec), textureVec(textureVec), counter(0) {
    sprite.setTextureRect(sf::IntRect(0,0,screenWidth,screenHeight));
    sprite.setTexture(textureVec[counter]);
}

void MenuState::draw(sf::RenderTarget &target) {
    target.draw(sprite);
}

void MenuState::handleKey(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::W:
        case sf::Keyboard::Up:
            counter ++;
            if (counter > textureVec.size() - 1) {
                counter = 0;
            }
            sprite.setTexture(textureVec[counter]);
            break;
        case sf::Keyboard::S:
        case sf::Keyboard::Down:
            counter--;
            if (counter < 0) {
                counter = (int)textureVec.size() - 1;
            }
            sprite.setTexture(textureVec[counter]);
            break;
        case sf::Keyboard::Enter:
        case sf::Keyboard::Space:
            if (counter < functionVec.size()) {
                functionVec[counter]();
            }
            break;
        default:
            return;
    }
}

