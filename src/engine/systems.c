#include "systems.h"
#include "registry.h"

#define ACCELERATION_GRAVITY -1000.0f

void System_Movement(Registry* reg, float dt)
{
    uint32_t required_mask = COMP_TRANSFORM | COMP_VELOCITY;

    for (uint32_t i = 0; i < MAX_ENTITIES; ++i)
    {
        if ((reg->signatures[i] & required_mask) == required_mask)
        {
            reg->transforms[i].x += reg->velocities[i].dx * dt;
            reg->transforms[i].y += reg->velocities[i].dy * dt;
        }
    }
}

void System_Gravity(Registry* reg, float dt)
{
    uint32_t required_mask = COMP_VELOCITY;

    for (uint32_t i = 0; i < MAX_ENTITIES; ++i)
    {
        if ((reg->signatures[i] & required_mask) == required_mask)
        {
            reg->velocities[i].dy += ACCELERATION_GRAVITY * dt;
        }
    }
}