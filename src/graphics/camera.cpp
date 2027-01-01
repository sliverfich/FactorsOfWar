#pragma once

#ifndef FOW_CAMERA_CPP
#define FOW_CAMERA_CPP
#include "camera.h"

Camera::Camera(float aspect) : aspect(aspect) {

}

void Camera::init(glm::vec3 startPos) {
	position = startPos;
	setAspect(aspect);
	rotate(0.0f, 0.0f);
}

void Camera::setAspect(float newAspect) {
	if (newAspect <= 0.0f) return;
	aspect = newAspect;
	projection = glm::perspective(glm::radians(45.0f), aspect, 0.2f, 2200.0f);
}

void Camera::cycleMode() {
	switch (mode) {
		case CameraMode::FirstPerson:
			mode = CameraMode::ThirdPerson;
			break;
		case CameraMode::ThirdPerson:
			mode = CameraMode::MapOverview;
			break;
		case CameraMode::MapOverview:
			mode = CameraMode::FirstPerson;
			break;
	}
}

void Camera::lookAtTarget(const glm::vec3& eyePos, const glm::vec3& targetPos) {
	position = eyePos;
	view = glm::lookAt(eyePos, targetPos, up);
}

// TASK change to float speed input
void Camera::moveFront(float speed) {
	position += front * speed;
}
void Camera::moveBack(float speed) {
	position += -front * speed;
}
void Camera::moveLeft(float speed) {
	position += -right * speed;
}
void Camera::moveRight(float speed) {
	position += right * speed;
}
void Camera::moveUp(float speed) {
	return;
}
void Camera::moveDown(float speed) {
	return;
}
void Camera::roll(float speed) {
	return;
}

void Camera::rotate(float xOffset, float yOffset) {
	yaw += xOffset;
	pitch += yOffset;
	if (pitch > 89.0f) pitch = 89.0f;
	if (pitch < -89.0f) pitch = -89.0f;


	front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	front.y = sin(glm::radians(pitch));
	front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	front = glm::normalize(front);
	right = glm::normalize(glm::cross(front, up));


	updateView();
}

void Camera::updateView() {
	view = glm::lookAt(position, position + front, up);
}

#endif