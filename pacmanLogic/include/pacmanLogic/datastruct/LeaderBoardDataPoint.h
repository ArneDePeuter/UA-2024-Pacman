#ifndef PACMANLOGIC_DATAPOINT_H
#define PACMANLOGIC_DATAPOINT_H

#include <string>

class LeaderBoardDataPoint {
private:
    std::string player;
    float points;
public:
    LeaderBoardDataPoint(const std::string &player, float points);
public:
    /**
     * Operator so it can be inserted in a sorted data structure
     * @param other
     * @return
     */
    bool operator<(const LeaderBoardDataPoint& other) const;
public:
    /**
     * Get the player
     * @return
     */
    [[nodiscard]] const std::string &getPlayer() const;
    /**
     * Get the points
     * @return
     */
    [[nodiscard]] float getPoints() const;
};


#endif //PACMANLOGIC_DATAPOINT_H
