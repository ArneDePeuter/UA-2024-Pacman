#ifndef PACMANSFML_PLAYINGSTATE_H
#define PACMANSFML_PLAYINGSTATE_H

#include <pacmanLogic/factory/LevelFactory.h>
#include "../draw/LevelViewManager.h"
#include "StateManager.h"
#include "State.h"

class PlayingState: public State {
private:
    std::shared_ptr<Level> level;
    std::shared_ptr<LevelViewManager> levelViewManager;
    sf::Sprite sprite;
    sf::Text scoreText;
    sf::Text livesText;
    std::string player;
public:
    PlayingState(std::shared_ptr<StateManager> stateManager, const std::string &levelFile, const std::string &player);
public:
    virtual void handleKey(sf::Keyboard::Key key) override;
    virtual void draw(sf::RenderTarget &target) override;
    virtual void update(float deltaTimeSeconds) override;
    virtual void updateAnimations(float deltaTimeSeconds) override;
};


#endif //PACMANSFML_PLAYINGSTATE_H
