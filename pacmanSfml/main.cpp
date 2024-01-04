#include "./src/Game.h"
#include "./src/singleton/SFMLContainer.h"

int main () {
    int screenHeight = 1080;
    int fps = 60;
    int ups = 60;
    std::string leaderBoardFile = "./assets/leaderboard.txt";
    SFMLContainer::getInstance().load("./assets/sprites.png");
    Game game(screenHeight, fps, ups, leaderBoardFile);
    game.start();
    return 0;
}