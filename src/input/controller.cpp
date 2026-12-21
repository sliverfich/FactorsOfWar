#pragma once

#ifndef FOW_CONTROLLER_CPP
#define FOW_CONTROLLER_CPP
#include "controller.h"

Controller::Controller() {

}

void Controller::possess(Player* possess) {
	target = possess;
}

void Controller::update(Input& input, float dt) {
	
	
}




void Controller::walk() {

}


#endif