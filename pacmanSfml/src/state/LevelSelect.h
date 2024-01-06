#ifndef PACMANSFML_LEVELSELECT_H
#define PACMANSFML_LEVELSELECT_H

#include "State.h"

class LevelSelect: public State {
private:
    sf::Sprite sprite;
    sf::Text fileText;
    std::vector<std::string> paths;
    std::vector<std::string> filenames;
    int currentFile;
public:
    LevelSelect(std::shared_ptr<StateManager> stateManager);
public:
    void handleKey(sf::Keyboard::Key key);
    void draw(sf::RenderTarget &target);
};


#endif //PACMANSFML_LEVELSELECT_H
