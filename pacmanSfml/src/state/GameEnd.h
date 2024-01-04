#ifndef PACMANSFML_GAMEEND_H
#define PACMANSFML_GAMEEND_H

#include "State.h"

class GameEnd: public State {
private:
    sf::Text scoreText;
    sf::Sprite sprite;
public:
    GameEnd(std::shared_ptr<StateManager> stateManager, bool victory, float score, int screenWidth, int screenHeight);
public:
    void handleKey(sf::Keyboard::Key key) override;
    void draw(sf::RenderTarget &target) override;
};


#endif //PACMANSFML_GAMEEND_H
