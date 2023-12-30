#ifndef PACMAN4_SCORE_H
#define PACMAN4_SCORE_H

#include <string>

class Score {
private:
    std::vector<std::pair<std::string, float>> scores;
    float score;
public:
    Score() = default;
public:
    /**
     * Get the current score
     */
     [[nodiscard]] float getScore() const;
public:
    /**
     * Save the current score for a certain player, and reset the score
     * @param player
     */
    void saveScore(const std::string &player);
    /**
     * Add the score
     * @param amount
     */
    void addScore(float amount);
    /**
     * Load scores from a file
     * @param filename
     */
    void load(const std::string &filename);
    /**
     * Store scores into a file
     * @param filename
     */
    void store(const std::string &filename) const;
};


#endif //PACMAN4_SCORE_H
