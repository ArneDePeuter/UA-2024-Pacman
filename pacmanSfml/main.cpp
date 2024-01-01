#include "./src/GameWindow.h"

int main () {
    int screenWidth = 600;
    int screenHeight = 600;
    int fps = 60;

    SFMLFactory sfmlFactory("./assets/sfml");
    StateFactory stateFactory(sfmlFactory, screenWidth, screenHeight);
    StateManager stateManager(stateFactory);
    GameWindow gameWindow(screenWidth, screenHeight, fps, stateManager);

    gameWindow.start();
    return 0;
}