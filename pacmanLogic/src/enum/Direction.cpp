#include "../../include/pacmanLogic/enum/Direction.h"

std::vector<Direction> allDirections(bool excludeNone) {
    std::vector<Direction> directions = {
            Direction::up,
            Direction::down,
            Direction::left,
            Direction::right,
            Direction::none
    };
    if (excludeNone) {
        directions.pop_back();
    }
    return directions;
}


Direction getOpposite(Direction direction) {
    switch (direction) {
        case Direction::up:
            return Direction::down;
        case Direction::down:
            return Direction::up;
        case Direction::left:
            return Direction::right;
        case Direction::right:
            return Direction::left;
        case Direction::none:
            return Direction::none;
    }
}