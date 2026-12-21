#pragma once

#ifndef FOW_ENTITY_CPP
#define FOW_ENTITY_CPP
#include "entity.h"

void Entity::init() {
	syncModelTransform();
}

void Entity::update(float dt) {
	position += velocity * dt;
	syncModelTransform();
}

void Entity::syncModelTransform() {
	glm::mat4 transMat = glm::translate(glm::mat4(1.0f), position);
	glm::mat4 rotMat = glm::mat4(1.0f);
	rotMat = glm::rotate(rotMat, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
	rotMat = glm::rotate(rotMat, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
	rotMat = glm::rotate(rotMat, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
	glm::mat4 scaleMat = glm::scale(glm::mat4(1.0f), scale);

	Model& target = externalModel ? *externalModel : model;
	target.translation = transMat;
	target.rotation = rotMat;
	target.scale = scaleMat;
}

AABB Entity::getBounds() const {
	return collider.getBounds(position);
}

glm::mat4 Entity::getModelMatrix() const {
	const Model& target = externalModel ? *externalModel : model;
	return target.getModelMatrix();
}

void Entity::render() {
	Model& target = externalModel ? *externalModel : model;
	target.render();
}

Entity Entity::createCube(const std::string& name, const glm::vec3& pos, const glm::vec3& scale, const glm::vec4& color) {
	Entity entity;
	entity.name = name;
	entity.position = pos;
	entity.scale = scale;
	entity.model = Model::createCube(color);
	entity.collider = { scale, glm::vec3(0.0f), true, true, true };
	entity.hasCollision = true;
	entity.syncModelTransform();
	return entity;
}

Entity Entity::createPlane(const std::string& name, const glm::vec3& pos, const glm::vec2& halfSize, const glm::vec4& color) {
	Entity entity;
	entity.name = name;
	entity.position = pos;
	entity.scale = glm::vec3(halfSize.x, 1.0f, halfSize.y);
	entity.model = Model::createPlane(color);
	// Thick static slab whose top surface sits exactly at pos.y to prevent tunneling
	entity.collider = { glm::vec3(halfSize.x, 0.5f, halfSize.y), glm::vec3(0.0f, -0.5f, 0.0f), true, true, true };
	entity.hasCollision = true;
	entity.syncModelTransform();
	return entity;
}

#endif