#include "MainMenu.h"
#include <iostream>
#include "../singleton/SFMLContainer.h"
#include <utility>

MainMenu::MainMenu(std::shared_ptr<StateManager> stateManager, int screenWidth, int screenHeight)
: MenuState(std::move(stateManager),
{
    [](){std::cout << "test\n";}
}, SFMLContainer::getInstance().getMainTextures(), screenWidth, screenHeight) {}

