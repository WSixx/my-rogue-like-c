#include <stdlib.h>

#include "game.h"

[[nodiscard]] bool map_create(Map* map, int width, int height) {
    if (map == nullptr) {
        return false;
    }

    map->width = 0;
    map->height = 0;
    map->tiles = nullptr;

    if (height <= 0 || width <= 0) {
        return false;
    }

    map->tiles = calloc((size_t)width * height, sizeof(*map->tiles));
    if (map->tiles == nullptr) {
        return false;
    }
    map->width = width;
    map->height = height;

    return true;
}

void map_destroy(Map* map) {
    if (map == nullptr) {
        return;
    }
    free(map->tiles);  // nao tem problema free(nullprt)
    map->tiles = nullptr;
    map->width = 0;
    map->height = 0;
}