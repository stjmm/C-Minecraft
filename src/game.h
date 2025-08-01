#pragma once

#include "platform.h"
#include "camera.h"

typedef struct {
    Platform *platform;

    PerspectiveCamera perspective_cam;
} Game;

void game_init(Game *game, Platform *platform);
void game_update(Game *game);
void game_render(Game *game);
