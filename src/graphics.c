#include "scarecrow/graphics.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

static SDL_Texture* scarecrow_graphics_background_texture = NULL;
static SDL_Texture* scarecrow_graphics_effects_texture = NULL;
static SDL_Texture* scarecrow_graphics_entities_texture = NULL;
static SDL_Texture* scarecrow_graphics_player_texture = NULL;
static SDL_Texture* scarecrow_graphics_tileset_texture = NULL;
static SDL_Texture* scarecrow_graphics_ui_texture = NULL;

SDL_Texture* scarecrow_graphics_get_background_texture(void)
{
    return scarecrow_graphics_background_texture;
}

SDL_Texture* scarecrow_graphics_get_effects_texture(void)
{
    return scarecrow_graphics_effects_texture;
}

SDL_Texture* scarecrow_graphics_get_entities_texture(void)
{
    return scarecrow_graphics_entities_texture;
}

SDL_Texture* scarecrow_graphics_get_player_texture(void)
{
    return scarecrow_graphics_player_texture;
}

SDL_Texture* scarecrow_graphics_get_tileset_texture(void)
{
    return scarecrow_graphics_tileset_texture;
}

SDL_Texture* scarecrow_graphics_get_ui_texture(void)
{
    return scarecrow_graphics_ui_texture;
}

bool scarecrow_graphics_try_load(SDL_Renderer* renderer)
{
    scarecrow_graphics_background_texture = IMG_LoadTexture(renderer, "res/textures/background.png");
    scarecrow_graphics_effects_texture = IMG_LoadTexture(renderer, "res/textures/effects.png");
    scarecrow_graphics_entities_texture = IMG_LoadTexture(renderer, "res/textures/entities.png");
    scarecrow_graphics_player_texture = IMG_LoadTexture(renderer, "res/textures/player.png");
    scarecrow_graphics_tileset_texture = IMG_LoadTexture(renderer, "res/textures/tileset.png");
    scarecrow_graphics_ui_texture = IMG_LoadTexture(renderer, "res/textures/ui.png");

    if (!scarecrow_graphics_background_texture)
    {
        SDL_Log("Failed to load background texture! SDL_image error: %s\n", SDL_GetError());
        return false;
    }

    if (!scarecrow_graphics_effects_texture)
    {
        SDL_Log("Failed to load effects texture! SDL_image error: %s\n", SDL_GetError());
        return false;
    }

    if (!scarecrow_graphics_entities_texture)
    {
        SDL_Log("Failed to load entities texture! SDL_image error: %s\n", SDL_GetError());
        return false;
    }

    if (!scarecrow_graphics_player_texture)
    {
        SDL_Log("Failed to load player texture! SDL_image error: %s\n", SDL_GetError());
        return false;
    }

    if (!scarecrow_graphics_tileset_texture)
    {
        SDL_Log("Failed to load tileset texture! SDL_image error: %s\n", SDL_GetError());
        return false;
    }

    if (!scarecrow_graphics_ui_texture)
    {
        SDL_Log("Failed to load ui texture! SDL_image error: %s\n", SDL_GetError());
        return false;
    }

    SDL_SetTextureScaleMode(scarecrow_graphics_background_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(scarecrow_graphics_effects_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(scarecrow_graphics_entities_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(scarecrow_graphics_player_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(scarecrow_graphics_tileset_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(scarecrow_graphics_ui_texture, SDL_SCALEMODE_NEAREST);

    return true;
}

void scarecrow_graphics_unload(void)
{
    if (scarecrow_graphics_tileset_texture)
    {
        SDL_DestroyTexture(scarecrow_graphics_tileset_texture);
        scarecrow_graphics_tileset_texture = NULL;
    }

    if (scarecrow_graphics_background_texture)
    {
        SDL_DestroyTexture(scarecrow_graphics_background_texture);
        scarecrow_graphics_background_texture = NULL;
    }

    if (scarecrow_graphics_effects_texture)
    {
        SDL_DestroyTexture(scarecrow_graphics_effects_texture);
        scarecrow_graphics_effects_texture = NULL;
    }

    if (scarecrow_graphics_entities_texture)
    {
        SDL_DestroyTexture(scarecrow_graphics_entities_texture);
        scarecrow_graphics_entities_texture = NULL;
    }

    if (scarecrow_graphics_player_texture)
    {
        SDL_DestroyTexture(scarecrow_graphics_player_texture);
        scarecrow_graphics_player_texture = NULL;
    }

    if (scarecrow_graphics_tileset_texture)
    {
        SDL_DestroyTexture(scarecrow_graphics_tileset_texture);
        scarecrow_graphics_tileset_texture = NULL;
    }

    if (scarecrow_graphics_ui_texture)
    {
        SDL_DestroyTexture(scarecrow_graphics_ui_texture);
        scarecrow_graphics_ui_texture = NULL;
    }
}