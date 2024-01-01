#ifndef PACMANSFMLLIBRARY_STATEMANAGER_H
#define PACMANSFMLLIBRARY_STATEMANAGER_H

#include <stack>
#include "State.h"
#include <memory>

class StateManager {
private:
    std::stack<std::unique_ptr<State>> stateStack;
public:
    StateManager() = default;
public:
    /**
     * Returns a reference to the current state
     * @return
     */
    State &getCurrentState();
    /**
     * Adds a new state to the stack.
     * @param newState
     */
    void push(std::unique_ptr<State> newState);

    /**
     * Removes the last state from the stack.
     */
    void pop();
};

#endif //PACMANSFMLLIBRARY_STATEMANAGER_H
