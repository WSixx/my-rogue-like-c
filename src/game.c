#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "terminal.h"

static bool check_tile_wall(const Tile tile) { return tile == TILE_WALL; }

int main(void) {
    srand((unsigned int)time(nullptr));

    Map map;
    Player player = {3, 3};

    bool running = true;

    int width = 20;
    int height = 12;

    bool map_created = map_create(&map, width, height);

    if (!map_created) {
        perror("Map was not created");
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
                printf("Map was not seted\n");
                map_destroy(&map);
                return EXIT_FAILURE;
            }
        }
    }

    if (!term_enable_raw()) {
        map_destroy(&map);
        return EXIT_FAILURE;
    }

    const char* opc_message = nullptr;

    while (running) {
        term_clear();
        map_draw(&map, &player);

        if (opc_message != nullptr) {
            printf("%s", opc_message);
            opc_message = nullptr;
        }
        printf("Digite 'q' para sair\n");

        char read_key;
        if (!term_read_key(&read_key)) {
            break;
        }

        int next_x = player.x;
        int next_y = player.y;

        switch (read_key) {
            case 'q':
                running = false;
                break;
            case 'w':
                next_y -= 1;
                break;
            case 's':
                next_y += 1;
                break;
            case 'a':
                next_x -= 1;
                break;
            case 'd':
                next_x += 1;
                break;
            default:
                opc_message = "Opção inválida\n";
                continue;
        }
        if (!check_tile_wall(map_get_tile(&map, next_x, next_y))) {
            player.x = next_x;
            player.y = next_y;
        }
    }

    map_destroy(&map);

    return EXIT_SUCCESS;
}
