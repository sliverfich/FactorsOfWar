#pragma once

#ifndef FOW_KEYBOARD_H
#define FOW_KEYBOARD_H
#define GLFW_INCLUDE_NONE
#include "../config/settings.h"
#include <GLFW/glfw3.h>
#include <unordered_map>

typedef struct Keyboard {
    static bool active;
    static bool currentKeys[GLFW_KEY_LAST + 1];
    static bool previousKeys[GLFW_KEY_LAST + 1];
    static bool consumedKeys[GLFW_KEY_LAST + 1];

    Keyboard();

    static void init(GLFWwindow*);
    static void tick();
    static void reset();
    static void keyCallback(GLFWwindow*, int, int, int, int);
    static void charCallback(GLFWwindow*, unsigned int);

} Keyboard;

#endif
