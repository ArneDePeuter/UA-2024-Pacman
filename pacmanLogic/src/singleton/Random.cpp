#include "../../include/pacmanLogic/singleton/Random.h"

Random& Random::getInstance()
{
    static Random instance;
    return instance;
}

int Random::getRandomInt(int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

float Random::getRandomFloat(float min, float max)
{
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

double Random::getRandomDouble(double min, double max)
{
    std::uniform_real_distribution<double> dist(min, max);
    return dist(gen);
}