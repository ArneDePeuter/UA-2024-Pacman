#ifndef PACMANSFML_STATE_H
#define PACMANSFML_STATE_H

#include <SFML/Graphics.hpp>
#include "StateManager.h"

class State {
protected:
    std::shared_ptr<StateManager> stateManager;
public:
    State(std::shared_ptr<StateManager> stateManager);
    virtual ~State() = default;
public:
    virtual void handleKey(sf::Keyboard::Key key)=0;
    virtual void draw(sf::RenderTarget &target)=0;
    virtual void update(float deltaTimeSeconds);
    virtual void updateAnimations(float deltaTimeSeconds);
};


#endif //PACMANSFML_STATE_H
