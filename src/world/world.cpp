#pragma once

#ifndef FOW_WORLD_CPP
#define FOW_WORLD_CPP
#include "world.h"
#include <algorithm>

World::World() {

}

void World::init() {
	
}

Entity& World::addEntity(Entity entity) {
	entity.syncModelTransform();
	entities.push_back(std::move(entity));
	return entities.back();
}

void World::applyGravity(Entity& entity, float dt) const {
	if (!entity.hasGravity || entity.collider.isStatic || entity.grounded) return;
	entity.velocity += gravity * dt;
}

bool World::checkCollision(const AABB& a, const AABB& b) const {
	return a.intersects(b);
}

bool World::resolveAABBCollision(glm::vec3& position, glm::vec3& velocity, const Collider& bodyCollider, const AABB& staticBounds, bool& grounded) const {
	AABB a = bodyCollider.getBounds(position);
	if (!a.intersects(staticBounds)) return false;

	float overlapX = std::min(a.max.x, staticBounds.max.x) - std::max(a.min.x, staticBounds.min.x);
	float overlapY = std::min(a.max.y, staticBounds.max.y) - std::max(a.min.y, staticBounds.min.y);
	float overlapZ = std::min(a.max.z, staticBounds.max.z) - std::max(a.min.z, staticBounds.min.z);

	glm::vec3 centerA = a.center();
	glm::vec3 centerB = staticBounds.center();

	if (overlapY <= overlapX && overlapY <= overlapZ) {
		if (centerA.y >= centerB.y) {
			position.y += overlapY;
			if (velocity.y < 0.0f) velocity.y = 0.0f;
			grounded = true;
		}
		else {
			position.y -= overlapY;
			if (velocity.y > 0.0f) velocity.y = 0.0f;
		}
	}
	else if (overlapX <= overlapZ) {
		if (centerA.x >= centerB.x) {
			position.x += overlapX;
			if (velocity.x < 0.0f) velocity.x = 0.0f;
		}
		else {
			position.x -= overlapX;
			if (velocity.x > 0.0f) velocity.x = 0.0f;
		}
	}
	else {
		if (centerA.z >= centerB.z) {
			position.z += overlapZ;
			if (velocity.z < 0.0f) velocity.z = 0.0f;
		}
		else {
			position.z -= overlapZ;
			if (velocity.z > 0.0f) velocity.z = 0.0f;
		}
	}

	return true;
}

void World::resolveDynamicBody(glm::vec3& position, glm::vec3& velocity, const Collider& bodyCollider, bool& grounded) const {
	grounded = false;
	if (!bodyCollider.enabled) return;

	for (const Entity& other : entities) {
		if (!other.hasCollision || !other.collider.enabled || !other.collider.isSolid) continue;
		resolveAABBCollision(position, velocity, bodyCollider, other.getBounds(), grounded);
	}
}

void World::resolveCollisions(Entity& entity) {
	if (!entity.hasCollision || entity.collider.isStatic || !entity.collider.enabled) return;

	entity.grounded = false;
	for (const Entity& other : entities) {
		if (&other == &entity) continue;
		if (!other.hasCollision || !other.collider.enabled || !other.collider.isSolid) continue;
		resolveAABBCollision(entity.position, entity.velocity, entity.collider, other.getBounds(), entity.grounded);
	}
}

void World::update(float dt) {
	for (Entity& entity : entities) {
		if (dt > 0.0f) {
			applyGravity(entity, dt);
			if (!entity.collider.isStatic) {
				entity.position += entity.velocity * dt;
			}
			resolveCollisions(entity);
		}
		entity.syncModelTransform();
	}
}

void World::render() {
	glClearColor(0.05f, 0.05f, 0.07f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

#endif