#include "systems.h"
#include "registry.h"

#define ACCELERATION_GRAVITY 1000.0f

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

void System_Collision(Registry* reg)
{
    uint32_t required_mask = COMP_TRANSFORM | COMP_COLLIDER;

    for (uint32_t i = 0; i < MAX_ENTITIES; ++i)
    {
        if ((reg->signatures[i] & required_mask) != required_mask)
            continue;

        if ((reg->signatures[i] & COMP_VELOCITY) != COMP_VELOCITY)
            continue;

        Transform* t1 = &reg->transforms[i];
        Collider* c1  = &reg->colliders[i];
        Velocity* v1  = &reg->velocities[i];

        c1->is_grounded = false;

        for (uint32_t j = 0; j < MAX_ENTITIES; ++j)
        {
            if (i == j)
                continue;

            if ((reg->signatures[j] & required_mask) != required_mask)
                continue;

            Transform t2 = reg->transforms[j];
            Collider c2  = reg->colliders[j];

            if (t1->x < t2.x + c2.width && t1->x + c1->width > t2.x && t1->y < t2.y + c2.height &&
                t1->y + c1->height > t2.y)
            {
                if (v1->dy > 0.0f)
                {
                    t1->y           = t2.y - c1->height;
                    v1->dy          = 0.0f;
                    c1->is_grounded = true;
                }
            }
        }
    }
}