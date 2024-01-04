#include "StateManager.h"
#include <utility>
#include "State.h"

void StateManager::push(std::unique_ptr<State> state) {
    stateStack.push(std::move(state));
}

void StateManager::pop() {
    if (stateStack.size() > 1) {
        stateStack.pop();
    }
}

State &StateManager::top() {
    return *stateStack.top();
}

