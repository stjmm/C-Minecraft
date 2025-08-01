#pragma once

#include <cglm/cglm.h>
#include <stdbool.h>

#include "util/util.h"

enum BlockType {
    BLOCK_AIR = 0,
    BLOCK_DIRT,
    BLOCK_GRASS,
    BLOCK_STONE,
    BLOCK_COUNT
};

enum BlockFace {
    FACE_LEFT,
    FACE_RIGHT,
    FACE_TOP,
    FACE_BOTTOM,
    FACE_FRONT,
    FACE_BACK,
    FACE_COUNT
};

typedef struct {
    int face_tiles[FACE_COUNT];
    bool is_transparent;
} BlockDef;

extern const BlockDef block_defs[BLOCK_COUNT];
int block_generate_faces(Vertex *out_vertices, const vec3 block_pos, const bool is_visible[FACE_COUNT], const BlockDef *def);
