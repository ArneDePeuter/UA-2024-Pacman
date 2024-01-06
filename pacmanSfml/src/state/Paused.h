#ifndef PACMANSFML_PAUSED_H
#define PACMANSFML_PAUSED_H

#include "MenuState.h"

class Paused: public MenuState {
public:
    Paused(std::shared_ptr<StateManager> stateManager);
};

#endif //PACMANSFML_PAUSED_H
