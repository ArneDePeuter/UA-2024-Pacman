#include "StateManager.h"
#include <utility>

StateManager::StateManager(StateFactory stateFactory)
: stateFactory(std::move(stateFactory)) {}

std::shared_ptr<State> StateManager::getCurrentState() {
    return stateStack.top();
}

void StateManager::pop() {
    stateStack.pop();
}

void StateManager::pushMenuState() {
    stateStack.push(stateFactory.createMenuState(this));
}

void StateManager::pushPlayingState(const std::string &levelFile) {
    stateStack.push(stateFactory.createLevelState(this, levelFile));
}