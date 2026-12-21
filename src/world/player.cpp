#pragma once

#ifndef FOW_PLAYER_CPP
#define FOW_PLAYER_CPP
#include "player.h"
#include "world.h"
#include <iostream>

Player::Player() : camera((float)WINDOW_WIDTH / (float)WINDOW_HEIGHT) {
	camera.yaw = -90.0f;
	camera.pitch = -9.0f;
	camera.init(position);
}

void Player::init() {
	camera.init(position);
}

void Player::look(float xOffset, float yOffset) {
	camera.rotate(xOffset, yOffset);
}

void Player::walk(glm::vec3 direction, float deltaTime) {
	glm::vec3 flatFront = glm::vec3(camera.front.x, 0.0f, camera.front.z);
	if (glm::length(flatFront) > 0.0001f) {
		flatFront = glm::normalize(flatFront);
	}
	glm::vec3 flatRight = glm::vec3(camera.right.x, 0.0f, camera.right.z);
	if (glm::length(flatRight) > 0.0001f) {
		flatRight = glm::normalize(flatRight);
	}

	glm::vec3 move = flatRight * direction.x + flatFront * direction.z;
	if (glm::length(move) > 0.0001f) {
		move = glm::normalize(move);
	}

	float activeSpeed = isFlying ? flySpeed : speed;
	position += move * activeSpeed * deltaTime;
	camera.position = position;
	camera.updateView();
}

void Player::moveVertical(float amount, float deltaTime) {
	if (isFlying) {
		position.y += amount * flySpeed * deltaTime;
		camera.position = position;
		camera.updateView();
	}
	else if (amount > 0.0f) {
		jump();
	}
}

void Player::jump() {
	if (!isFlying && grounded) {
		velocity.y = jumpSpeed;
		grounded = false;
	}
}

void Player::applyGravity(const glm::vec3& gravity, float deltaTime) {
	if (isFlying) return;
	velocity += gravity * deltaTime;
}

void Player::toggleFlyMode() {
	isFlying = !isFlying;
	velocity = glm::vec3(0.0f);
	grounded = false;
	std::cout << "[Player] Mode: " << (isFlying ? "Fly" : "Walk") << std::endl;
}

void Player::update(float deltaTime, const World& world) {
	if (!isFlying) {
		applyGravity(world.gravity, deltaTime);
		position += velocity * deltaTime;
		world.resolveDynamicBody(position, velocity, collider, grounded);
	}
	else {
		grounded = false;
		velocity = glm::vec3(0.0f);
	}

	camera.position = position;
	camera.updateView();
}

void Player::drive() {

}

void Player::fly() {

}

void Player::mainHand() {

}

#endif