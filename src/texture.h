#pragma once

#include <stdbool.h>

typedef struct {
    unsigned int id;
    int width, height, channels;
} Texture2D;

Texture2D texture2d_load(const char *path, bool flip_vertically);
void texture2d_bind(const Texture2D *texture, int unit);
void texture2d_destroy(Texture2D *texture);
