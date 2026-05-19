#include "engine.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_timer.h>
#include <stdbool.h>

bool Engine_Init(EngineState* engine, const char* title, int width, int height)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());

        return false;
    }

    if (!SDL_CreateWindowAndRenderer(title, width, height, 0, &engine->window, &engine->renderer))
    {
        SDL_Log("Failed to create window and renderer: %s", SDL_GetError());
        SDL_Quit();

        return false;
    }

    engine->is_running = true;
    engine->dt         = 0.0f;
    engine->last_time  = SDL_GetPerformanceCounter();

    return true;
}

void Engine_Shutdown(EngineState* engine)
{
    if (engine->renderer)
        SDL_DestroyRenderer(engine->renderer);

    if (engine->window)
        SDL_DestroyWindow(engine->window);

    SDL_Quit();
}

void Engine_Tick(EngineState* engine)
{
    Uint64 current_time = SDL_GetPerformanceCounter();
    engine->dt          = (float) (current_time - engine->last_time) / (float) SDL_GetPerformanceFrequency();
    engine->last_time   = current_time;
}

void Engine_PollEvents(EngineState* engine)
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            engine->is_running = false;
        }
    }
}

void Engine_RenderClear(EngineState* engine)
{
    SDL_SetRenderDrawColor(engine->renderer, 0, 0, 0, 255);
    SDL_RenderClear(engine->renderer);
}

void Engine_RenderPresent(EngineState* engine)
{
    SDL_RenderPresent(engine->renderer);
}