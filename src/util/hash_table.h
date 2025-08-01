#pragma once

#include <cglm/ivec2.h>

#include "../chunk.h"

typedef struct {
    ivec2 key; // Chunk world (X, Z) position
    Chunk *value;
} ht_item;

typedef struct {
    int base_size;
    int size;
    int count;
    ht_item **items;
} ht_hash_table;

ht_hash_table *ht_new(void);
void ht_delete_hash_table(ht_hash_table *ht);

void ht_insert(ht_hash_table *ht, const ivec2 key, const Chunk *value);
Chunk *ht_search(ht_hash_table *ht, const ivec2 key);
void ht_delete(ht_hash_table *ht, const ivec2 key);

void get_active_chunks_count(ht_hash_table *ht);
