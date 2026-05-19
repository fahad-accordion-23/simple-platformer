#ifndef SYSTEMS_H
#define SYSTEMS_H

#include "engine.h"
#include "registry.h"

void System_Movement(Registry* reg, float dt);
void System_Gravity(Registry* reg, float dt);
void System_Render(Registry* reg, EngineState* engine);

#endif // !SYSTEMS_H