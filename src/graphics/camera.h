#pragma once

#ifndef FOW_CAMERA_H
#define FOW_CAMERA_H
#include "../engine/util.h"

enum class CameraMode {
    FirstPerson,
    ThirdPerson,
    MapOverview
};

inline const char* cameraModeName(CameraMode mode) {
    switch (mode) {
        case CameraMode::FirstPerson: return "First Person";
        case CameraMode::ThirdPerson: return "Third Person";
        case CameraMode::MapOverview: return "Map Overview";
    }
    return "Unknown";
}

typedef struct Camera {
    float aspect = 1.75f;
    float yaw = -90.0f; // start facing -Z
    float pitch = 0.0f;
    CameraMode mode = CameraMode::FirstPerson;
    float thirdPersonDistance = 5.0f;
    float thirdPersonHeightOffset = 0.25f;
    float mapOverviewHeight = 48.0f;
    float mapOverviewBackOffset = 18.0f;

    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.2f, 2200.0f);
    glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 right = glm::vec3(1.0f, 0.0f, 0.0f);
    glm::vec3 lightPos = glm::vec3(4.0f, 4.0f, 4.0f);
    glm::mat4 view = glm::mat4(1.0f);

    Camera(float);

    void init(glm::vec3);
    void setAspect(float newAspect);
    void cycleMode();
    void moveFront(float);
    void moveBack(float);
    void moveLeft(float);
    void moveRight(float);
    void moveUp(float);
    void moveDown(float);
    void roll(float);
    void rotate(float, float);
    void updateView();
    void lookAtTarget(const glm::vec3& eyePos, const glm::vec3& targetPos);


} Camera;

#endif