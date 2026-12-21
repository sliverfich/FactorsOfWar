#pragma once

#ifndef FOW_INPUT_CPP
#define FOW_INPUT_CPP
#include "input.h"

Input::Input() : keyboard(Keyboard{}), mouse(Mouse{}) {
	
}

void Input::init(GLFWwindow* window) {
	keyboard.init(window);
	mouse.init(window);

	// Create Input Modes
	InputMode MenuMode = InputMode("MenuMode", 10);
	InputMode WalkingMode = InputMode("WalkingMode", 1);
	InputMode DrivingMode = InputMode("DrivingMode", 1);
	InputMode FlyingMode = InputMode("FlyingMode", 1);

	// Create Actions
	InputAction walkForward  = { ActionID::Walk, ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, false, false };
	InputAction walkBackward = { ActionID::Walk, ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, true,  false };
	InputAction walkRight    = { ActionID::Walk, ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, false, true  };
	InputAction walkLeft     = { ActionID::Walk, ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, true,  true  };
	InputAction moveUp       = { ActionID::Jump, ActionType::Axis1D, TriggerEvent::Triggered, TriggerCondition::Down, false, false };
	InputAction moveDown     = { ActionID::Prone, ActionType::Axis1D, TriggerEvent::Triggered, TriggerCondition::Down, true, false };

	// Bind Actions to Keys
	WalkingMode.bind(GLFW_KEY_W, walkForward);
	WalkingMode.bind(GLFW_KEY_S, walkBackward);
	WalkingMode.bind(GLFW_KEY_D, walkRight);
	WalkingMode.bind(GLFW_KEY_A, walkLeft);
	WalkingMode.bind(GLFW_KEY_SPACE, moveUp);
	WalkingMode.bind(GLFW_KEY_LEFT_SHIFT, moveDown);


	addInputMode(MenuMode);
	addInputMode(WalkingMode);
	addInputMode(DrivingMode);
	addInputMode(FlyingMode);
}

void Input::addInputMode(InputMode ctx) {
	modes.push_back(ctx);
	// Sort descending by priority so UI/overlays override gameplay
	std::sort(modes.begin(), modes.end(),
		[](const InputMode a, const InputMode b) {
			return a.priority > b.priority;
		});
}

void Input::removeInputMode(InputMode ctx) {
	modes.erase(
		std::remove(modes.begin(), modes.end(), ctx),
		modes.end());
}

// Maps keys to actions W = moveForward()
void Input::bindBoolCallback(ActionID action, ActionBool callback) {
	boolListeners[action].push_back(std::move(callback));
}

void Input::bindCallback(ActionID action, Action1D callback) {
	listeners[action].push_back(std::move(callback));
}

void Input::bindCallback(ActionID action, Action2D callback) {
	listeners2D[action].push_back(std::move(callback));
}

// Call all functions whose input conditions were met
void Input::dispatch(ActionID action, bool value) {
	if (boolListeners.count(action)) {
		for (const auto& callback : boolListeners[action]) {
			callback(value);
		}
	}
}

void Input::dispatch(ActionID action, float value) {
	if (listeners.count(action)) {
		for (const auto& callback : listeners[action]) {
			callback(value);
		}
	}
}

void Input::dispatch(ActionID action, float x, float y) {
	if (listeners2D.count(action)) {
		for (const auto& callback : listeners2D[action]) {
			callback(x, y);
		}
	}
}

void Input::process(GLFWwindow* window, Settings* settings, float dt) { // Update keyboard and mouse per tick
	mouse.update(settings->sensitivity);
	// TASK set polling and callback keys between here and keyboard

	// Holding keys, movement, polling / REQUIRED FOR MULTIPLE FRAMES
	if (keyboard.currentKeys[GLFW_KEY_ESCAPE]) { // Exit window with escape
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		Mouse::active = false;
		Keyboard::reset();
		Mouse::reset();
	}
	
	if ((Mouse::leftJustPressed || Mouse::leftPressed) && !Mouse::active) { // Re enter window with mouse
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		glfwGetCursorPos(window, &Mouse::x, &Mouse::y);
		Keyboard::reset();
		Mouse::reset();
		Mouse::active = true;
	}
	Mouse::leftJustPressed = false;
	for (const auto& mode : modes) {
		std::unordered_map<ActionID, glm::vec2> axis2DValues;

		for (const auto& [key, IA] : mode.getBindings()) {
			if (key < 0 || key > GLFW_KEY_LAST) continue;
			if (Keyboard::consumedKeys[key]) continue;

			bool isDown = keyboard.currentKeys[key];
			bool wasDown = keyboard.previousKeys[key];

			bool triggered = false;
			switch (IA.condition) {
				case TriggerCondition::Down:
					triggered = isDown;
					break;
				case TriggerCondition::Pressed:
					triggered = isDown && !wasDown;
					break;
				case TriggerCondition::HoldRelease:
					triggered = !isDown && wasDown;
					break;
				default:
					triggered = isDown;
					break;
			}

			if (!triggered) continue;

			if (mode.consumeInput) {
				Keyboard::consumedKeys[key] = true;
			}

			float val = IA.negate ? -1.0f : 1.0f;
			if (IA.type == ActionType::Axis2D) {
				glm::vec2& vec = axis2DValues[IA.id];
				if (IA.swizzle) {
					vec.x += val;
				}
				else {
					vec.y += val;
				}
			}
			else if (IA.type == ActionType::Digital) {
				dispatch(IA.id, isDown);
			}
			else {
				dispatch(IA.id, val);
			}
		}

		for (const auto& [actionId, vec] : axis2DValues) {
			dispatch(actionId, vec.x, vec.y);
		}
	}
	keyboard.tick();
}


#endif