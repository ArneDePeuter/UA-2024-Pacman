#include "Stopwatch.h"
#include <thread>

Stopwatch::Stopwatch(const std::chrono::nanoseconds &freezeTime): freezeTime(freezeTime), deltaTime(0) {}

void Stopwatch::tick() {
    std::chrono::time_point<std::chrono::high_resolution_clock> currentTime = std::chrono::high_resolution_clock::now();
    deltaTime = std::chrono::duration_cast<std::chrono::nanoseconds>(currentTime - lastTime);
    lastTime = currentTime;

    if (freezeTime == std::chrono::nanoseconds(0)) {
        return;
    }

    std::chrono::duration sleepTime = freezeTime - deltaTime;
    if (sleepTime > std::chrono::nanoseconds(0)) {
        deltaTime += sleepTime;
        lastTime += sleepTime;
        std::this_thread::sleep_for(sleepTime);
    }
}

float Stopwatch::getDeltaTimeSeconds() const {
    std::chrono::duration<float> dtSeconds = std::chrono::duration_cast<std::chrono::duration<float>>(deltaTime);
    return dtSeconds.count();;
}

void Stopwatch::prepare() {
    lastTime = std::chrono::high_resolution_clock::now();
    deltaTime = std::chrono::nanoseconds(0);
}