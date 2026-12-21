#pragma once

#ifndef FOW_CLOCK_H
#define FOW_CLOCK_H
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

typedef struct Clock {
    uint64_t tick = 0;
    double previousTime = 0.0;
    double currentTime = 0.0;
    double tickAccumulator = 0.0;
    double frameAccumulator = 0.0;
    float deltaTime = 0.0f;
    float tickDeltaTime = 0.0f;

    Clock();

    void reset();
    void update();
    void save();

    bool isNewTick(double);
    bool isNewFrame(double);

} Clock;

#endif