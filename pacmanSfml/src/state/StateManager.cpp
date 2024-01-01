#include "StateManager.h"

State &StateManager::getCurrentState() {
    return *stateStack.top();
}

void StateManager::push(std::unique_ptr<State> newState) {
    stateStack.push(std::move(newState));
}

void StateManager::pop() {
    stateStack.pop();
}