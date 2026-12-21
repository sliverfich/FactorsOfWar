#pragma once

#ifndef FOW_ENTITY_H
#define FOW_ENTITY_H
#include <string>
#include "../graphics/shader.h"
#include "../graphics/model.h"

struct AABB {
    glm::vec3 min = glm::vec3(0.0f);
    glm::vec3 max = glm::vec3(0.0f);

    bool intersects(const AABB& other) const {
        return (min.x <= other.max.x && max.x >= other.min.x) &&
               (min.y <= other.max.y && max.y >= other.min.y) &&
               (min.z <= other.max.z && max.z >= other.min.z);
    }

    glm::vec3 center() const {
        return (min + max) * 0.5f;
    }

    static AABB fromCenterHalfExtents(const glm::vec3& center, const glm::vec3& halfExtents) {
        return { center - halfExtents, center + halfExtents };
    }
};

struct Collider {
    glm::vec3 halfExtents = glm::vec3(0.5f);
    glm::vec3 offset = glm::vec3(0.0f);
    bool isStatic = true;
    bool isSolid = true;
    bool enabled = true;

    AABB getBounds(const glm::vec3& position) const {
        return AABB::fromCenterHalfExtents(position + offset, halfExtents);
    }
};

typedef struct Entity {
    std::string name = "Entity";
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f); // Euler degrees (pitch, yaw, roll)
    glm::vec3 scale = glm::vec3(1.0f);
    glm::vec3 velocity = glm::vec3(0.0f);

    Model model;
    Model* externalModel = nullptr;
    //Material (optional);

    //Cast Shadows
    //Receive Shadows
    //Visibility Flags
    
    //Animator(optional);
    //RigidBody(optional);
    Collider collider;
    bool hasGravity = false;
    bool hasCollision = false;
    bool grounded = false;
    //Light(optional);
    //Camera(optional);
    //AudioSource(optional);
    //Script(optional);

    void init();
    void update(float dt);
    void syncModelTransform();
    AABB getBounds() const;
    glm::mat4 getModelMatrix() const;
    void render();

    static Entity createCube(const std::string& name, const glm::vec3& pos, const glm::vec3& scale, const glm::vec4& color);
    static Entity createPlane(const std::string& name, const glm::vec3& pos, const glm::vec2& halfSize, const glm::vec4& color);

} Entity;

#endif