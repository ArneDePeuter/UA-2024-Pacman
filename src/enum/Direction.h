#ifndef PACMAN4_DIRECTION_H
#define PACMAN4_DIRECTION_H

enum class Direction {
    none,
    up,
    down,
    left,
    right
};

#include <vector>

/**
 * Returns a vector of all directions
 * @param excludeNone : default false. If true None wont be added
 * @return
 */
std::vector<Direction> allDirections(bool excludeNone = false);
/**
 * Returns the opposite direction of the given direction.
 * @param direction
 * @return
 */
Direction getOpposite(Direction direction);

#endif //PACMAN4_DIRECTION_H
