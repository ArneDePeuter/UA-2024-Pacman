#include "./src/Game.h"
#include "./src/singleton/SFMLContainer.h"
#include <pacmanLogic/singleton/Leaderboard.h>
#include "./src/singleton/Config.h"
#include "./src/singleton/Mp3.h"

int main () {
    Config &config = Config::getInstance();
    config.setScreenHeight(600);

    Leaderboard &leaderboard = Leaderboard::getInstance();
    leaderboard.setFilename("./assets/leaderboard.txt");
    leaderboard.load();

    SFMLContainer::getInstance().load("./assets");

    Mp3 &mp3 = Mp3::getInstance();
    mp3.load("./assets");
    mp3.setVolume(1.0f);
    mp3.enable();

    Game game(60, 60);

    mp3.startMusic();
    game.start();
    mp3.stopMusic();
    return 0;
}