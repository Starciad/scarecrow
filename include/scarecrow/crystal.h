#ifndef SCARECROW_CRYSTAL_H
#define SCARECROW_CRYSTAL_H

#include <stdbool.h>
#include <stdint.h>

typedef struct SDL_Renderer SDL_Renderer;

void scarecrow_crystal_set_x(const uint8_t value);
void scarecrow_crystal_set_y(const uint8_t value);
void scarecrow_crystal_set_state(const bool value);
void scarecrow_crystal_update(void);
void scarecrow_crystal_draw(SDL_Renderer* renderer);

#endif // SCARECROW_CRYSTAL_H