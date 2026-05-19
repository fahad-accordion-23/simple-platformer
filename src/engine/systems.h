#ifndef SYSTEMS_H
#define SYSTEMS_H

#include "registry.h"

void System_Movement(Registry* reg, float dt);
void System_Gravity(Registry* reg, float dt);

#endif // !SYSTEMS_H