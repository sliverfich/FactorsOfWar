#pragma once

#ifndef FOW_INPUT_CPP
#define FOW_INPUT_CPP
#include "input.h"

Input::Input() : keyboard(Keyboard{}), mouse(Mouse{}) {
	
}

void Input::init(GLFWwindow* window) {
	keyboard.init(window);
	mouse.init(window);

	// Reset any previously registered or active modes
	registeredModes.clear();
	modes.clear();

	// UI / Menu context (high priority, blocks all lower-priority gameplay contexts)
	InputMode uiMode(inputContextName(InputContext::UI), 10, true, true);
	InputAction uiNavUp    = { ActionID::UINavigate, ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };
	InputAction uiNavDown  = { ActionID::UINavigate, ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Pressed, true,  false };
	InputAction uiNavRight = { ActionID::UINavigate, ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Pressed, false, true  };
	InputAction uiNavLeft  = { ActionID::UINavigate, ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Pressed, true,  true  };
	InputAction uiConfirm  = { ActionID::UIConfirm,  ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };
	InputAction uiCancel   = { ActionID::UICancel,   ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };

	uiMode.bind(GLFW_KEY_W, uiNavUp);
	uiMode.bind(GLFW_KEY_UP, uiNavUp);
	uiMode.bind(GLFW_KEY_S, uiNavDown);
	uiMode.bind(GLFW_KEY_DOWN, uiNavDown);
	uiMode.bind(GLFW_KEY_D, uiNavRight);
	uiMode.bind(GLFW_KEY_RIGHT, uiNavRight);
	uiMode.bind(GLFW_KEY_A, uiNavLeft);
	uiMode.bind(GLFW_KEY_LEFT, uiNavLeft);
	uiMode.bind(GLFW_KEY_ENTER, uiConfirm);
	uiMode.bind(GLFW_KEY_SPACE, uiConfirm);
	uiMode.bind(GLFW_KEY_ESCAPE, uiCancel);

	// Walking context
	InputMode walkingMode(inputContextName(InputContext::Walking), 1, true, false);
	InputAction walkForward  = { ActionID::Walk,         ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    false, false };
	InputAction walkBackward = { ActionID::Walk,         ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    true,  false };
	InputAction walkRight    = { ActionID::Walk,         ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    false, true  };
	InputAction walkLeft     = { ActionID::Walk,         ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    true,  true  };
	InputAction jump         = { ActionID::Jump,         ActionType::Axis1D,  TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };
	InputAction sprint       = { ActionID::Sprint,       ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Down,    false, false };
	InputAction toggleSprint = { ActionID::ToggleSprint, ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };
	InputAction toggleCrouch = { ActionID::ToggleCrouch, ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };
	InputAction toggleCamera = { ActionID::ToggleCamera, ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };
	InputAction interact     = { ActionID::Interact,     ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };
	InputAction toggleFly    = { ActionID::ToggleFly,    ActionType::Digital, TriggerEvent::Triggered, TriggerCondition::Pressed, false, false };

	walkingMode.bind(GLFW_KEY_W, walkForward);
	walkingMode.bind(GLFW_KEY_S, walkBackward);
	walkingMode.bind(GLFW_KEY_D, walkRight);
	walkingMode.bind(GLFW_KEY_A, walkLeft);
	walkingMode.bind(GLFW_KEY_SPACE, jump);
	walkingMode.bind(GLFW_KEY_LEFT_SHIFT, sprint);
	walkingMode.bind(GLFW_KEY_LEFT_CONTROL, toggleSprint);
	walkingMode.bind(GLFW_KEY_C, toggleCrouch);
	walkingMode.bind(GLFW_KEY_V, toggleCamera);
	walkingMode.bind(GLFW_KEY_E, interact);
	walkingMode.bind(GLFW_KEY_F, toggleFly);

	// Driving context
	InputMode drivingMode(inputContextName(InputContext::Driving), 1, true, false);
	InputAction driveThrottle = { ActionID::Drive,    ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    false, false };
	InputAction driveReverse  = { ActionID::Drive,    ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    true,  false };
	InputAction driveRight    = { ActionID::Drive,    ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    false, true  };
	InputAction driveLeft     = { ActionID::Drive,    ActionType::Axis2D,  TriggerEvent::Triggered, TriggerCondition::Down,    true,  true  };
	InputAction handbrake     = { ActionID::Brake,    ActionType::Axis1D,  TriggerEvent::Triggered, TriggerCondition::Down,    false, false };

	drivingMode.bind(GLFW_KEY_W, driveThrottle);
	drivingMode.bind(GLFW_KEY_S, driveReverse);
	drivingMode.bind(GLFW_KEY_D, driveRight);
	drivingMode.bind(GLFW_KEY_A, driveLeft);
	drivingMode.bind(GLFW_KEY_SPACE, handbrake);
	drivingMode.bind(GLFW_KEY_V, toggleCamera);
	drivingMode.bind(GLFW_KEY_E, interact);

	// Flying context
	InputMode flyingMode(inputContextName(InputContext::Flying), 1, true, false);
	InputAction flyForward  = { ActionID::Fly,         ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, false, false };
	InputAction flyBackward = { ActionID::Fly,         ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, true,  false };
	InputAction flyRight    = { ActionID::Fly,         ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, false, true  };
	InputAction flyLeft     = { ActionID::Fly,         ActionType::Axis2D, TriggerEvent::Triggered, TriggerCondition::Down, true,  true  };
	InputAction flyUp       = { ActionID::FlyVertical, ActionType::Axis1D, TriggerEvent::Triggered, TriggerCondition::Down, false, false };
	InputAction flyDown     = { ActionID::FlyVertical, ActionType::Axis1D, TriggerEvent::Triggered, TriggerCondition::Down, true,  false };

	flyingMode.bind(GLFW_KEY_W, flyForward);
	flyingMode.bind(GLFW_KEY_S, flyBackward);
	flyingMode.bind(GLFW_KEY_D, flyRight);
	flyingMode.bind(GLFW_KEY_A, flyLeft);
	flyingMode.bind(GLFW_KEY_SPACE, flyUp);
	flyingMode.bind(GLFW_KEY_LEFT_SHIFT, flyDown);
	flyingMode.bind(GLFW_KEY_V, toggleCamera);
	flyingMode.bind(GLFW_KEY_F, toggleFly);

	registerInputMode(InputContext::UI, std::move(uiMode));
	registerInputMode(InputContext::Walking, std::move(walkingMode));
	registerInputMode(InputContext::Driving, std::move(drivingMode));
	registerInputMode(InputContext::Flying, std::move(flyingMode));

	// Start with a single active gameplay context; callers can switch via setGameplayMode()
	setGameplayMode(InputContext::Walking);
}

