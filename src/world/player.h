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
    float speed = 6.5f;           // Walk/jog speed
    float sprintSpeed = 10.5f;
    float crouchSpeed = 3.2f;
    float flySpeed = 90.0f;       // Dev traversal tool
    float jumpSpeed = 5.5f;

    float eyeHeight = 1.6f;
    float standingEyeHeight = 1.6f;
    float crouchEyeHeight = 1.0f;
    float currentEyeHeight = 1.6f;
    float eyeLerpSpeed = 12.0f;
    float standingHalfHeight = 0.9f;
    float crouchHalfHeight = 0.6f;

    float maxStamina = 100.0f;
    float stamina = 100.0f;
    float sprintDrainRate = 22.0f;
    float jumpStaminaCost = 10.0f;
    float staminaRegenRate = 16.0f;
    float staminaRegenDelay = 0.6f;
    float staminaRegenCooldown = 0.0f;
    float exhaustRecoveryThreshold = 20.0f;

    bool isFlying = true;
    bool grounded = false;
    bool isSprinting = false;
    bool isCrouching = false;
    bool isExhausted = false;
    bool sprintToggled = false;
    bool crouchToggled = false;

    bool wantsSprint = false;
    bool wantsCrouch = false;
    glm::vec3 pendingMoveInput = glm::vec3(0.0f);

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
    void setSprintIntent(bool sprint);
    void toggleSprint();
    void setCrouchIntent(bool crouch);
    void toggleCrouch();
    void toggleCameraMode();
    void moveVertical(float amount, float deltaTime);
    void jump();
    void applyGravity(const glm::vec3& gravity, float deltaTime);
    void toggleFlyMode();
    bool canStandUp(const World& world) const;
    glm::vec3 getEyePosition() const;
    void updateCamera(const World& world);
    void syncModelTransform();
    void update(float deltaTime, const World& world);

    void drive();

    void fly();

    void mainHand();


} Player;

#endif
