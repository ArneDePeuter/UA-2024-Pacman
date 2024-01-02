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
    explicit StateManager(StateFactory stateFactory);
public:
    /**
     * Returns the current state
     * @return
     */
    std::shared_ptr<State> getCurrentState();
    /**
     * Removes the last state from the stack.
     */
    void pop();
public:
    /**
     * Push menu state to the stack
     */
    void pushMenuState();
    /**
     * Push playing state to the stack with a given level file
     * @param levelFile
     */
    void pushPlayingState(const std::string &levelFile);
};

#endif //PACMANSFMLLIBRARY_STATEMANAGER_H
