#include "pacmanLogic/Score.h"

Score::Score(): points_(0) {}

bool Score::onPoints(float points) {
    addPoints(points);
    return true;
}

void Score::addPoints(float points) {
    points_ += points;
}

float Score::getPoints() const {
    return points_;
}