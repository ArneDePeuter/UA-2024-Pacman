#include "MainMenu.h"
#include <iostream>
#include "../singleton/SFMLContainer.h"
#include <utility>
#include "PlayingState.h"

MainMenu::MainMenu(std::shared_ptr<StateManager> stateManager, int screenWidth, int screenHeight)
: MenuState(std::move(stateManager)) {
    functionVec = {
        [](){
            std::cout << "test\n";
        },
        [this, screenWidth, screenHeight](){
            std::unique_ptr<PlayingState> playing = std::make_unique<PlayingState>(
                    std::move(this->stateManager),
                    "./assets/levels/default.json",
                    screenWidth,
                    screenHeight,
                    27,
                    30
            );
            this->stateManager->push(std::move(playing));
        }
    };

    textureVec = SFMLContainer::getInstance().getMainTextures();
    sprite.setTextureRect(sf::IntRect(0,0,screenWidth,screenHeight));
    sprite.setTexture((*textureVec)[counter]);
}

