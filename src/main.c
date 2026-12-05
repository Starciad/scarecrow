#include <SDL3/SDL_main.h>

#include "scarecrow/game.h"

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    return scarecrow_game_run();
}
