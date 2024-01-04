#include "StateManager.h"
#include <utility>
#include "State.h"

void StateManager::push(std::shared_ptr<State> state) {
    stateStack.push(std::move(state));
}

void StateManager::pop() {
    if (stateStack.size() > 1) {
        stateStack.pop();
    }
}

void StateManager::nPop(int n) {
    for (int i = 0; i < n; i++) {
        if (stateStack.size() == 1) return;
        stateStack.pop();
    }
}

std::shared_ptr<State> StateManager::top() {
    return stateStack.top();
}

