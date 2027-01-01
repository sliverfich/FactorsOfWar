#pragma once

#ifndef FOW_PLAYER_CPP
#define FOW_PLAYER_CPP
#include "player.h"
#include "world.h"
#include <algorithm>
#include <iostream>

Player::Player() : camera((float)WINDOW_WIDTH / (float)WINDOW_HEIGHT) {
	camera.yaw = -90.0f;
	camera.pitch = -9.0f;
	camera.init(position);
}

void Player::init() {
	currentEyeHeight = standingEyeHeight;
	eyeHeight = currentEyeHeight;
	model = Model::createCube(Color::Blue);
	syncModelTransform();
	camera.init(getEyePosition());
}

void Player::look(float xOffset, float yOffset) {
	// Keep facing direction steady while viewing the tactical map overhead
	if (camera.mode == CameraMode::MapOverview) return;
	camera.rotate(xOffset, yOffset);
}

void Player::walk(glm::vec3 direction, float deltaTime) {
	(void)deltaTime;
	pendingMoveInput += direction;
}

void Player::setSprintIntent(bool sprint) {
	wantsSprint = sprint;
}

void Player::toggleSprint() {
	if (isFlying) return;
	sprintToggled = !sprintToggled;
	if (sprintToggled) {
		crouchToggled = false;
	}
}

void Player::setCrouchIntent(bool crouch) {
	wantsCrouch = crouch;
}

void Player::toggleCrouch() {
	if (isFlying) return;
	crouchToggled = !crouchToggled;
}

void Player::toggleCameraMode() {
	camera.cycleMode();
	std::cout << "[Camera] Mode: " << cameraModeName(camera.mode) << std::endl;
}

void Player::moveVertical(float amount, float deltaTime) {
	if (isFlying) {
		position.y += amount * flySpeed * deltaTime;
	}
	else if (amount > 0.0f) {
		jump();
	}
}

