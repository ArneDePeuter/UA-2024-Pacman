#include "StateFactory.h"
#include <iostream>

StateFactory::StateFactory(const SFMLFactory &sfmlFactory, int screenWidth, int screenHeight)
: sfmlFactory(sfmlFactory), screenWidth(screenWidth), screenHeight(screenHeight) {}

std::shared_ptr<State> StateFactory::createMenuState(StateManager *stateManager) const {
    std::forward_list<Button> buttons;

    Button testButton = sfmlFactory.createButton(
        (float)screenWidth*0.1f,
        (float)screenHeight*0.8f,
    (float)screenWidth*0.8f,
    (float)screenHeight*0.1f,
"test",
        [] {
            std::cout << "test" << std::endl;
        }
    );
    buttons.push_front(testButton);

    return std::make_unique<State>(stateManager, buttons);
}

