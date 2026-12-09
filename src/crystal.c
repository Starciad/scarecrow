#include "scarecrow/crystal.h"

#include <SDL3/SDL.h>

#include "scarecrow/constants.h"
#include "scarecrow/graphics.h"
#include "scarecrow/player.h"
#include "scarecrow/world.h"

static uint8_t scarecrow_crystal_x = 0;
static uint8_t scarecrow_crystal_y = 0;
static bool scarecrow_crystal_is_collected = false;

void scarecrow_crystal_set_x(const uint8_t value)
{
    scarecrow_crystal_x = value;
}

void scarecrow_crystal_set_y(const uint8_t value)
{
    scarecrow_crystal_y = value;
}

void scarecrow_crystal_set_state(const bool value)
{
    scarecrow_crystal_is_collected = value;
}

void scarecrow_crystal_update(void)
{
    const uint8_t player_x = (uint16_t)scarecrow_player_get_x();
    const uint8_t player_y = (uint16_t)scarecrow_player_get_y();
    const uint8_t player_width = (uint16_t)SCARECROW_CONSTANTS_PLAYER_WIDTH;
    const uint8_t player_height = (uint16_t)SCARECROW_CONSTANTS_PLAYER_HEIGHT;
    const uint8_t crystal_x = (uint16_t)scarecrow_crystal_x;
    const uint8_t crystal_y = (uint16_t)scarecrow_crystal_y;
    const uint8_t crystal_width = (uint16_t)SCARECROW_CONSTANTS_CRYSTAL_WIDTH;
    const uint8_t crystal_height = (uint16_t)SCARECROW_CONSTANTS_CRYSTAL_HEIGHT;

    if (player_x < crystal_x + crystal_width &&
        player_x + player_width > crystal_x &&
        player_y < crystal_y + crystal_height &&
        player_y + player_height > crystal_y)
    {
        scarecrow_crystal_set_state(true);
        scarecrow_world_set_current_collectible_state(true);
    }
}

void scarecrow_crystal_draw(SDL_Renderer* renderer)
{
    if (scarecrow_crystal_is_collected)
    {
        return;
    }

    SDL_Texture* entities_texture = scarecrow_graphics_get_entities_texture();
    
    const SDL_FRect source_rect = { 0.0f, 0.0f, (float)SCARECROW_CONSTANTS_CRYSTAL_WIDTH, (float)SCARECROW_CONSTANTS_CRYSTAL_HEIGHT };
    const SDL_FRect destination_rect = { (float)scarecrow_crystal_x, (float)scarecrow_crystal_y, (float)SCARECROW_CONSTANTS_CRYSTAL_WIDTH, (float)SCARECROW_CONSTANTS_CRYSTAL_HEIGHT };

    SDL_RenderTexture(renderer, entities_texture, &source_rect, &destination_rect);
}