void Player::jump() {
	if (isFlying || !grounded || isExhausted || stamina < jumpStaminaCost) return;
	velocity.y = jumpSpeed;
	grounded = false;
	stamina = std::max(0.0f, stamina - jumpStaminaCost);
	staminaRegenCooldown = staminaRegenDelay;
	if (stamina <= 0.0f) {
		isExhausted = true;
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
	isSprinting = false;
	sprintToggled = false;
	if (isFlying) {
		isCrouching = false;
		crouchToggled = false;
		currentEyeHeight = standingEyeHeight;
		eyeHeight = currentEyeHeight;
		collider.halfExtents.y = standingHalfHeight;
		collider.offset.y = -standingEyeHeight + standingHalfHeight;
	}
	std::cout << "[Player] Mode: " << (isFlying ? "Fly" : "Walk") << std::endl;
}

bool Player::canStandUp(const World& world) const {
	// Test only the headroom slice above the crouched collider so ground/wall contact never blocks standing
	float feetY = position.y - standingEyeHeight;
	float crouchTop = feetY + crouchHalfHeight * 2.0f;
	float standingTop = feetY + standingHalfHeight * 2.0f;
	float pad = 0.01f;

	AABB headroom;
	headroom.min = glm::vec3(position.x - (collider.halfExtents.x - pad), crouchTop + pad, position.z - (collider.halfExtents.z - pad));
	headroom.max = glm::vec3(position.x + (collider.halfExtents.x - pad), standingTop - pad, position.z + (collider.halfExtents.z - pad));
	return !world.hasSolidCollision(headroom);
}

glm::vec3 Player::getEyePosition() const {
	return glm::vec3(position.x, position.y - (standingEyeHeight - currentEyeHeight), position.z);
}

void Player::updateCamera(const World& world) {
	glm::vec3 eyePos = getEyePosition();
	if (camera.mode == CameraMode::FirstPerson) {
		camera.position = eyePos;
		camera.updateView();
	}
	else if (camera.mode == CameraMode::ThirdPerson) {
		glm::vec3 pivot = eyePos + glm::vec3(0.0f, camera.thirdPersonHeightOffset, 0.0f);
		glm::vec3 desired = pivot - camera.front * camera.thirdPersonDistance;
		glm::vec3 camPos = world.clipCameraPosition(pivot, desired, 0.2f);
		camera.lookAtTarget(camPos, pivot);
	}
	else {
		glm::vec3 target(position.x, position.y - standingEyeHeight + 0.8f, position.z);
		glm::vec3 camPos(target.x, target.y + camera.mapOverviewHeight, target.z + camera.mapOverviewBackOffset);
		camera.lookAtTarget(camPos, target);
	}
}

void Player::syncModelTransform() {
	glm::vec3 bodyCenter = position + collider.offset;
	model.translation = glm::translate(glm::mat4(1.0f), bodyCenter);
	// Match body facing to camera yaw (yaw = -90 looks along -Z)
	model.rotation = glm::rotate(glm::mat4(1.0f), glm::radians(-(camera.yaw + 90.0f)), glm::vec3(0.0f, 1.0f, 0.0f));
	model.scale = glm::scale(glm::mat4(1.0f), collider.halfExtents);
}

void Player::update(float deltaTime, const World& world) {
	// 1. Update crouch state while keeping feet anchored and respecting ceilings
	bool requestedCrouch = !isFlying && (wantsCrouch || crouchToggled);
	if (requestedCrouch) {
		isCrouching = true;
	}
	else if (isCrouching && !isFlying && !canStandUp(world)) {
		isCrouching = true;
	}
	else {
		isCrouching = false;
	}

	float targetHalfHeight = isCrouching ? crouchHalfHeight : standingHalfHeight;
	collider.halfExtents.y = targetHalfHeight;
	collider.offset.y = -standingEyeHeight + targetHalfHeight;

	float targetEyeHeight = isCrouching ? crouchEyeHeight : standingEyeHeight;
	float lerpFactor = std::min(1.0f, eyeLerpSpeed * deltaTime);
	currentEyeHeight += (targetEyeHeight - currentEyeHeight) * lerpFactor;
	eyeHeight = currentEyeHeight;

	// 2. Compute horizontal move vector (world-axis in Map Overview, camera-relative otherwise)
	// Walk/Fly callbacks store lateral input in x and forward input in z.
	glm::vec3 move(0.0f);
	if (glm::length(glm::vec2(pendingMoveInput.x, pendingMoveInput.z)) > 0.0001f) {
		if (camera.mode == CameraMode::MapOverview) {
			move = glm::vec3(pendingMoveInput.x, 0.0f, -pendingMoveInput.z);
		}
		else {
			glm::vec3 flatFront = glm::vec3(camera.front.x, 0.0f, camera.front.z);
			if (glm::length(flatFront) > 0.0001f) {
				flatFront = glm::normalize(flatFront);
			}
			glm::vec3 flatRight = glm::vec3(camera.right.x, 0.0f, camera.right.z);
			if (glm::length(flatRight) > 0.0001f) {
				flatRight = glm::normalize(flatRight);
			}
			move = flatRight * pendingMoveInput.x + flatFront * pendingMoveInput.z;
		}
		if (glm::length(move) > 0.0001f) {
			move = glm::normalize(move);
		}
	}

	bool hasMoveInput = glm::length(move) > 0.0001f;

	// Stopping, flying, or crouching resets the Left Ctrl run toggle
	if (!hasMoveInput || isFlying || isCrouching) {
		sprintToggled = false;
	}

	// 3. Update sprint state and stamina drain/recovery
	bool wantsRun = wantsSprint || sprintToggled;
	bool canSprint = !isFlying && !isCrouching && wantsRun && hasMoveInput && !isExhausted && stamina > 0.0f;
	if (canSprint) {
		isSprinting = true;
		stamina = std::max(0.0f, stamina - sprintDrainRate * deltaTime);
		staminaRegenCooldown = staminaRegenDelay;
		if (stamina <= 0.0f) {
			isExhausted = true;
			isSprinting = false;
			sprintToggled = false;
			std::cout << "[Player] Stamina exhausted" << std::endl;
		}
	}
	else {
		isSprinting = false;
		if (staminaRegenCooldown > 0.0f) {
			staminaRegenCooldown = std::max(0.0f, staminaRegenCooldown - deltaTime);
		}
		else if (stamina < maxStamina) {
			stamina = std::min(maxStamina, stamina + staminaRegenRate * deltaTime);
		}
		if (isExhausted && stamina >= exhaustRecoveryThreshold) {
			isExhausted = false;
		}
	}

	// 4. Apply movement, gravity, and collision resolution
	float activeSpeed = speed;
	if (isFlying) {
		activeSpeed = flySpeed;
	}
	else if (isCrouching) {
		activeSpeed = crouchSpeed;
	}
	else if (isSprinting) {
		activeSpeed = sprintSpeed;
	}

	position += move * activeSpeed * deltaTime;

	// Clamp to world boundaries when streaming terrain is active
	if (world.terrain) {
		float maxCoord = Terrain::WORLD_HALF_SIZE - 4.0f;
		position.x = std::clamp(position.x, -maxCoord, maxCoord);
		position.z = std::clamp(position.z, -maxCoord, maxCoord);
	}

	if (!isFlying) {
		applyGravity(world.gravity, deltaTime);
		position += velocity * deltaTime;
		world.resolveDynamicBody(position, velocity, collider, grounded);
	}
	else {
		grounded = false;
		velocity = glm::vec3(0.0f);
		if (world.terrain) {
			float minFlyY = world.terrain->getMeshHeight(position.x, position.z) + standingEyeHeight;
			if (position.y < minFlyY) {
				position.y = minFlyY;
			}
		}
	}

	// 5. Clear per-tick input intents and sync visuals/camera
	pendingMoveInput = glm::vec3(0.0f);
	wantsSprint = false;
	wantsCrouch = false;

	syncModelTransform();
	updateCamera(world);
}

void Player::drive() {

}

void Player::fly() {

}

void Player::mainHand() {

}

#endif