#include "MenuState.h"
#include <utility>
#include <iostream>
#include "../singleton/SFMLContainer.h"

MenuState::MenuState(std::shared_ptr<StateManager> stateManager)
: State(std::move(stateManager)), functionVec(), textureVec(), counter(0) {}

void MenuState::draw(sf::RenderTarget &target) {
    target.draw(sprite);
}

void MenuState::handleKey(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::W:
        case sf::Keyboard::Up:
            counter--;
            if (counter < 0) {
                counter = (int)textureVec->size() - 1;
            }
            sprite.setTexture((*textureVec)[counter]);
            break;
        case sf::Keyboard::S:
        case sf::Keyboard::Down:
            counter ++;
            if (counter > textureVec->size() - 1) {
                counter = 0;
            }
            sprite.setTexture((*textureVec)[counter]);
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

