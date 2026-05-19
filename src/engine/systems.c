#include "systems.h"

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

void System_Render(Registry* reg, EngineState* engine)
{
    uint32_t required_mask = COMP_TRANSFORM | COMP_SPRITE;

    for (uint32_t i = 0; i < MAX_ENTITIES; ++i)
    {
        if ((reg->signatures[i] & required_mask) == required_mask)
        {
            Transform t = reg->transforms[i];
            Sprite s    = reg->sprites[i];

            SDL_SetRenderDrawColor(engine->renderer, s.r, s.g, s.b, s.a);

            SDL_FRect rect = { t.x, t.y, s.width, s.height };
            SDL_RenderFillRect(engine->renderer, &rect);
        }
    }
}