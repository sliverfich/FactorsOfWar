#pragma once

#ifndef FOW_CLOCK_CPP
#define FOW_CLOCK_CPP
#include "clock.h"
#include <cmath>

Clock::Clock() : previousTime(0.0), currentTime(0.0), deltaTime(0.0f), tickDeltaTime(0.0f) {

}

void Clock::reset() {
	this->currentTime = glfwGetTime();
	this->previousTime = this->currentTime;
	this->deltaTime = 0.0f;
	this->tickDeltaTime = 0.0f;
	this->tickAccumulator = 0.0;
	this->frameAccumulator = 1.0; // render first frame immediately
	this->tick = 0;
}

void Clock::update() {
	this->currentTime = glfwGetTime();
	double rawDt = this->currentTime - this->previousTime;
	this->previousTime = this->currentTime;

	if (rawDt > 0.1) rawDt = 0.1;
	if (rawDt < 0.0) rawDt = 0.0;

	this->deltaTime = static_cast<float>(rawDt);
	this->tickAccumulator += rawDt;
	this->frameAccumulator += rawDt;
}

void Clock::save() {
	// Timing is now updated in update() and accumulators are consumed in isNewTick/isNewFrame.
}

bool Clock::isNewTick(double TPS) {
	if (TPS <= 0.0) return false;
	double step = 1.0 / TPS;
	if (this->tickAccumulator >= step) {
		this->tickDeltaTime = static_cast<float>(step);
		this->tickAccumulator -= step;
		++this->tick;
		return true;
	}
	return false;
}

bool Clock::isNewFrame(double FPS) {
	if (FPS <= 0.0) return false;
	double step = 1.0 / FPS;
	if (this->frameAccumulator >= step) {
		this->frameAccumulator = std::fmod(this->frameAccumulator, step);
		return true;
	}
	return false;
}

#endif