#include "util/hash_table.h"
#include <glad/glad.h>
#define FNL_IMPL

#include "world.h"
#include "assets.h"
#include "block.h"

void world_init(World *world)
{
    world->chunks = ht_new();
    world->noise = fnlCreateState();
    world->noise.noise_type = FNL_NOISE_OPENSIMPLEX2;
    world->noise.seed = 1337;
}

void world_generate_chunks(World *world, ivec2 world_center, int radius)
{
    for (int dx = -radius; dx <= radius; dx++) {
        for (int dz = -radius; dz <= radius; dz++) {
            ivec2 pos = { world_center[0] + dx, world_center[1] + dz };

            if (!ht_search(world->chunks, pos)) {
                Chunk *chunk = malloc(sizeof(Chunk));
                glm_ivec2_copy(pos, chunk->position);

                chunk_init(chunk, world);
                chunk_generate_blocks(chunk, &world->noise);

                ht_insert(world->chunks, chunk->position, chunk);
            }
        }
    }

    for (int dx = -radius; dx <= radius; dx++) {
        for (int dz = -radius; dz <= radius; dz++) {
            ivec2 pos = { world_center[0] + dx, world_center[1] + dz };
            Chunk *chunk = ht_search(world->chunks, pos);
            if (chunk) {
                chunk_generate_mesh(chunk);
                chunk_upload_mesh(chunk);
            }
        }
    }

    get_active_chunks_count(world->chunks);
}

void world_render(World *world)
{
    shader_use(assets_get_shader(SHADER_CHUNK));
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, assets_get_texture2d(TEXTURE_ATLAS)->id);

    for (int i = 0; i < world->chunks->size; i++) {
        ht_item *item = world->chunks->items[i];
        if (item != NULL) {
            chunk_render(item->value);
        }
    }
}

enum BlockType world_get_block(const World *world, int wx, int wy, int wz)
{
    if (wy < 0 || wy >= CHUNK_HEIGHT)
        return BLOCK_AIR;

    // Convert world pos to chunk pos
    int chunk_x = wx / CHUNK_SIZE;
    int chunk_z = wz / CHUNK_SIZE;

    // Fix for negative coordinates (so -1 / 16 becomes -1 instead of 0)
    if (wx < 0 && wx % CHUNK_SIZE != 0) chunk_x -= 1;
    if (wz < 0 && wz % CHUNK_SIZE != 0) chunk_z -= 1;

    // Local coordinates in chunk
    int local_x = wx - chunk_x * CHUNK_SIZE;
    int local_z = wz - chunk_z * CHUNK_SIZE;

    ivec2 chunk_pos = { chunk_x, chunk_z };
    Chunk *chunk = ht_search(world->chunks, chunk_pos);
    if (!chunk) return BLOCK_AIR;

    return chunk->blocks[local_x][wy][local_z];
}
