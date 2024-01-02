#include "../../include/pacmanLogic/datastruct/Pos.h"
#include <cmath>

Pos::Pos(float x, float y)
: x(x), y(y) {}

float Pos::getX() const {
    return x;
}

float Pos::getY() const {
    return y;
}

float Pos::getDist(const Pos &other) const {
    return std::sqrt((other.x - x) * (other.x - x) + (other.y - y) * (other.y - y));
}

void Pos::move(float dx, float dy) {
    x += dx;
    y += dy;
}