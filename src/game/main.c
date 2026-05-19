#include "./../engine/engine.h"
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main(void)
{
    // 1. Boot up the engine context
    EngineState engine = { 0 };

    if (!Engine_Init(&engine, "Simple Platformer", WINDOW_WIDTH, WINDOW_HEIGHT))
    {
        printf("FATAL: Engine failed to initialize.\n");
        return -1;
    }

    // --- SETUP PHASE (Future ECS Initialization) ---
    // Registry reg;
    // Registry_Init(&reg);
    // Entity player = Registry_Spawn(&reg);
    // Registry_AddTransform(&reg, player, WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f);

    // For now, a temporary manual coordinate to prove the loop runs
    float player_y = WINDOW_HEIGHT / 2.0f;

    // 2. The Core Game Loop
    while (engine.is_running)
    {
        /* A. TIME & HARDWARE */
        Engine_Tick(&engine);       // Calculates engine.dt
        Engine_PollEvents(&engine); // Reads OS window events and updates hardware arrays

        /* B. LOGIC PHASE (Future ECS Systems) */
        // InputSystem(&reg, &engine);
        // GravitySystem(&reg, engine.dt);
        // MovementSystem(&reg, engine.dt);

        // Temporary placeholder logic: make the square fall slowly
        player_y += 50.0f * engine.dt;
        if (player_y > WINDOW_HEIGHT)
            player_y = 0.0f; // Wrap around

        /* C. RENDER PHASE */
        Engine_RenderClear(&engine);

        // RenderSystem(&reg, &engine);

        // Temporary placeholder render: Draw the player
        SDL_FRect dummy_player = { WINDOW_WIDTH / 2.0f, player_y, 32.0f, 32.0f };
        SDL_SetRenderDrawColor(engine.renderer, 0, 0, 200, 255); // Blue
        SDL_RenderFillRect(engine.renderer, &dummy_player);

        Engine_RenderPresent(&engine);
    }

    // 3. Graceful Exit
    // Registry_Destroy(&reg);
    Engine_Shutdown(&engine);

    return 0;
}