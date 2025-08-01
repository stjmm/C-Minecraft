#pragma once

#include <cglm/cglm.h>

#include "block.h"
#include "util/util.h"

#define CHUNK_SIZE 32 // X and Z
#define SUBCHUNK_SIZE 32 // Y
#define WORLD_HEIGHT 2048
#define SUBCHUNK_COUNT (WORLD_HEIGHT / SUBCHUNK_SIZE)
#define CHUNK_HEIGHT 256

// Forward declarations
typedef struct fnl_state fnl_state;
struct World;

typedef struct {
  Vertex *vertex_buffer;
  unsigned int vertex_capacity;
  unsigned int vertex_count;
} ChunkMesh;

typedef struct {
  enum BlockType blocks[CHUNK_SIZE][CHUNK_HEIGHT][CHUNK_SIZE];
  ChunkMesh mesh;
  bool dirty;
} Subchunk;

typedef struct {
  ivec2 position; // World-space chunk coordinate (X, Z)
  Subchunk *subchunks [SUBCHUNK_COUNT];
  enum BlockType blocks[CHUNK_SIZE][CHUNK_HEIGHT][CHUNK_SIZE];
  ChunkMesh mesh;
  unsigned int vao, vbo;
  struct World *world;
} Chunk;

void chunk_init(Chunk *chunk, struct World *world);
void chunk_destroy(Chunk *chunk);
void chunk_generate_blocks(Chunk *chunk, fnl_state *noise);
void chunk_generate_mesh(Chunk *chunk);
void chunk_upload_mesh(Chunk *chunk);
void chunk_render(const Chunk *chunk);
