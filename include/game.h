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

#endif