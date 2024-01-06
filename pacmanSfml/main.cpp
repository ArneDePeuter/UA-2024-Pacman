#include "./src/Game.h"
#include "./src/singleton/SFMLContainer.h"
#include <pacmanLogic/singleton/Leaderboard.h>
#include "./src/singleton/Config.h"

int main () {
    Config &config = Config::getInstance();
    config.setScreenHeight(600);

    Leaderboard &leaderboard = Leaderboard::getInstance();
    leaderboard.setFilename("./assets/leaderboard.txt");
    leaderboard.load();

    SFMLContainer::getInstance().load("./assets");

    Game game(60, 60);
    game.start();
    return 0;
}