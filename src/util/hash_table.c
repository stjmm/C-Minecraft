#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "hash_table.h"

#define HT_INITIAL_BASE_SIZE 50
#define HT_PRIME_1 0x27d4eb2d
#define HT_PRIME_2 0x165667b1
#define HT_PRIME_3 0x9e3779b9
#define HT_PRIME_4 0x85ebca77

static ht_item *ht_new_item(const ivec2 k, const Chunk *v)
{
    ht_item *i = malloc(sizeof(ht_item));
    i->key[0] = k[0]; i->key[1] = k[1];
    i->value = v;
    return i;
}

static void ht_del_item(ht_item *i)
{
    chunk_destroy(i->value);
    free(i);
}

static int ht_hash(const ivec2 k, unsigned int prime_1, unsigned int prime_2,const int m)
{
    const unsigned int x = (unsigned int)k[0] * prime_1;
    const unsigned int z = (unsigned int)k[1] * prime_2;

    unsigned int hash = x ^ z;

    hash ^= (hash >> 16);
    hash *= 0x85ebca6b;
    hash ^= (hash >> 13);
    hash *= 0xc2b2ae35;
    hash ^= (hash >> 16);

    return hash % m;
}

static int ht_get_hash(const ivec2 k, const int num_buckets, const int attempt)
{
    const int hash_a = ht_hash(k, HT_PRIME_1, HT_PRIME_2, num_buckets);
    const int hash_b = ht_hash(k, HT_PRIME_3, HT_PRIME_4, num_buckets);
    return (hash_a + (attempt * (hash_b + 1))) % num_buckets;
}

static ht_item HT_DELETED_ITEM = {{0, 0}, NULL};

static int is_prime(const int x);
static int next_prime(int x);

static ht_hash_table *ht_new_sized(const int base_size)
{
    ht_hash_table *ht = malloc(sizeof(ht_hash_table));
    ht->base_size = base_size;

    ht->size = next_prime(base_size);

    ht->count = 0;
    ht->items = calloc((size_t)ht->size, sizeof(ht_item*));
    return ht;
}

static void ht_resize(ht_hash_table *ht, const int base_size)
{
    if (base_size < HT_INITIAL_BASE_SIZE)
        return;

    ht_hash_table new_ht = {
        .base_size = base_size,
        .size = next_prime(base_size),
        .count = 0,
        .items = calloc(next_prime(base_size), sizeof(ht_item*))
    };

    for (int i = 0; i < ht->size; ++i) {
        ht_item *item = ht->items[i];
        if (item && item != &HT_DELETED_ITEM) {
            int idx = ht_get_hash(item->key, new_ht.size, 0);
            for (int j = 1; new_ht.items[idx]; ++j)
                idx = ht_get_hash(item->key, new_ht.size, j);
            new_ht.items[idx] = item;
            new_ht.count++;
        }
    }

    free(ht->items);

    ht->items = new_ht.items;
    ht->size = new_ht.size;
    ht->base_size = new_ht.base_size;
}

static void ht_resize_up(ht_hash_table *ht)
{
    const int new_size = ht->base_size * 2;
    ht_resize(ht, new_size);
}

static void ht_resize_down(ht_hash_table *ht)
{
    const int new_size = ht->base_size / 2;
    ht_resize(ht, new_size);
}

void get_active_chunks_count(ht_hash_table *ht)
{
    int count = 0;
    for (int i = 0; i < ht->size; i++) {
        if (ht->items[i] && ht->items[i] != &HT_DELETED_ITEM)
            count++;
    }
    printf("Chunk count: %d\n", count);
}

ht_hash_table *ht_new(void)
{
    return ht_new_sized(HT_INITIAL_BASE_SIZE);
}

void ht_delete_hash_table(ht_hash_table *ht)
{
    for (int i = 0; i < ht->size; i++) {
        ht_item *item = ht->items[i];
        if (item != NULL)
            ht_del_item(item);
    }
    free(ht->items);
    free(ht);
}

void ht_insert(ht_hash_table *ht, const ivec2 key, const Chunk *value)
{
    const int load = ht->count * 100 / ht->size;
    if (load > 70)
        ht_resize_up(ht);
    ht_item *item = ht_new_item(key, value);
    int index = ht_get_hash(item->key, ht->size, 0);
    ht_item *cur_item = ht->items[index];
    int i = 1;
    while (cur_item != NULL && cur_item != &HT_DELETED_ITEM) {
        if (key[0] == cur_item->key[0] && key[1] == cur_item->key[1]) {
            ht_del_item(cur_item);
            ht->items[index] = item;
            return;
        }
        index = ht_get_hash(item->key, ht->size, i);
        cur_item = ht->items[index];
        i++;
    }
    ht->items[index] = item;
    ht->count++;
}

Chunk *ht_search(ht_hash_table *ht, const ivec2 key)
{
    int index = ht_get_hash(key, ht->size, 0);
    ht_item *item = ht->items[index];
    int i = 1;
    while (item != NULL && item != &HT_DELETED_ITEM) {
        if (key[0] == item->key[0] && key[1] == item->key[1])
            return item->value;

        index = ht_get_hash(key, ht->size, i);
        item = ht->items[index];
        i++;
    }
    return NULL;
}

void ht_delete(ht_hash_table *ht, const ivec2 key)
{
    int index = ht_get_hash(key, ht->size, 0);
    ht_item *item = ht->items[index];
    int i = 1;
    while (item != NULL && item != &HT_DELETED_ITEM) {
        if (item != NULL) {
            if (key[0] == item->key[0] && key[1] == item->key[1]) {
                ht_del_item(item);
                ht->items[index] = &HT_DELETED_ITEM;
                ht->count--;
                const int load = ht->count * 100 / ht->size;
                if (load < 10)
                    ht_resize_down(ht);
                return;
            }
        }

        index = ht_get_hash(key, ht->size, i);
        item = ht->items[index];
        i++;
    }
}


// 1 - prime, 0 - not prime, -1 undefined
static int is_prime(const int x)
{
    if (x < 2) return -1;
    if (x < 4) return 1;
    if ((x % 2) == 0) return 0;
    for (int i = 3; i <= (int)sqrt((double)x); i += 2) {
        if ((x % i) == 0)
            return 0;
    }
    return 1;
}

static int next_prime(int x)
{
    while (is_prime(x) != 1)
        x++;
    return x;
}
