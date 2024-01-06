#include "MainMenu.h"
#include <iostream>
#include "../singleton/SFMLContainer.h"
#include <utility>
#include "PlayingState.h"
#include "../singleton/Config.h"

MainMenu::MainMenu(std::shared_ptr<StateManager> stateManager)
: MenuState(std::move(stateManager)) {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    functionVec = {
        [this](){
            this->stateManager->push(std::make_shared<PlayingState>(
                    this->stateManager,
                    "./assets/levels/default.json",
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

