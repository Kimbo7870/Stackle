/*
 * timer.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class representation of the timer in the game.
 */

#pragma once
#include <chrono>

class Timer {
public:
    Timer() = default;

    void start();
    void stop();
    void reset();

    double getElapsedSeconds() const;
    bool isRunning() const;

private:
    using Clock = std::chrono::steady_clock;
    std::chrono::time_point<Clock> startTime;
    std::chrono::time_point<Clock> stopTime;
    bool running = false;
};
