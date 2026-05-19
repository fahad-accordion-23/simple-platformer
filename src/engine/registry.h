#ifndef REGISTRY_H
#define REGISTRY_H

#include <stdbool.h>
#include <stdint.h>

#define MAX_ENTITIES 128

typedef enum
{
    COMP_NONE        = 0,
    COMP_TRANSFORM   = 1 << 0,
    COMP_VELOCITY    = 1 << 1,
    COMP_COLLIDER    = 1 << 2,
    COMP_PLAYERINPUT = 1 << 3,
    COMP_SPRITE      = 1 << 4,
} ComponentType;

typedef struct
{
    float x;
    float y;
} Transform;

typedef struct
{
    float dx;
    float dy;
} Velocity;

typedef struct
{
    float width;
    float height;
    bool is_grounded;
} Collider;

typedef struct
{
    bool left;
    bool right;
    bool jump;
} PlayerInput;

typedef struct
{
    uint8_t r, g, b, a;
    float width;
    float height;
} Sprite;

typedef uint32_t Entity;

typedef struct
{
    uint32_t count;
    uint32_t signatures[MAX_ENTITIES];

    Transform transforms[MAX_ENTITIES];
    Velocity velocities[MAX_ENTITIES];
    Collider colliders[MAX_ENTITIES];
    PlayerInput inputs[MAX_ENTITIES];
    Sprite sprites[MAX_ENTITIES];
} Registry;

void Registry_Init(Registry* registry);
Entity Registry_Spawn(Registry* reg);

void Registry_AddTransform(Registry* reg, Entity entity, float x, float y);
void Registry_AddVelocity(Registry* reg, Entity entity, float dx, float dy);
void Registry_AddCollider(Registry* reg, Entity entity, float w, float h);
void Registry_AddPlayerInput(Registry* reg, Entity entity);
void Registry_AddSprite(Registry* reg, Entity entity, uint8_t r, uint8_t g, uint8_t b, uint8_t a, float width,
                        float height);

#endif // !REGISTRY_H