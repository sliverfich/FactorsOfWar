#pragma once

#ifndef FOW_PLAYER_H
#define FOW_PLAYER_H
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../graphics/model.h"
#include "../graphics/camera.h"
#include "../config/settings.h"
#include "entity.h"

struct World;

typedef struct Player {
    float speed = 5.0f;
    float flySpeed = 6.0f;
    float jumpSpeed = 5.5f;
    float eyeHeight = 1.6f;

    bool isFlying = true;
    bool grounded = false;

    Settings settings;
    Model model;
    Camera camera; // TASK fix intialization and controller.cpp and more
    Collider collider = { glm::vec3(0.4f, 0.9f, 0.4f), glm::vec3(0.0f, -0.7f, 0.0f), false, true, true };

    glm::vec3 position = glm::vec3(0.0f, 1.0f, 6.0f);
    glm::vec3 velocity = glm::vec3(0.0f);

    Player();

    void init();
    void look(float xOffset, float yOffset);

    void walk(glm::vec3 direction, float deltaTime);
    void moveVertical(float amount, float deltaTime);
    void jump();
    void applyGravity(const glm::vec3& gravity, float deltaTime);
    void toggleFlyMode();
    void update(float deltaTime, const World& world);

    void drive();

    void fly();

    void mainHand();


} Player;

#endif
