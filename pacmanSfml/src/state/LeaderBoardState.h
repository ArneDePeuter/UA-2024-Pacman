#ifndef PACMANSFML_LEADERBOARDSTATE_H
#define PACMANSFML_LEADERBOARDSTATE_H

#include "State.h"
#include <pacmanLogic/singleton/Leaderboard.h>

class LeaderBoardState: public State {
private:
    sf::Sprite sprite;
    std::vector<LeaderBoardDataPoint> top5;
    std::vector<sf::Text> texts;
    std::vector<std::string> levels;
    int currentLevel;
public:
    LeaderBoardState(std::shared_ptr<StateManager> stateManager);
public:
    void handleKey(sf::Keyboard::Key key);
    void draw(sf::RenderTarget &target);
private:
    void setTexts();
};


#endif //PACMANSFML_LEADERBOARDSTATE_H
