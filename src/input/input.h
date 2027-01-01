#pragma once

#ifndef FOW_INPUT_H
#define FOW_INPUT_H
#include <string>
#include <vector>
#include <functional>
#include <unordered_map>
#include <algorithm>
#include "keyboard.h"
#include "mouse.h"
#include "../config/settings.h"

enum class InputContext {
    UI,
    Walking,
    Driving,
    Flying
};

inline const char* inputContextName(InputContext ctx) {
    switch (ctx) {
        case InputContext::UI:      return "UIMode";
        case InputContext::Walking: return "WalkingMode";
        case InputContext::Driving: return "DrivingMode";
        case InputContext::Flying:  return "FlyingMode";
    }
    return "UnknownMode";
}

enum class ActionID {
    Walk,                         // W, -A(swizzle), -S, D(swizzle)
    Select_Weapon_Wheel_IA,       // Mouse Wheel Up, -Mouse Wheel Down
    Fire,                         // Left Mouse Button
    Select_Weapon_Key_IA,         // (Scalar)1, 2, 3, 4, 5, 6, 7, 8, 9, 0
    Jump,                         // Spacebar
    Prone,                        // Crawl/Prone (reserved)
    Sprint,                       // Left Shift (hold in Walking)
    ToggleSprint,                 // Left Ctrl (toggle run in Walking; resets when stopping)
    Crouch,                       // C (reserved hold crouch)
    ToggleCrouch,                 // C (toggle crouch in Walking)
    ToggleCamera,                 // V (cycle FirstPerson / ThirdPerson / MapOverview)
    Interact,                     // E / Left Click
    Fly,                          // W, -A(swizzle), -S, D(swizzle)
    FlyVertical,                  // Spacebar (+1), Left Shift (-1)
    Drive,                        // W (+throttle), S (-brake/reverse), D (+steer), A (-steer)
    Brake,                        // Spacebar (handbrake)
    ToggleFly,                    // F (switch between Walking and Flying)
    ToggleMenu,                   // Escape / Click capture (true = entered UI, false = exited UI)
    UINavigate,                   // W/Up, S/Down, D/Right, A/Left
    UIConfirm,                    // Enter / Space
    UICancel                      // Escape
};

enum class ActionType {
    Digital,  // bool
    Axis1D,   // float
    Axis2D,   // Vector2D
    Axis3D,   // Vector
};

enum class TriggerEvent { // Event is fired when one of the following is met
    Started,    // fires on inital press
    Triggered,  // fires when all conditions are met
    Ongoing,    // fires every tick while held before condition is met
    Canceled,   // fires if released before condition is met
    Completed   // fires when input is released and condition was met
};

enum class TriggerCondition { 
    Down,              // fires multiple when input exceeds threshold
    Pressed,           // fires once when input exceeds threshold
    Hold,              // fires one or multiple after held long enough
    HoldRelease,       // fires when released after holding long enough
    Tap,               // fires when input actuates and releases in time
    Repeat,            // fires when repeated taps
    Pulse              // fires at an interval when input exceeds threshold
};

struct InputAction {
    ActionID id;
    ActionType type;
    TriggerEvent state;
    TriggerCondition condition;
    bool negate = false;
    bool swizzle = false;
};

// Define what an "Event" looks like (e.g., passing a float or 2D vector value)
// Input Action Value Types
using ActionBool = std::function<void(bool value)>;
using Action1D = std::function<void(float x)>;
using Action2D = std::function<void(float x, float y)>;
using Action3D = std::function<void(float x, float y, float z)>;


struct InputMode {
    std::string name;
    std::unordered_map<int, InputAction> bindings;
    
    int priority = 0;       // Higher priority contexts evaluate first
    bool consumeInput = true; // Blocks lower-priority contexts from reading the same key
    bool blocksLowerPriority = false; // Stops evaluation of all lower-priority contexts

    explicit InputMode(std::string modeName = "", int p = 0, bool consume = true, bool blockLower = false)
        : name(std::move(modeName)), priority(p), consumeInput(consume), blocksLowerPriority(blockLower) {

    }

    // binds buttons to InputActions
    void bind(int keyCode, InputAction action) {
        bindings[keyCode] = action;
    }

    const std::unordered_map<int, InputAction>& getBindings() const {
        return bindings;
    }

    bool operator==(const InputMode& other) const {
        return name == other.name;
    }
};



typedef struct Input {
    Keyboard keyboard; // Collects raw input
    Mouse mouse;       // Collects raw input
    std::unordered_map<InputContext, InputMode> registeredModes; // Available contexts by type
    std::vector<InputMode> modes; // Active priority-sorted stack of Input Modes
    InputContext activeGameplayMode = InputContext::Walking;
    std::unordered_map<ActionID, std::vector<ActionBool>> boolListeners;
    std::unordered_map<ActionID, std::vector<Action1D>> listeners;
    std::unordered_map<ActionID, std::vector<Action2D>> listeners2D;

    Input();

    void init(GLFWwindow*);
    void process(GLFWwindow*, Settings*, float);
    void registerInputMode(InputContext context, InputMode mode);
    bool activateInputMode(InputContext context);
    bool deactivateInputMode(InputContext context);
    bool isInputModeActive(InputContext context) const;
    void setGameplayMode(InputContext context);
    InputContext getGameplayMode() const;
    void addInputMode(InputMode ctx);
    void removeInputMode(InputMode ctx);
    void removeInputMode(const std::string& name);
    bool hasInputMode(const std::string& name) const;

    // binds Actions to callbacks
    void bindBoolCallback(ActionID action, ActionBool callback);
    void bindCallback(ActionID action, Action1D callback);
    void bindCallback(ActionID action, Action2D callback);

    void dispatch(ActionID action, bool value);
    void dispatch(ActionID action, float value = 1.0f);
    void dispatch(ActionID action, float x, float y);
} Input;


#endif

// UE5 Design
/*

Soldier_BP
Add 1,0,0 movement to this pawn from Walking_IA X
Add 0,1,0 movement to this pawn from Walking_IA Y


Player_BP
-CollisionBox
--Sprite
--SpringArm
---Camera
--Insignia
--Arrow
-Movement
--Walking: Speed
--Flying: Speed
-Animation
-Weapon

Walking Input Action
-Value Type: Vector2D
-Consume Lower Priority Enhanced Input Mappings: true/1



Execution Logic:
Make pawn with player controller
Make Local Player Input Subsystem
PlayerController holds a direct reference to a LocalPlayer and its Input Subsystem
Set Input Mode as Player Controller
Add Player On Foot Mapping Context to Enhanced Input Local Player Subsystem(Only 1 per player)

Player pawn now listens for events from Mapping Context
TriggerEvents execute player pawn code using output values


Everything has EventBeginPlay, EventBeginOverlap and EventTick



• Decoupled Architecture: Your InputManager only knows about ActionID strings and generic std::function callbacks—it never needs to include PlayerController.h or know what a player is.
• Multiple Listeners: Just like placing multiple red event nodes in different Blueprints, calling BindAction from two different classes adds both callbacks to the std::vector, firing both when the hardware input occurs.
• Context Switching: Your InputManager can check an active Input Mapping Context (e.g., Gameplay vs. Menu) before calling DispatchEvent, ensuring "Jump" only fires when the player is actually in-game.
*/