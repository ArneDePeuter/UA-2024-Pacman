#include "StateFactory.h"

std::unique_ptr<State> StateFactory::createMenuState(StateManager *stateManager) const {
    std::forward_list<Button> buttons;
    return std::make_unique<State>(stateManager, buttons);
}
