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

[[nodiscard]] bool map_create(Map* map, int width, int height);
void map_destroy(Map* map);

void map_draw(const Map* map, const Player* player);

/*
 * Coordenada inválida retorna TILE_WALL - block move
 */
[[nodiscard]] Tile map_get_tile(const Map* map, int x, int y);
[[nodiscard]] bool map_set_tile(Map* map, Tile tile, int x, int y);

#endif