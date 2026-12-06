#ifndef GAME_H
#define GAME_H

#include <stddef.h>
#include <stdint.h>

typedef enum : uint8_t {
    TILE_WALL = 0,
    TILE_FLOOR = 1,
    TILE_STAIR = 2,
} Tile;

typedef struct {
    Tile* tiles;
    int width;
    int height;
} Map;

typedef struct {
    int x;
    int y;
} Player;

[[nodiscard]] bool map_create(Map* map, int height, int width);
void map_destroy(Map* map);

#endif