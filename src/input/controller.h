#pragma once

#ifndef FOW_CONTROLLER_H
#define FOW_CONTROLLER_H
#include "input.h"
#include "../world/character.h"
#include "../world/player.h"



// Controller
// Role: Reads action state from Input isActionPressed(Jump) knows what press means
//       Drives a possessed entity player->walk(direction, deltaTime)
//       PlayerController, AIController, PlayerVehicleController
//Send relevant input to possessed character

typedef struct Controller {
	//Input* input = nullptr;
	Player* target = nullptr; // change to Character*

	Controller();

	void possess(Player*);
	void unpossess(Player*);

	void update(Input& , float);

	void look();
	void walk();
	void jump();
	void drive();
	void fly();
	void mainHand();

	
} Controller;

#endif