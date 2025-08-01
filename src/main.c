#include "platform.h"
#include "game.h"

int main(void)
{
    Platform platform;
    platform_init(&platform, 800, 600, "craft");

    Game game;
    game_init(&game, &platform);

    while (!platform_should_close(&platform)) {
        platform_poll_events(&platform);

        game_update(&game);
        game_render(&game);

        platform_swap_buffers(&platform);
    }

    platform_destroy(&platform);
}
