/*
 * timer.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of the game timer.
 */

#include "timer.h"

void Timer::start() {
    if (!running) {
        startTime = Clock::now();
        running = true;
    }
}

void Timer::stop() {
    if (running) {
        stopTime = Clock::now();
        running = false;
    }
}

void Timer::reset() {
    running = false;
    startTime = Clock::now();
    stopTime = startTime;
}

double Timer::getElapsedSeconds() const {
    if (running) {
        auto now = Clock::now();
        return std::chrono::duration<double>(now - startTime).count();
    } else {
        return std::chrono::duration<double>(stopTime - startTime).count();
    }
}

bool Timer::isRunning() const {
    return running;
}
