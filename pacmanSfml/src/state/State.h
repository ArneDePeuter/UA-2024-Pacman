#ifndef PACMANSFMLLIBRARY_STATE_H
#define PACMANSFMLLIBRARY_STATE_H

#include "StateManager.h"
#include <SFML/Graphics.hpp>
#include <forward_list>
#include "../Button.h"

class State {
private:
    StateManager *stateManager;
    std::forward_list<Button> buttons;
public:
    State(StateManager *stateManager, const std::forward_list<Button> &buttons);
public:
    virtual void render(sf::RenderWindow &window);
    virtual void update();
    virtual void handleEvent(const sf::Event &event);
public:
    void clickButtons(float x, float y);
    void renderButtons(sf::RenderWindow &window);
};


#endif //PACMANSFMLLIBRARY_STATE_H
