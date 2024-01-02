#ifndef PACMAN4_RANDOM_H
#define PACMAN4_RANDOM_H

#ifndef PAC2_RANDOM_H
#define PAC2_RANDOM_H

#include <random>

class Random
{
private:
    std::random_device rd;
    std::mt19937 gen{rd()};
public:
    /**
     * Get the random instance
     * @return
     */
    static Random& getInstance();
    /**
     * Get a random interger between the given ranges.
     * @param min
     * @param max
     * @return
     */
    int getRandomInt(int min, int max);
    /**
     * Get a random float between the given ranges.
     * @param min
     * @param max
     * @return
     */
    float getRandomFloat(float min, float max);
    /**
     * Get a random double between the given ranges.
     * @param min
     * @param max
     * @return
     */
    double getRandomDouble(double min, double max);
private:
    Random() = default;
    ~Random() = default;
public:
    Random(const Random&) = delete;
    Random& operator=(const Random&) = delete;
};

#endif //PAC2_RANDOM_H


#endif //PACMAN4_RANDOM_H
