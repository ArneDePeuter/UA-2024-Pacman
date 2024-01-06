#ifndef PACMANSFML_USERNAMEINPUT_H
#define PACMANSFML_USERNAMEINPUT_H

#include "State.h"

class UserNameInput: public State {
    sf::Sprite sprite;
    std::string username;
    std::string level;
    sf::Text usernameText;
public:
    UserNameInput(std::shared_ptr<StateManager> stateManager, const std::string &level);
public:
    void handleKey(sf::Keyboard::Key key);
    void draw(sf::RenderTarget &target);
private:
    static bool isAlphanumeric(sf::Keyboard::Key key);
    static char getCharacter(sf::Keyboard::Key key);
};
#endif //PACMANSFML_USERNAMEINPUT_H
