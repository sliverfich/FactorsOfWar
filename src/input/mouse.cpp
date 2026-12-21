#pragma once

#ifndef FOW_MOUSE_CPP
#define FOW_MOUSE_CPP
#include "mouse.h"
#include <iostream>

bool Mouse::active = false;
bool Mouse::inWindow = false;
bool Mouse::firstMouse = true;
double Mouse::lastX = 0.0;
double Mouse::lastY = 0.0;
double Mouse::x = 0.0;
double Mouse::y = 0.0;
float Mouse::xOffset = 0.0;
float Mouse::yOffset = 0.0;
bool Mouse::leftPressed = false;
bool Mouse::leftJustPressed = false;
bool Mouse::rightPressed = false;


Mouse::Mouse() {

}



void Mouse::init(GLFWwindow* window) {
    // Capture cursor on startup so mouse look works immediately; ESC releases it, click re-captures
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    active = true;
    firstMouse = true;

    glfwSetCursorEnterCallback(window, cursorEnterCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetScrollCallback(window, scrollCallback);
}

void Mouse::update(float sensitivity) {
    if (active) {
        if (firstMouse) {
            lastX = x;
            lastY = y;
            xOffset = 0.0f;
            yOffset = 0.0f;
            firstMouse = false;
            return;
        }

        xOffset = static_cast<float>(x - lastX) * sensitivity;
        yOffset = static_cast<float>(lastY - y) * sensitivity; // reversed (y goes down on screen)

        lastX = x;
        lastY = y;
    }
    else {
        lastX = x;
        lastY = y;
        xOffset = 0.0f;
        yOffset = 0.0f;
    }
}

void Mouse::reset() {
    lastX = x;
    lastY = y;

    xOffset = 0.0f;
    yOffset = 0.0f;
    firstMouse = true;
    leftJustPressed = false;
}

void Mouse::cursorEnterCallback(GLFWwindow* window, int entered) {
    inWindow = entered;
}

void Mouse::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    x = xpos;
    y = ypos;
}

void Mouse::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS && !leftPressed) {
            leftJustPressed = true;
        }
        leftPressed = (action != GLFW_RELEASE);
    }
    else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        rightPressed = (action != GLFW_RELEASE);
    }
}

void Mouse::scrollCallback(GLFWwindow* window, double xOffset, double yOffset) {

}

#endif