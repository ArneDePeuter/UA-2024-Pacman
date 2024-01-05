#include "pacmanLogic/singleton/Leaderboard.h"
#include "pacmanLogic/exc/FileError.h"
#include <fstream>

Leaderboard &Leaderboard::getInstance() {
    static Leaderboard instance;
    return instance;
}

void Leaderboard::setFilename(const std::string &newFilename) {
    filename = newFilename;
}

void Leaderboard::load() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw OpenError(filename);
    }
    std::string level;
    std::string player;
    float points;
    while (file >> level >> player >> points) {
        leaderBoard[level].insert(LeaderBoardDataPoint(player, points));
    }
    file.close();
}

void Leaderboard::addScore(float points, const std::string &player, const std::string &level) {
    leaderBoard[level].insert(LeaderBoardDataPoint(player, points));
    std::ofstream file;
    file.open(filename, std::ios_base::app);
    if (!file.is_open()) {
        throw OpenError(filename);
    }
    file << level << " " << player << " " << points << std::endl;
    file.close();
}

std::vector<LeaderBoardDataPoint> Leaderboard::getTopN(const std::string &level, int n) {
    std::vector<LeaderBoardDataPoint> top;

    int counter = 0;
    for (const auto &dp: leaderBoard[level]) {
        if (counter >= n) return top;
        top.push_back(dp);
        counter++;
    }

    return top;
}