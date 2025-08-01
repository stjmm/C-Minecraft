#include "block.h"

#define ATLAS_ROW 16
#define ATLAS_TILE_SIZE (1.0f / 16.0f)

const BlockDef block_defs[BLOCK_COUNT] = {
    [BLOCK_AIR] = {{-1, -1, -1, -1, -1, -1}, true},
    [BLOCK_DIRT] = {{2, 2, 2, 2, 2, 2}, false},
    [BLOCK_GRASS] = {{3, 3, 0, 2, 3, 3}, false},
    [BLOCK_STONE] = {{1, 1, 1, 1, 1, 1}, false},
};

static const vec3 face_positions[FACE_COUNT][4] = {
    {{0, 0, 0}, {0, 0, 1}, {0, 1, 1}, {0, 1, 0}}, // LEFT
    {{1, 0, 1}, {1, 0, 0}, {1, 1, 0}, {1, 1, 1}}, // RIGHT
    {{0, 1, 1}, {1, 1, 1}, {1, 1, 0}, {0, 1, 0}}, // TOP
    {{0, 0, 0}, {1, 0, 0}, {1, 0, 1}, {0, 0, 1}}, // BOTTOM
    {{0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}}, // FRONT
    {{1, 0, 0}, {0, 0, 0}, {0, 1, 0}, {1, 1, 0}}  // BACK 
};

static const vec3 face_normals[FACE_COUNT] = {
    {-1,  0,  0},
    {+1,  0,  0},
    { 0, +1,  0},
    { 0, -1,  0},
    { 0,  0, +1},
    { 0,  0, -1},
};

static const vec2 face_tex_coords[4] = {
    {0.0f, 0.0f},
    {1.0f, 0.0f},
    {1.0f, 1.0f},
    {0.0f, 1.0f}
};

static const float face_shade[FACE_COUNT] = {
    0.6f,
    0.6f,
    1.0f,
    0.4f,
    0.8f,
    0.8f 
};

static const int face_indices[6] = {
    0, 1, 2, 2, 3, 0
};

static void get_tile_tex_coord(int tile_index, vec2 offset)
{
    offset[0] = (tile_index % ATLAS_ROW) * ATLAS_TILE_SIZE;
    offset[1] = (tile_index / ATLAS_ROW) * ATLAS_TILE_SIZE;
}

int block_generate_faces(Vertex *out_vertices, const vec3 block_pos, const bool is_visible[FACE_COUNT], const BlockDef *def)
{
    int vertex_index = 0;

    for (int face = 0; face < FACE_COUNT; face++) {
        if (!is_visible[face])
            continue;

        int tile = def->face_tiles[face];
        vec2 offset;
        get_tile_tex_coord(tile, offset);
        
        // Vertices in a face
        for (int i = 0; i < 6; i++) {
            Vertex v;
            int corner = face_indices[i];

            glm_vec3_add(block_pos, face_positions[face][corner], v.position);

            v.tex_coord[0] = offset[0] + face_tex_coords[corner][0] * ATLAS_TILE_SIZE;
            v.tex_coord[1] = offset[1] + (1.0f - face_tex_coords[corner][1]) * ATLAS_TILE_SIZE;

            glm_vec3_copy(face_normals[face], v.normal);

            v.shade = face_shade[face];

            out_vertices[vertex_index++] = v;
        }
    }

    return vertex_index;
}
