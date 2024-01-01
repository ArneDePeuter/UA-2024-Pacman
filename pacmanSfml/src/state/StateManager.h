#ifndef PACMANSFMLLIBRARY_STATEMANAGER_H
#define PACMANSFMLLIBRARY_STATEMANAGER_H

#include <stack>
#include <memory>
#include "../factory/StateFactory.h"

class State;

class StateManager {
private:
    std::stack<std::shared_ptr<State>> stateStack;
    StateFactory stateFactory;
public:
    explicit StateManager(const StateFactory &stateFactory);
public:
    /**
     * Returns the current state
     * @return
     */
    const std::shared_ptr<State> &getCurrentState();
    /**
     * Removes the last state from the stack.
     */
    void pop();
};

#endif //PACMANSFMLLIBRARY_STATEMANAGER_H
