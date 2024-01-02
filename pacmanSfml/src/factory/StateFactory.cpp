#include "StateFactory.h"
#include <iostream>
#include <utility>
#include <pacmanLogic/factory/LevelFactory.h>
#include "../state/StateManager.h"

StateFactory::StateFactory(SFMLFactory sfmlFactory, int screenWidth, int screenHeight)
: sfmlFactory(std::move(sfmlFactory)), screenWidth(screenWidth), screenHeight(screenHeight) {}

std::shared_ptr<State> StateFactory::createMenuState(StateManager *stateManager) const {
    std::forward_list<Button> buttons;

    Button testButton = sfmlFactory.createButton(
        (float)screenWidth*0.1f,
        (float)screenHeight*0.8f,
    (float)screenWidth*0.8f,
    (float)screenHeight*0.1f,
"start default",
        [stateManager] {
            stateManager->pushPlayingState("./assets/levels/default.json");
        }
    );
    buttons.push_front(testButton);

    return std::make_unique<State>(stateManager, buttons);
}

std::shared_ptr<PlayingState> StateFactory::createLevelState(StateManager *stateManager, const std::string &levelFile) {
    sfmlFactory.newLevel();
    Level level = LevelFactory::fromJson(levelFile, &sfmlFactory);
    std::shared_ptr<LevelView> levelView = sfmlFactory.getLevelView();

    std::forward_list<Button> buttons;

    return std::make_shared<PlayingState>(stateManager, buttons, level, levelView);
}

