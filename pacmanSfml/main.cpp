#include "./src/Game.h"
#include "./src/singleton/SFMLContainer.h"

int main () {
    int screenWidth = 600;
    int screenHeight = 600;
    int fps = 60;
    int ups = 60;
    std::string leaderBoardFile = "./assets/leaderboard.txt";
    Game game(screenWidth, screenHeight, fps, ups, leaderBoardFile);
    SFMLContainer::getInstance().load("./assets/sprites.png");
    game.loadLevel("./assets/levels/default.json", 27, 30);
    game.start();
    return 0;
}