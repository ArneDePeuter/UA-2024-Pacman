#include "pacmanLogic/datastruct/LeaderBoardDataPoint.h"

LeaderBoardDataPoint::LeaderBoardDataPoint(const std::string &player, float points) : player(player), points(points) {}


bool LeaderBoardDataPoint::operator<(const LeaderBoardDataPoint& other) const {
    return points < other.points;
}

const std::string &LeaderBoardDataPoint::getPlayer() const {
    return player;
}

float LeaderBoardDataPoint::getPoints() const {
    return points;
}
