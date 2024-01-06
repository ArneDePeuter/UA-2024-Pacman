#include "Paused.h"
#include <iostream>
#include "../singleton/SFMLContainer.h"
#include <utility>
#include "../singleton/Config.h"

Paused::Paused(std::shared_ptr<StateManager> stateManager)
: MenuState(std::move(stateManager)) {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    functionVec = {
            [this](){
                this->stateManager->pop();
            },
            []{
                std::cout << "options\n" << std::endl;
            },
            [this](){
                this->stateManager->nPop(2);
            }
    };

    textureVec = SFMLContainer::getInstance().getPausedTextures();
    sprite.setTexture((*textureVec)[counter]);
    sf::Vector2u textureSize = (*textureVec)[counter].getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);
}