#ifndef PACMANSFMLLIBRARY_STOPWATCH_H
#define PACMANSFMLLIBRARY_STOPWATCH_H

#include <chrono>

class Stopwatch {
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> lastTime;
    std::chrono::nanoseconds freezeTime;
    std::chrono::nanoseconds deltaTime;
public:
    explicit Stopwatch(const std::chrono::nanoseconds &freezeTime = std::chrono::nanoseconds(0));
public:
    /**
     * Set the lastTime for stopwatch to current time, handy for perfect deltaTime values
     */
    void prepare();
    /**
     * Tick the clock, if there is a freezeTime the caller thread is frozen for that time
     */
    void tick();
    /**
     * Get the deltaTime between the last 2 tick calls in seconds
     * @return
     */
    [[nodiscard]] float getDeltaTimeSeconds() const;
};


#endif //PACMANSFMLLIBRARY_STOPWATCH_H
