#ifndef PACMANSFMLLIBRARY_STATE_H
#define PACMANSFMLLIBRARY_STATE_H

#include "StateManager.h"
#include <SFML/Graphics.hpp>
#include "../factory/SFMLFactory.h"
#include <forward_list>
#include "../Button.h"

class State {
private:
    StateManager *stateManager;
    SFMLFactory *sfmlFactory;
    std::forward_list<std::shared_ptr<Button>> buttons;
public:
    virtual void render(sf::RenderWindow &window);
    virtual void update(float dt) = 0;
    virtual void handleEvent(const sf::Event &event) = 0;
public:
    void clickButtons(float x, float y);
    void renderButtons(sf::RenderWindow &window);
};


#endif //PACMANSFMLLIBRARY_STATE_H
