#include "./../engine/engine.h"
#include "./../engine/registry.h"
#include "./../engine/systems.h"
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main(void)
{
    EngineState engine = { 0 };

    if (!Engine_Init(&engine, "Simple Platformer", WINDOW_WIDTH, WINDOW_HEIGHT))
    {
        printf("FATAL: Engine failed to initialize.\n");
        return -1;
    }

    Registry reg;
    Registry_Init(&reg);

    Entity player = Registry_Spawn(&reg);
    Registry_AddTransform(&reg, player, WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f);
    Registry_AddSprite(&reg, player, 0, 0, 200, 255, 32.0f, 32.0f);
    Registry_AddVelocity(&reg, player, 0.0f, 0.0f);
    Registry_AddCollider(&reg, player, 32.0f, 32.0f);

    Entity floor = Registry_Spawn(&reg);
    Registry_AddTransform(&reg, floor, 0.0f, 550.0f);
    Registry_AddSprite(&reg, floor, 100, 255, 100, 255, 800.0f, 50.0f);
    Registry_AddCollider(&reg, floor, 800.0f, 50.0f);

    while (engine.is_running)
    {
        Engine_Tick(&engine);
        Engine_PollEvents(&engine);

        System_Gravity(&reg, engine.dt);
        System_Movement(&reg, engine.dt);
        System_Collision(&reg);

        Engine_RenderClear(&engine);
        System_Render(&reg, &engine);
        Engine_RenderPresent(&engine);
    }

    Engine_Shutdown(&engine);

    return 0;
}