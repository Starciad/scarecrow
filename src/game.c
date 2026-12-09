#include "scarecrow/game.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>

#include "scarecrow/constants.h"
#include "scarecrow/crystal.h"
#include "scarecrow/graphics.h"
#include "scarecrow/input.h"
#include "scarecrow/player.h"
#include "scarecrow/scenario.h"
#include "scarecrow/tilemap.h"
#include "scarecrow/transition.h"
#include "scarecrow/world.h"

static SDL_Window* scarecrow_game_window = NULL;
static SDL_Renderer* scarecrow_game_renderer = NULL;

static bool scarecrow_game_try_initialize(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL could not initialize! SDL error: %s\n", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(SCARECROW_CONSTANTS_GAME_WINDOW_TITLE, SCARECROW_CONSTANTS_GAME_SCREEN_WIDTH, SCARECROW_CONSTANTS_GAME_SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE, &scarecrow_game_window, &scarecrow_game_renderer))
    {
        SDL_Log("Window and Renderer could not be created! SDL error: %s\n", SDL_GetError());
        return false;
    }

    if (!SDL_SetRenderVSync(scarecrow_game_renderer, true))
    {
        SDL_Log("Could not set vsync! SDL error: %s\n", SDL_GetError());
        return false;
    }

    if (!SDL_SetRenderLogicalPresentation(scarecrow_game_renderer, SCARECROW_CONSTANTS_GAME_LOGICAL_WIDTH, SCARECROW_CONSTANTS_GAME_LOGICAL_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX))
    {
        SDL_Log("Could not set logical presentation! SDL error: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

static bool scarecrow_game_try_load_content(void)
{
    if (!scarecrow_graphics_try_load(scarecrow_game_renderer))
    {
        SDL_Log("Failed to load graphics!");
        return false;
    }

    return true;
}

static void scarecrow_game_begin(void)
{
    scarecrow_crystal_set_x(0U);
    scarecrow_crystal_set_y(0U);
    scarecrow_crystal_set_state(false);

    scarecrow_player_set_x(SCARECROW_CONSTANTS_GAME_LOGICAL_WIDTH / 2 - 8);
    scarecrow_player_set_y(SCARECROW_CONSTANTS_GAME_LOGICAL_HEIGHT / 2 - 8);
    scarecrow_player_set_width(SCARECROW_CONSTANTS_PLAYER_WIDTH);
    scarecrow_player_set_height(SCARECROW_CONSTANTS_PLAYER_HEIGHT);

    scarecrow_world_set_current_chunk_x(SCARECROW_CONSTANTS_WORLD_START_X);
    scarecrow_world_set_current_chunk_y(SCARECROW_CONSTANTS_WORLD_START_Y);
    scarecrow_world_load_chunk();
}

static void scarecrow_game_update(const float delta_time)
{
    scarecrow_input_update();
    
    if (scarecrow_transition_is_active())
    {
        scarecrow_transition_update(delta_time);
    }
    else
    {
        scarecrow_player_update(delta_time);
        scarecrow_crystal_update();
        scarecrow_transition_update_chunk();
    }
}

static void scarecrow_game_draw(void)
{
    SDL_SetRenderDrawColor(scarecrow_game_renderer, 0, 0, 0, 255);
    SDL_RenderClear(scarecrow_game_renderer);

    scarecrow_scenario_draw_background(scarecrow_game_renderer);
    scarecrow_tilemap_draw(scarecrow_game_renderer);
    scarecrow_crystal_draw(scarecrow_game_renderer);
    scarecrow_transition_draw_overlay(scarecrow_game_renderer);
    scarecrow_player_draw(scarecrow_game_renderer);

    SDL_RenderPresent(scarecrow_game_renderer);
}

static void scarecrow_game_loop(void)
{
    bool is_running = true;

    SDL_Event event;
    SDL_zero(event);

    uint64_t last_frame_time_ns = SDL_GetTicksNS();

    while (is_running)
    {
        const uint64_t frame_start_ns = SDL_GetTicksNS();

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                is_running = false;
            }
        }

        const uint64_t current_frame_time_ns = SDL_GetTicksNS();
        const float delta_time = (float)(current_frame_time_ns - last_frame_time_ns) / (float)SDL_NS_PER_SECOND;
        last_frame_time_ns = current_frame_time_ns;

        scarecrow_game_update(delta_time);
        scarecrow_game_draw();

        const uint64_t frame_time_ns = SDL_GetTicksNS() - frame_start_ns;
        if (frame_time_ns < SCARECROW_CONSTANTS_GAME_TARGET_FRAME_TIME_NS)
        {
            SDL_DelayNS(SCARECROW_CONSTANTS_GAME_TARGET_FRAME_TIME_NS - frame_time_ns);
        }
    }
}

static void scarecrow_game_close(void)
{
    scarecrow_graphics_unload();

    SDL_DestroyRenderer(scarecrow_game_renderer);
    scarecrow_game_renderer = NULL;

    SDL_DestroyWindow(scarecrow_game_window);
    scarecrow_game_window = NULL;

    SDL_Quit();
}

int scarecrow_game_run(void)
{
    if (!scarecrow_game_try_initialize())
    {
        SDL_Log("Failed to initialize!");
        return 1;
    }

    if (!scarecrow_game_try_load_content())
    {
        SDL_Log("Failed to load content!");
        return 1;
    }

    scarecrow_game_begin();
    scarecrow_game_loop();
    scarecrow_game_close();

    return 0;
}