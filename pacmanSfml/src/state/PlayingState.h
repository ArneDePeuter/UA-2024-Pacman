#ifndef PACMANSFML_PLAYINGSTATE_H
#define PACMANSFML_PLAYINGSTATE_H

#include <pacmanLogic/Level.h>
#include "../view/LevelView.h"
#include "./State.h"
#include "../Stopwatch.h"

class PlayingState: public State {
private:
    Level level;
    std::shared_ptr<LevelView> levelView;
    Stopwatch stopwatch;
public:
    PlayingState(StateManager *stateManager, const std::forward_list<Button> &buttons, const Level &level, const std::shared_ptr<LevelView> &levelView);
public:
    void render(sf::RenderWindow &window) override;
    void update() override;
    void handleEvent(const sf::Event &event) override;
};

#endif //PACMANSFML_PLAYINGSTATE_H
