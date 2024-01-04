#ifndef PACMANSFML_STATEMANAGER_H
#define PACMANSFML_STATEMANAGER_H

#include <memory>
#include <stack>

class State;
class Game;

class StateManager {
private:
    std::stack<std::unique_ptr<State>> stateStack;
public:
    StateManager() = default;
public:
    /**
     * Push a new state to the stack
     * @param state
     */
    void push(std::unique_ptr<State> state);
    /**
     * Pop a state from the stack
     */
    void pop();
    /**
     * Get the top state of the stack
     * @return
     */
    State &top();
};


#endif //PACMANSFML_STATEMANAGER_H
