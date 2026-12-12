#include <stdio.h>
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

[[nodiscard]] bool map_set_tile(Map* map, Tile tile, int x, int y) {
    if (!isValidTile(map, x, y)) {
        return false;
    }
    int index = y * map->width + x;

    map->tiles[index] = tile;

    return true;
}

//  Tile:       Cores       Cor                                 |   Simbolo
//              \x1b[0m	    Reseta cor e estilo para o padrão   |
//  TILE_FLOOR  \x1b[90m	Cinza escuro                        |   .
//  TILE_WALL   \x1b[37m	Branco                              |   #
//  TILE_STAIR  \x1b[33m	Amarelo                             |   >
//  PLAYER      \x1b[32m	Verde                               |   @

// Concat (Cor + Caractere + Reset)
void map_draw(const Map* map, const Player* player) {
    if (map == nullptr || map->tiles == nullptr || player == nullptr) {
        return;
    }

    // TODO: Constantes e cores
    char floor_c = '.';
    char wall_c = '#';
    char stair_c = '>';
    char player_c = '@';

    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            if (player->x == x && player->y == y) {
                printf("\x1b[32m%c\x1b[0m", player_c);
                continue;
            }
            Tile tile = map_get_tile(map, x, y);
            switch (tile) {
                case TILE_FLOOR: {
                    printf("\x1b[90m%c\x1b[0m", floor_c);
                    break;
                }
                case TILE_STAIR: {
                    printf("\x1b[33m%c\x1b[0m", stair_c);
                    break;
                }
                case TILE_WALL: {
                    printf("\x1b[37m%c\x1b[0m", wall_c);
                    break;
                }
            }
        }
        printf("\n");
    }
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