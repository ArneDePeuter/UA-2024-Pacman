#include "StateManager.h"

StateManager::StateManager(const StateFactory &stateFactory)
: stateFactory(stateFactory) {
    stateStack.push(stateFactory.createMenuState(this));
}

const std::shared_ptr<State> &StateManager::getCurrentState() {
    return stateStack.top();
}

void StateManager::pop() {
    stateStack.pop();
}

void StateManager::pushPlayingState(const std::string &levelFile) {
    stateStack.push(stateFactory.createLevelState(this, levelFile));
}