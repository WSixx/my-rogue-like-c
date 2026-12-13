#include "game.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Map map;
    Player player = {3, 3};

    int width = 10;
    int height = 6;

    // 10x6
    bool map_created = map_create(&map, width, height);

    if (!map_created) {
        perror("Map was not created\n");
        return EXIT_FAILURE;
    }

    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            bool map_seted = false;
            if (x == 4 && y == 4) {
                map_seted = map_set_tile(&map, TILE_STAIR, x, y);
            } else {
                map_seted = map_set_tile(&map, TILE_FLOOR, x, y);
            }
            if (!map_seted) {
                perror("Map was not seted\n");
                map_destroy(&map);
                return EXIT_FAILURE;
            }
        }
    }
    map_draw(&map, &player);
    map_destroy(&map);

    return EXIT_SUCCESS;
}