#ifndef PACMANSFMLLIBRARY_LEADERBOARD_H
#define PACMANSFMLLIBRARY_LEADERBOARD_H

#include <string>
#include <vector>
#include <unordered_map>
#include <set>

class Leaderboard {
private:
    std::string filename;
    std::unordered_map<std::string, std::unordered_map<std::string, std::set<float>>> scores;
public:
    explicit Leaderboard(const std::string &filename);
public:
    /**
     * Add a score to the leaderboard by a certain player on a certain level
     * @param score
     * @param level
     * @param player
     */
    void addScore(float score, const std::string &player, const std::string &level);
    /**
     * Get the top n scores of a certain level
     * @param level
     * @param n
     * @return
     */
    std::vector<std::pair<std::string, float>> getTop(const std::string &level, int n);
};


#endif //PACMANSFMLLIBRARY_LEADERBOARD_H
