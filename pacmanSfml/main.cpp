#include "./src/Game.h"
#include "./src/singleton/SFMLContainer.h"
#include <pacmanLogic/singleton/Leaderboard.h>

int main () {
    int screenHeight = 600;
    int fps = 60;
    int ups = 60;
    Leaderboard::getInstance().load("./assets/leaderboard.txt")
    SFMLContainer::getInstance().load("./assets");
    Game game(screenHeight, fps, ups);
    game.start();
    return 0;
}