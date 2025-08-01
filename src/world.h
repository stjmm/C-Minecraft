#pragma once

#include <cglm/cglm.h>
#include <fastnoiselite.h>

#include "util/hash_table.h"

struct World {
    ht_hash_table *chunks;
    fnl_state noise;
};
typedef struct World World;

void world_init(World *world);
void world_generate_chunks(World *world, ivec2 world_center, int radius);
void world_render(World *world);

enum BlockType world_get_block(const World *world, int wx, int wy, int wz);
