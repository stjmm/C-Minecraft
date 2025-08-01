#include <glad/glad.h>
#include <cglm/cglm.h>
#include <string.h>

#include "chunk.h"
#include "block.h"
#include "assets.h"
#include "world.h"
#include "util/util.h"

#define INITIAL_VERTEX_CAPACITY 2048

void chunk_init(Chunk *chunk, struct World *world)
{
    memset(chunk->blocks, BLOCK_AIR, sizeof(chunk->blocks));
    chunk->mesh.vertex_count = 0;
    chunk->world = world;

    glGenVertexArrays(1, &chunk->vao);
    glBindVertexArray(chunk->vao);

    glGenBuffers(1, &chunk->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, chunk->vbo);
    glBufferData(GL_ARRAY_BUFFER, 0, NULL, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(float) * 3));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(float) * 6));
    glEnableVertexAttribArray(2);

    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(float) * 8));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
}

void chunk_generate_blocks(Chunk *chunk, fnl_state *noise)
{
    noise->octaves = 4;
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            int world_x = chunk->position[0] * CHUNK_SIZE + x;
            int world_z = chunk->position[1] * CHUNK_SIZE + z;

            float base = fnlGetNoise2D(noise, world_x, world_z);

            int terrain_height = (int)(base * 20) + 100;

            for (int y = 0; y < CHUNK_HEIGHT; y++) {
                if (y > terrain_height) {
                    chunk->blocks[x][y][z] = BLOCK_AIR;
                } else if (y == terrain_height) {
                    chunk->blocks[x][y][z] = BLOCK_GRASS;
                } else if (y >= terrain_height - rand() % 3) {
                    chunk->blocks[x][y][z] = BLOCK_DIRT;
                } else {
                    chunk->blocks[x][y][z] = BLOCK_STONE;
                }
            }
        }
    }
}

static enum BlockType get_block_safe(Chunk *chunk, int x, int y, int z)
{
    if (x < 0 || x >= CHUNK_SIZE || y < 0 || y >= CHUNK_HEIGHT || z < 0 || z >= CHUNK_SIZE) {
        return BLOCK_AIR;
    }
    return chunk->blocks[x][y][z];
}

static bool is_face_visible(enum BlockType current, enum BlockType neighbor)
{
    return neighbor == BLOCK_AIR || block_defs[current].is_transparent != block_defs[neighbor].is_transparent;
}

static void chunk_ensure_mesh_capacity(Chunk *chunk, unsigned int required)
{
    if (required <= chunk->mesh.vertex_capacity)
        return;

    unsigned int new_capacity = chunk->mesh.vertex_capacity == 0 ? 2048 : chunk->mesh.vertex_capacity;
    while (new_capacity < required)
        new_capacity *= 2;

    chunk->mesh.vertex_buffer = realloc(chunk->mesh.vertex_buffer, new_capacity * sizeof(Vertex));
    if (!chunk->mesh.vertex_buffer) {
        ERROR_EXIT("Failed to realloc vertex buffer (needed %u vertices)\n", required);
    }

    chunk->mesh.vertex_capacity = new_capacity;
}

void chunk_generate_mesh(Chunk *chunk)
{
    chunk->mesh.vertex_count = 0;
    chunk->mesh.vertex_capacity = INITIAL_VERTEX_CAPACITY;
    chunk->mesh.vertex_buffer = malloc(chunk->mesh.vertex_capacity * sizeof(Vertex));
    if (!chunk->mesh.vertex_buffer)
        ERROR_EXIT("Failed to allocate initial vertex buffer.\n");

    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 0; y < CHUNK_HEIGHT; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {
                enum BlockType type = chunk->blocks[x][y][z];
                if (type == BLOCK_AIR) continue;

                bool visible_faces[FACE_COUNT] = {0};
                int visible_count = 0;

                for (int face = 0; face < FACE_COUNT; face++) {
                    int nx = x + (face == FACE_RIGHT) - (face == FACE_LEFT);
                    int ny = y + (face == FACE_TOP) - (face == FACE_BOTTOM);
                    int nz = z + (face == FACE_FRONT) - (face == FACE_BACK);

                    // Check if block is inside the current chunk
                    bool is_local = nx >= 0 && nx < CHUNK_SIZE &&
                                    ny >=0 && ny < CHUNK_HEIGHT &&
                                    nz >= 0 && nz < CHUNK_SIZE;

                    enum BlockType neighbor;
                    if (is_local) {
                        neighbor = chunk->blocks[nx][ny][nz];
                    } else {
                        int wx = chunk->position[0] * CHUNK_SIZE + nx;
                        int wz = chunk->position[1] * CHUNK_SIZE + nz;
                        neighbor = world_get_block(chunk->world, wx, ny, wz);
                    }

                    if (is_face_visible(type, neighbor)) {
                        visible_faces[face] = true;
                        visible_count++;
                    }
                }

                vec3 pos = {(float)x, (float)y, (float)z};

                unsigned int required = chunk->mesh.vertex_count + visible_count * 6;
                chunk_ensure_mesh_capacity(chunk, required);
                int added = block_generate_faces(
                    &chunk->mesh.vertex_buffer[chunk->mesh.vertex_count],
                    pos,
                    visible_faces,
                    &block_defs[type]
                );
                chunk->mesh.vertex_count += added;
            }
        }
    }
}

void chunk_upload_mesh(Chunk *chunk)
{
    if (chunk->mesh.vertex_count == 0 || !chunk->mesh.vertex_buffer)
        return;
    glBindBuffer(GL_ARRAY_BUFFER, chunk->vbo);
    glBufferData(GL_ARRAY_BUFFER, chunk->mesh.vertex_count * sizeof(Vertex), chunk->mesh.vertex_buffer, GL_DYNAMIC_DRAW);
}

void chunk_render(const Chunk *chunk)
{
    mat4 model;
    glm_mat4_identity(model);
    glm_translate(model, (vec3){ 
        chunk->position[0] * CHUNK_SIZE, 
        0.0f, 
        chunk->position[1] * CHUNK_SIZE 
    });

    shader_set_mat4(assets_get_shader(SHADER_CHUNK), "u_model", model);

    glBindVertexArray(chunk->vao);
    glDrawArrays(GL_TRIANGLES, 0, chunk->mesh.vertex_count);
}

void chunk_destroy(Chunk *chunk)
{
    if (chunk->mesh.vertex_buffer != NULL) {
        free (chunk->mesh.vertex_buffer);
        chunk->mesh.vertex_buffer = NULL;
    }
    chunk->mesh.vertex_count = 0;

    if (chunk->vbo) {
        glDeleteBuffers(1, &chunk->vbo);
        chunk->vbo = 0;
    }
    if (chunk->vao) {
        glDeleteVertexArrays(1, &chunk->vao);
        chunk->vao = 0;
    }
}
