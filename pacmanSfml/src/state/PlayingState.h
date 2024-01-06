#ifndef PACMANSFML_PLAYINGSTATE_H
#define PACMANSFML_PLAYINGSTATE_H

#include <pacmanLogic/factory/LevelFactory.h>
#include "../draw2/LevelViewManager.h"
#include "StateManager.h"
#include "State.h"

class PlayingState: public State {
private:
    std::shared_ptr<Level> level;
    std::shared_ptr<LevelViewManager> levelViewManager;
public:
    PlayingState(std::shared_ptr<StateManager> stateManager, const std::string &levelFile, int screenWidth, int screenHeight, int mapWidth, int mapHeight);
public:
    virtual void handleKey(sf::Keyboard::Key key) override;
    virtual void draw(sf::RenderTarget &target) override;
    virtual void update(float deltaTimeSeconds) override;
};


#endif //PACMANSFML_PLAYINGSTATE_H
