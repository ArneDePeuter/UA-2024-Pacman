#ifndef PACMANSFMLLIBRARY_STATEMANAGER_H
#define PACMANSFMLLIBRARY_STATEMANAGER_H

#include <stack>
#include "State.h"
#include <memory>
#include "../factory/StateFactory.h"

class StateManager {
private:
    std::stack<std::unique_ptr<State>> stateStack;
    StateFactory stateFactory;
public:
    explicit StateManager(const StateFactory &stateFactory);
public:
    /**
     * Returns a reference to the current state
     * @return
     */
    State &getCurrentState();
    /**
     * Removes the last state from the stack.
     */
    void pop();
};

#endif //PACMANSFMLLIBRARY_STATEMANAGER_H
