#include "../include/pacmanLogic/Leaderboard.h"
#include "../include/pacmanLogic/exc/FileError.h"
#include <fstream>

Leaderboard::Leaderboard(const std::string &filename): filename(filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw OpenError(filename);
    }

    std::string level;
    std::string player;
    float score;
    while (file >> level >> player >> score) {
        scores[level][player].insert(score);
    }

    file.close();
}

void Leaderboard::addScore(float score, const std::string &player, const std::string &level) {
    scores[level][player].insert(score);
    std::ofstream file;
    file.open(filename, std::ios_base::app);
    if (!file.is_open()) {
        throw OpenError(filename);
    }
    file << level << " " << player << " " << score << std::endl;
    file.close();
}