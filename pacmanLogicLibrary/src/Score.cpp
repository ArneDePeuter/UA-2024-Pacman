#include "Score.h"
#include <fstream>
#include "./exc/FileError.h"

void Score::saveScore(const std::string &player) {
    scores.emplace_back(player, score);
    score = 0;
}

void Score::addScore(float amount) {
    score += amount;
}

void Score::load(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw OpenError(filename);
    }

    std::string loadedPlayer;
    float loadedScore;
    while (file >> loadedPlayer >> loadedScore) {
        scores.emplace_back(loadedPlayer, loadedScore);
    }

    file.close();
}

void Score::store(const std::string &filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw OpenError(filename);
    }

    for (const std::pair<std::string, float> &pair: scores) {
        file << pair.first << " " << pair.second << std::endl;
    }

    file.close();
}

float Score::getScore() const {
    return score;
}