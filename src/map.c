#include <stdlib.h>

#include "game.h"

static bool isValidTile(const Map* map, int x, int y);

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

[[nodiscard]] Tile map_get_tile(const Map* map, int x, int y) {
    if (!isValidTile(map, x, y)) {
        return TILE_WALL;
    }
    int index = y * map->width + x;

    return map->tiles[index];
}

[[nodiscard]] bool map_set_tile(const Map* map, Tile* tile, int x, int y) {
    if (tile == nullptr) {
        return false;
    }

    if (!isValidTile(map, x, y)) {
        return false;
    }
    int index = y * map->width + x;

    map->tiles[index] = *tile;

    return true;
}

static bool isValidTile(const Map* map, int x, int y) {
    if (map == nullptr || map->tiles == nullptr) {
        return false;
    }

    int map_x = map->width;
    int map_y = map->height;

    if ((x < 0 || x > map_x - 1) || (y < 0 || y > map_y - 1)) {
        return false;
    }
    return true;
}