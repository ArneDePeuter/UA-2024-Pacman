#include "MainMenu.h"
#include <iostream>
#include "../singleton/SFMLContainer.h"
#include <utility>
#include "PlayingState.h"

MainMenu::MainMenu(std::shared_ptr<StateManager> stateManager, int screenWidth, int screenHeight)
: MenuState(std::move(stateManager)) {
    functionVec = {
        [this, screenWidth, screenHeight](){
            this->stateManager->push(std::make_unique<PlayingState>(
                    this->stateManager,
                    "./assets/levels/default.json",
                    screenWidth,
                    screenHeight,
                    27,
                    30
            ));
        },
        [](){
            std::cout << "leaderboard\n";
        },
        [](){
            std::cout << "options\n";
        },
    };

    textureVec = SFMLContainer::getInstance().getMainTextures();
    sprite.setTexture((*textureVec)[counter]);
    sf::Vector2u textureSize = (*textureVec)[counter].getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);
}

