#ifndef PACMANSFML_MENUSTATE_H
#define PACMANSFML_MENUSTATE_H

#include "State.h"
#include <vector>
#include <functional>


class MenuState: public State {
protected:
    std::vector<std::function<void()>> functionVec;
    std::shared_ptr<std::vector<sf::Texture>> textureVec;
    sf::Sprite sprite;
    int counter;
public:
    MenuState(std::shared_ptr<StateManager> stateManager);
public:
    void handleKey(sf::Keyboard::Key key) override;
    void draw(sf::RenderTarget &target) override;
};


#endif //PACMANSFML_MENUSTATE_H
