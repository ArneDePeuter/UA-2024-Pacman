#ifndef PACMANSFMLLIBRARY_STATE_H
#define PACMANSFMLLIBRARY_STATE_H

#include <SFML/Graphics.hpp>
#include <forward_list>
#include "../Button.h"

class StateManager;

class State {
private:
    StateManager *stateManager;
    std::forward_list<Button> buttons;
public:
    State(StateManager *stateManager, const std::forward_list<Button> &buttons);
    ~State() = default;
public:
    virtual void render(sf::RenderWindow &window);
    virtual void update();
    virtual void handleEvent(const sf::Event &event);
public:
    void clickButtons(float x, float y);
    void renderButtons(sf::RenderWindow &window);
};


#endif //PACMANSFMLLIBRARY_STATE_H
