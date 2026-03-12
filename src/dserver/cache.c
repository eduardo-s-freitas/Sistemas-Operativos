#include "../../include/dserver/cache.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

CacheEntry *cache = NULL;
int cache_count = 0;
unsigned current_time = 0;
int cache_size = 0;

void init_cache(int size) {
    cache = malloc(sizeof(CacheEntry) * cache_size);
    if (cache == NULL) {
        perror("Erro ao alocar memória para cache");
        exit(1);
    }
    cache_size = size;
    for (int i = 0; i < cache_size; i++) {
        cache[i].valid = false;
    }
}



Document *cache_lookup(int index) {
    for (int i = 0; i < cache_size; i++) {
        if (cache[i].valid && cache[i].index == index) {
            cache[i].last_access = current_time++;
            return &cache[i].doc;
        }
    }
    return NULL;
}

void cache_add(int index, Document *doc) {
    int pos = -1;
    for (int i = 0; i < cache_size; i++) {
        if (!cache[i].valid) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        unsigned oldest_time = cache[0].last_access;
        pos = 0;
        for (int i = 1; i < cache_size; i++) {
            if (cache[i].last_access < oldest_time) {
                oldest_time = cache[i].last_access;
                pos = i;
            }
        }
    }

    cache[pos].index = index;
    cache[pos].doc = *doc;
    cache[pos].valid = true;
    cache[pos].last_access = current_time++;
}

void cache_remove(int index) {
    for (int i = 0; i < cache_size; i++) {
        if (cache[i].valid && cache[i].index == index) {
            cache[i].valid = false;
            break;
        }
    }
}

void cache_update_index(int removed_index) {
    for (int i = 0; i < cache_size; i++) {
        if (cache[i].valid && cache[i].index > removed_index) {
            cache[i].index--;
        }
    }
}