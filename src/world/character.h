#pragma once

#ifndef FOW_CHARACTER_H
#define FOW_CHARACTER_H
#include "../engine/util.h"

typedef struct Character {

    glm::vec3 position = glm::vec3(0.0f, 0.0f, 4.0f);

    Character();

    void init();
    void look();

    void walk(glm::vec3, float);

    void drive();

    void fly();

    void mainHand();


} Character;

#endif
