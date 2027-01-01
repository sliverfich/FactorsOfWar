#pragma once

#ifndef FOW_WORLD_H
#define FOW_WORLD_H
#include <vector>
#include "../graphics/model.h"
#include "entity.h"
#include "terrain.h"


// CPU Side
typedef struct World {
	glm::vec3 gravity = glm::vec3(0.0f, -9.81f, 0.0f);
	float groundY = -1.0f;
	const Terrain* terrain = nullptr;

	std::vector<Entity> entities;
	std::vector<Model> models;

	World();

	void init();
	Entity& addEntity(Entity entity);
	float getGroundHeight(float x, float z) const;

	// Physics / collision boilerplate
	void applyGravity(Entity& entity, float dt) const;
	bool checkCollision(const AABB& a, const AABB& b) const;
	bool hasSolidCollision(const AABB& bounds) const;
	bool raycastAABB(const glm::vec3& origin, const glm::vec3& dir, float maxDist, const AABB& box, float& hitDist) const;
	glm::vec3 clipCameraPosition(const glm::vec3& pivot, const glm::vec3& desired, float padding = 0.2f) const;
	bool resolveAABBCollision(glm::vec3& position, glm::vec3& velocity, const Collider& bodyCollider, const AABB& staticBounds, bool& grounded) const;
	void resolveCollisions(Entity& entity);
	void resolveDynamicBody(glm::vec3& position, glm::vec3& velocity, const Collider& bodyCollider, bool& grounded) const;

	void update(float dt = 0.0f);
	void render();

} World;

#endif
