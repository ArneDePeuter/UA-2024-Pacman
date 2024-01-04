#ifndef PACMANSFML_MENUSTATE_H
#define PACMANSFML_MENUSTATE_H

#include "State.h"
#include <vector>
#include <functional>


class MenuState: public State {
private:
    std::vector<std::function<void()>> functionVec;
    std::vector<sf::Texture> textureVec;
    sf::Sprite sprite;
    int counter;
public:
    MenuState(std::shared_ptr<StateManager> stateManager, const std::vector<std::function<void()>> &functionVec, const std::vector<sf::Texture> &textureVec, int screenWidth, int screenHeight);
public:
    void handleKey(sf::Keyboard::Key key) override;
    void draw(sf::RenderTarget &target) override;
};


#endif //PACMANSFML_MENUSTATE_H
