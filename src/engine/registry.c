#include "registry.h"
#include <stdio.h>
#include <string.h>

void Registry_Init(Registry* reg)
{
    reg->count = 0;
    memset(reg->signatures, COMP_NONE, sizeof(reg->signatures));
}

Entity Registry_Spawn(Registry* reg)
{
    for (uint32_t i = 0; i < MAX_ENTITIES; ++i)
    {
        if (reg->signatures[i] == COMP_NONE)
        {
            reg->count++;
            return i;
        }
    }

    printf("FATAL: Maximum entity limit reached!\n");
    return MAX_ENTITIES;
}

void Registry_AddTransform(Registry* reg, Entity entity, float x, float y)
{
    reg->signatures[entity] |= COMP_TRANSFORM;

    reg->transforms[entity].x = x;
    reg->transforms[entity].y = y;
}

void Registry_AddVelocity(Registry* reg, Entity entity, float dx, float dy)
{
    reg->signatures[entity] |= COMP_VELOCITY;
    reg->velocities[entity].dx = dx;
    reg->velocities[entity].dy = dy;
}

void Registry_AddCollider(Registry* reg, Entity entity, float w, float h)
{
    reg->signatures[entity] |= COMP_COLLIDER;
    reg->colliders[entity].width       = w;
    reg->colliders[entity].height      = h;
    reg->colliders[entity].is_grounded = false;
}

void Registry_AddPlayerInput(Registry* reg, Entity entity)
{
    reg->signatures[entity] |= COMP_PLAYERINPUT;
    reg->inputs[entity].left  = false;
    reg->inputs[entity].right = false;
    reg->inputs[entity].jump  = false;
}

void Registry_AddSprite(Registry* reg, Entity entity, uint8_t r, uint8_t g, uint8_t b, uint8_t a, float width,
                        float height)
{
    reg->signatures[entity] |= COMP_SPRITE;
    reg->sprites[entity].r      = r;
    reg->sprites[entity].g      = g;
    reg->sprites[entity].b      = b;
    reg->sprites[entity].a      = a;
    reg->sprites[entity].width  = width;
    reg->sprites[entity].height = height;
}