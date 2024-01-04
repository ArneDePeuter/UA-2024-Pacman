#ifndef PACMANSFML_MAINMENU_H
#define PACMANSFML_MAINMENU_H

#include "MenuState.h"

class MainMenu: public MenuState {
public:
    MainMenu(std::shared_ptr<StateManager> stateManager, int screenWidth, int screenHeight);
};


#endif //PACMANSFML_MAINMENU_H