void Input::registerInputMode(InputContext context, InputMode mode) {
	registeredModes[context] = std::move(mode);
}

bool Input::activateInputMode(InputContext context) {
	auto it = registeredModes.find(context);
	if (it == registeredModes.end()) return false;
	addInputMode(it->second);
	return true;
}

bool Input::deactivateInputMode(InputContext context) {
	auto it = registeredModes.find(context);
	if (it == registeredModes.end()) return false;
	if (!hasInputMode(it->second.name)) return false;
	removeInputMode(it->second.name);
	return true;
}

bool Input::isInputModeActive(InputContext context) const {
	auto it = registeredModes.find(context);
	if (it == registeredModes.end()) return false;
	return hasInputMode(it->second.name);
}

void Input::setGameplayMode(InputContext context) {
	if (context == InputContext::UI) {
		activateInputMode(InputContext::UI);
		return;
	}

	deactivateInputMode(InputContext::Walking);
	deactivateInputMode(InputContext::Driving);
	deactivateInputMode(InputContext::Flying);

	if (activateInputMode(context)) {
		activeGameplayMode = context;
	}
}

InputContext Input::getGameplayMode() const {
	return activeGameplayMode;
}

void Input::addInputMode(InputMode ctx) {
	auto existing = std::find(modes.begin(), modes.end(), ctx);
	if (existing != modes.end()) {
		*existing = std::move(ctx);
	}
	else {
		modes.push_back(std::move(ctx));
	}
	// Sort descending by priority so UI/overlays override gameplay
	std::sort(modes.begin(), modes.end(),
		[](const InputMode& a, const InputMode& b) {
			return a.priority > b.priority;
		});
}

void Input::removeInputMode(InputMode ctx) {
	removeInputMode(ctx.name);
}

void Input::removeInputMode(const std::string& name) {
	modes.erase(
		std::remove_if(modes.begin(), modes.end(),
			[&name](const InputMode& mode) {
				return mode.name == name;
			}),
		modes.end());
}

bool Input::hasInputMode(const std::string& name) const {
	return std::any_of(modes.begin(), modes.end(),
		[&name](const InputMode& mode) {
			return mode.name == name;
		});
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

	// Release cursor and activate UI context on Escape rising edge while in gameplay
	bool escPressed = keyboard.currentKeys[GLFW_KEY_ESCAPE] && !keyboard.previousKeys[GLFW_KEY_ESCAPE];
	if (escPressed && !isInputModeActive(InputContext::UI)) {
		if (window) {
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		}
		Mouse::active = false;
		Keyboard::reset();
		Mouse::reset();
		activateInputMode(InputContext::UI);
		dispatch(ActionID::ToggleMenu, true);
		keyboard.tick();
		return;
	}

	if ((Mouse::leftJustPressed || Mouse::leftPressed) && !Mouse::active) { // Re-enter gameplay with mouse click
		if (window) {
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
			glfwGetCursorPos(window, &Mouse::x, &Mouse::y);
		}
		Keyboard::reset();
		Mouse::reset();
		Mouse::active = true;
		deactivateInputMode(InputContext::UI);
		dispatch(ActionID::ToggleMenu, false);
		keyboard.tick();
		return;
	}
	Mouse::leftJustPressed = false;

	// Snapshot active modes so callbacks can safely switch contexts during dispatch
	const std::vector<InputMode> activeModes = modes;
	for (const auto& mode : activeModes) {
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

		if (mode.blocksLowerPriority) {
			break;
		}
	}
	keyboard.tick();
}


#endif