#ifndef PACMANSFMLLIBRARY_LEADERBOARD_H
#define PACMANSFMLLIBRARY_LEADERBOARD_H

#include <string>
#include <vector>
#include <unordered_map>
#include <set>
#include "../datastruct/LeaderBoardDataPoint.h"

class Leaderboard {
private:
    std::string filename;
    std::unordered_map<std::string, std::set<LeaderBoardDataPoint>> leaderBoard;
private:
    Leaderboard() = default;
    ~Leaderboard() = default;
public:
    Leaderboard(const Leaderboard&) = delete;
    Leaderboard& operator=(const Leaderboard&) = delete;
public:
    /**
     * Get the instance
     * @return
     */
    static Leaderboard &getInstance();
    /**
     * Set the filename of the leaderboard
     * @param filename
     */
    void setFilename(const std::string &newFilename);
    /**
     * Load the scores from the currently set filename
     */
    void load();
    /**
     * Add a score to the leaderboard by a certain player on a certain level
     * and persist it to the current set filename
     * @param points
     * @param level
     * @param player
     */
    void addScore(float points, const std::string &player, const std::string &level);
    /**
     * Get the top n score data points of a certain level
     * @param level
     * @param n
     * @return
     */
    std::vector<LeaderBoardDataPoint> getTopN(const std::string &level, int n);
    /**
     * Get all the levels which have a leaderboard
     * @return
     */
    std::vector<std::string> getLevels();
};


#endif //PACMANSFMLLIBRARY_LEADERBOARD_H
