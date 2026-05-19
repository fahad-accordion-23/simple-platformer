#ifndef ENGINE_H
#define ENGINE_H

#include <SDL3/SDL.h>

typedef struct
{
    SDL_Window* window;
    SDL_Renderer* renderer;

    bool is_running;
    Uint64 last_time;
    float dt;
} EngineState;

bool Engine_Init(EngineState* engine, const char* title, int width, int height);
void Engine_Shutdown(EngineState* engine);

void Engine_Tick(EngineState* engine);
void Engine_PollEvents(EngineState* engine);

void Engine_RenderClear(EngineState* engine);
void Engine_RenderPresent(EngineState* engine);

#endif // !ENGINE_H