#pragma once

#ifndef FOW_WORLD_CPP
#define FOW_WORLD_CPP
#include "world.h"
#include <algorithm>
#include <cmath>

World::World() {

}

void World::init() {
	
}

Entity& World::addEntity(Entity entity) {
	entity.syncModelTransform();
	entities.push_back(std::move(entity));
	return entities.back();
}

float World::getGroundHeight(float x, float z) const {
	if (terrain) {
		return terrain->getMeshHeight(x, z);
	}
	return groundY;
}

void World::applyGravity(Entity& entity, float dt) const {
	if (!entity.hasGravity || entity.collider.isStatic || entity.grounded) return;
	entity.velocity += gravity * dt;
}

bool World::checkCollision(const AABB& a, const AABB& b) const {
	return a.intersects(b);
}

bool World::hasSolidCollision(const AABB& bounds) const {
	for (const Entity& other : entities) {
		if (!other.hasCollision || !other.collider.enabled || !other.collider.isSolid) continue;
		if (bounds.intersects(other.getBounds())) {
			return true;
		}
	}
	return false;
}

bool World::raycastAABB(const glm::vec3& origin, const glm::vec3& dir, float maxDist, const AABB& box, float& hitDist) const {
	float tMin = 0.0f;
	float tMax = maxDist;

	for (int axis = 0; axis < 3; ++axis) {
		if (std::abs(dir[axis]) < 0.00001f) {
			if (origin[axis] < box.min[axis] || origin[axis] > box.max[axis]) {
				return false;
			}
		}
		else {
			float invD = 1.0f / dir[axis];
			float t1 = (box.min[axis] - origin[axis]) * invD;
			float t2 = (box.max[axis] - origin[axis]) * invD;
			if (t1 > t2) std::swap(t1, t2);
			tMin = std::max(tMin, t1);
			tMax = std::min(tMax, t2);
			if (tMin > tMax) {
				return false;
			}
		}
	}

	// Ignore hits when origin already starts inside the box
	if (tMin <= 0.0f || tMin > maxDist) {
		return false;
	}

	hitDist = tMin;
	return true;
}

glm::vec3 World::clipCameraPosition(const glm::vec3& pivot, const glm::vec3& desired, float padding) const {
	glm::vec3 delta = desired - pivot;
	float maxDist = glm::length(delta);
	glm::vec3 result = desired;

	if (maxDist > 0.0001f) {
		glm::vec3 dir = delta / maxDist;
		float closestDist = maxDist;
		for (const Entity& other : entities) {
			if (!other.hasCollision || !other.collider.enabled || !other.collider.isSolid) continue;
			float hitDist = maxDist;
			if (raycastAABB(pivot, dir, closestDist, other.getBounds(), hitDist)) {
				closestDist = std::min(closestDist, hitDist);
			}
		}
		if (closestDist < maxDist) {
			result = pivot + dir * std::max(0.15f, closestDist - padding);
		}
	}

	float floorY = getGroundHeight(result.x, result.z) + padding;
	if (result.y < floorY) {
		result.y = floorY;
	}
	return result;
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

	if (terrain) {
		float terrainY = terrain->getMeshHeight(position.x, position.z);
		float bodyBottom = position.y + bodyCollider.offset.y - bodyCollider.halfExtents.y;
		if (bodyBottom <= terrainY) {
			position.y += (terrainY - bodyBottom);
			if (velocity.y < 0.0f) velocity.y = 0.0f;
			grounded = true;
		}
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

	if (terrain) {
		float terrainY = terrain->getMeshHeight(entity.position.x, entity.position.z);
		float bodyBottom = entity.position.y + entity.collider.offset.y - entity.collider.halfExtents.y;
		if (bodyBottom <= terrainY) {
			entity.position.y += (terrainY - bodyBottom);
			if (entity.velocity.y < 0.0f) entity.velocity.y = 0.0f;
			entity.grounded = true;
		}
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